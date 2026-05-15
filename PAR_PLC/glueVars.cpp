// =============================================================================
// glueVars.cpp — PLC Modular Arduino MEGA 2560
// OpenPLC Runtime — custom hardware integration
//
// Pin Mapping real (OpenPLC Editor):
//   %IX0.0=D28  %IX0.1=D29  %IX0.2=D30  %IX0.3=D34  %IX0.4=D2(HS)
//   %QX0.0=D38(RY1) %QX0.1=D39(RY2) %QX0.2=D42(TR1) %QX0.3=D43(TR2) %QX0.4=D5
//   %IW0=A1(0-10V)  %IW1=A2(0-10V)  %IW2=A3(4-20mA) %IW3=A4(4-20mA)
//   %QW0=D6  %QW1=D7  %QW2=D8
//   %IW4 = HX711 peso (glueVars)
//   %IW5 = Encoder conteo (glueVars)
//
// Encoder: ENC_A=D3(polling), ENC_B=D2, ENC_SW=D36
//   D3 NO usa ISR — comparte pin con HX711 SCK bit-bang.
//   Se pierde: respuesta a pasos muy rápidos del encoder.
//   Aceptable para navegación de menú.
//
// Shunt 4-20mA: 249Ω 0.1% → 4mA=0.996V≈204, 20mA=4.98V≈1020
//
// Dependencias platformio.ini:
//   lib_deps =
//     adafruit/Adafruit SSD1306 @ ^2.5.7
//     adafruit/Adafruit GFX Library @ ^1.11.5
//     bogde/HX711 @ ^0.7.5
// =============================================================================

#include "glueVars.h"
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <HX711.h>

// ─────────────────────────────────────────────────────────────────────────────
// OLED
// ─────────────────────────────────────────────────────────────────────────────
#define OLED_ADDR  0x3C
#define OLED_W     128
#define OLED_H     64
static Adafruit_SSD1306 display(OLED_W, OLED_H, &Wire, -1);
static bool oled_ok = false;

// ─────────────────────────────────────────────────────────────────────────────
// HX711 — D24 DT, D25 SCK (bit-bang, sin conflicto con encoder)
// ─────────────────────────────────────────────────────────────────────────────
#define HX711_DT   24
#define HX711_SCK  25
static HX711 scale;
static long hx711_value = 0;

// ─────────────────────────────────────────────────────────────────────────────
// Encoder — polling en D3/D2, SW en D36
// D3 sin ISR por conflicto con HX711_SCK en mismo pin físico
// ─────────────────────────────────────────────────────────────────────────────
#define ENC_A   3
#define ENC_B   2
#define ENC_SW  36
static int     enc_count      = 0;
static uint8_t enc_last_state = 0;
static bool    sw_prev        = false;

// ─────────────────────────────────────────────────────────────────────────────
// Menú OLED
// ─────────────────────────────────────────────────────────────────────────────
enum MenuPage {
    PAGE_DIN   = 0,
    PAGE_AIN   = 1,
    PAGE_DOUT  = 2,
    PAGE_HX711 = 3,
    PAGE_COUNT
};
static MenuPage current_page = PAGE_DIN;

// ─────────────────────────────────────────────────────────────────────────────
// Timing
// ─────────────────────────────────────────────────────────────────────────────
static unsigned long last_oled   = 0;
static unsigned long last_hx711  = 0;
#define OLED_MS    100
#define HX711_MS   200

// ─────────────────────────────────────────────────────────────────────────────
// Escala 4-20mA con shunt 249Ω 0.1%
//   4mA  × 249Ω = 0.996V → ADC = 0.996 * 1023 / 5.0 = 204
//   20mA × 249Ω = 4.980V → ADC = 4.980 * 1023 / 5.0 = 1020
//   Span = 1020 - 204 = 816
// ─────────────────────────────────────────────────────────────────────────────
#define MA_ZERO  204
#define MA_SPAN  816

static inline int ma_to_pct(int16_t raw) {
    return (int)constrain((long)(raw - MA_ZERO) * 100L / MA_SPAN, 0L, 100L);
}

// Prototipo
static void renderOLED();

// =============================================================================
// pollEncoder — llamado en cada updateCustomIn()
// Detecta transiciones de cuadratura por lectura directa de pines
// =============================================================================
static void pollEncoder() {
    uint8_t a     = digitalRead(ENC_A);
    uint8_t b     = digitalRead(ENC_B);
    uint8_t state = (a << 1) | b;

    if (state != enc_last_state) {
        if      (enc_last_state == 0b00 && state == 0b01) enc_count++;
        else if (enc_last_state == 0b01 && state == 0b00) enc_count--;
        else if (enc_last_state == 0b10 && state == 0b11) enc_count--;
        else if (enc_last_state == 0b11 && state == 0b10) enc_count++;
        enc_last_state = state;
    }
}

// =============================================================================
// glueVarsSetup
// =============================================================================
void glueVarsSetup() {

    // Encoder — polling, sin attachInterrupt en ENC_A
    pinMode(ENC_A,  INPUT_PULLUP);
    pinMode(ENC_B,  INPUT_PULLUP);
    pinMode(ENC_SW, INPUT_PULLUP);
    enc_last_state = (digitalRead(ENC_A) << 1) | digitalRead(ENC_B);

    // HX711
    scale.begin(HX711_DT, HX711_SCK);
    scale.set_scale(2280.0);   // Ajustar con calibración — ver notas al final
    scale.tare();

    // OLED
    oled_ok = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
    if (oled_ok) {
        display.clearDisplay();
        display.setTextSize(1);
        display.setTextColor(SSD1306_WHITE);
        display.setCursor(0, 0);
        display.println(F("PLC Modular v1.0"));
        display.println(F("Iniciando..."));
        display.display();
        delay(800);
    }
}

// =============================================================================
// updateCustomIn — lectura hardware → variables OpenPLC
// =============================================================================
void updateCustomIn() {
    unsigned long now = millis();

    // ── Encoder polling ───────────────────────────────────────────────────────
    pollEncoder();
    *__IW5 = (int16_t)constrain(enc_count, -32768, 32767);

    // ── Navegación menú ───────────────────────────────────────────────────────
    static int last_enc = 0;
    int delta = enc_count - last_enc;
    if (delta != 0) {
        int p = ((int)current_page + (delta > 0 ? 1 : -1) + PAGE_COUNT) % PAGE_COUNT;
        current_page = (MenuPage)p;
        last_enc = enc_count;
    }

    // ── SW encoder — acción por página ───────────────────────────────────────
    bool sw_now = (digitalRead(ENC_SW) == LOW);
    if (sw_now && !sw_prev) {
        switch (current_page) {
            case PAGE_DOUT:
                *__QX0_0 = !(*__QX0_0);   // Toggle RY1 desde HMI
                break;
            case PAGE_HX711:
                scale.tare();              // Re-tara báscula con click
                hx711_value = 0;
                break;
            default:
                break;
        }
    }
    sw_prev = sw_now;

    // ── HX711 — muestreo no bloqueante ───────────────────────────────────────
    if (now - last_hx711 >= HX711_MS) {
        if (scale.is_ready()) {
            hx711_value = (long)scale.get_units(1);
        }
        last_hx711 = now;
    }
    *__IW4 = (int16_t)constrain(hx711_value, -32768L, 32767L);

    // ── Refresco OLED ─────────────────────────────────────────────────────────
    if (oled_ok && (now - last_oled >= OLED_MS)) {
        renderOLED();
        last_oled = now;
    }
}

// =============================================================================
// updateCustomOut — variables OpenPLC → hardware externo
// %QW son salidas PWM/analógicas — OpenPLC las escribe directo a pines D6/D7/D8
// No se necesita código adicional salvo hardware externo no nativo
// =============================================================================
void updateCustomOut() {
    // Sin hardware de salida adicional en esta versión
}

// =============================================================================
// renderOLED — 4 páginas navegadas con encoder
// =============================================================================
static void renderOLED() {
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 0);

    switch (current_page) {

        // ── Entradas digitales ────────────────────────────────────────────────
        case PAGE_DIN:
            display.println(F("=Entradas DIG="));
            display.print(F("I0.0 D_IN1: ")); display.println(*__IX0_0 ? F("ON") : F("off"));
            display.print(F("I0.1 D_IN2: ")); display.println(*__IX0_1 ? F("ON") : F("off"));
            display.print(F("I0.2 D_IN3: ")); display.println(*__IX0_2 ? F("ON") : F("off"));
            display.print(F("I0.3 D_IN4: ")); display.println(*__IX0_3 ? F("ON") : F("off"));
            display.print(F("I0.4 HS:    ")); display.println(*__IX0_4 ? F("ON") : F("off"));
            break;

        // ── Entradas analógicas ───────────────────────────────────────────────
        case PAGE_AIN: {
            int v0 = (int)((*__IW0 * 100L) / 1023L);
            int v1 = (int)((*__IW1 * 100L) / 1023L);
            int c2 = ma_to_pct(*__IW2);
            int c3 = ma_to_pct(*__IW3);
            display.println(F("=Entradas AN="));
            display.print(F("IW0 Volt1: ")); display.print(v0); display.println(F("%"));
            display.print(F("IW1 Volt2: ")); display.print(v1); display.println(F("%"));
            display.print(F("IW2 Curr1: ")); display.print(c2); display.println(F("%"));
            display.print(F("IW3 Curr2: ")); display.print(c3); display.println(F("%"));
            break;
        }

        // ── Salidas digitales ─────────────────────────────────────────────────
        case PAGE_DOUT:
            display.println(F("=Salidas DIG="));
            display.print(F("Q0.0 RY1:  ")); display.println(*__QX0_0 ? F("ON") : F("off"));
            display.print(F("Q0.1 RY2:  ")); display.println(*__QX0_1 ? F("ON") : F("off"));
            display.print(F("Q0.2 TR1:  ")); display.println(*__QX0_2 ? F("ON") : F("off"));
            display.print(F("Q0.3 TR2:  ")); display.println(*__QX0_3 ? F("ON") : F("off"));
            display.print(F("Q0.4 Volt1:")); display.println(*__QX0_4 ? F("ON") : F("off"));
            display.println(F("[SW] tog RY1"));
            break;

        // ── Peso HX711 ────────────────────────────────────────────────────────
        case PAGE_HX711:
            display.println(F("=Peso HX711="));
            display.setTextSize(2);
            display.setCursor(0, 18);
            display.print(hx711_value);
            display.println(F(" g"));
            display.setTextSize(1);
            display.setCursor(0, 48);
            display.print(F("IW4="));   display.println(*__IW4);
            display.println(F("[SW] re-tara"));
            break;

        default: break;
    }

    // Indicador de página
    display.setCursor(98, 56);
    display.print((int)current_page + 1);
    display.print(F("/"));
    display.print((int)PAGE_COUNT);

    display.display();
}

// =============================================================================
// FIN glueVars.cpp
// =============================================================================
//
// Calibración HX711:
//   1. set_scale(1.0) y tare()
//   2. Poner peso conocido N gramos
//   3. Leer: long raw = scale.get_units(10)
//   4. FACTOR = (float)raw / N
//   5. Reemplazar 2280.0 con FACTOR
//
// Para agregar página al menú:
//   1. Insertar valor en enum MenuPage ANTES de PAGE_COUNT
//   2. Agregar case en renderOLED()
//   El wrap es automático — PAGE_COUNT se ajusta solo.
//
// Pérdida por polling encoder:
//   El encoder en D3 no usa ISR. Si el ciclo scan OpenPLC supera ~5ms
//   pueden perderse pasos rápidos. Para navegación de menú es irrelevante.
//   Si necesitas precisión de posición, mover encoder a pines libres con INT.
// =============================================================================

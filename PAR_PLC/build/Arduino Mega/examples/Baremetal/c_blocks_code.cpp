#include <stdint.h>

#ifdef ARDUINO
#include <Arduino.h>
#endif

/*********************/
/*  IEC Types defs   */
/*********************/

typedef uint8_t  IEC_BOOL;

typedef int8_t    IEC_SINT;
typedef int16_t   IEC_INT;
typedef int32_t   IEC_DINT;
typedef int64_t   IEC_LINT;

typedef uint8_t    IEC_USINT;
typedef uint16_t   IEC_UINT;
typedef uint32_t   IEC_UDINT;
typedef uint64_t   IEC_ULINT;

typedef uint8_t    IEC_BYTE;
typedef uint16_t   IEC_WORD;
typedef uint32_t   IEC_DWORD;
typedef uint64_t   IEC_LWORD;

typedef float    IEC_REAL;
typedef double   IEC_LREAL;

#ifndef STR_MAX_LEN
#define STR_MAX_LEN 126
#endif

#ifndef STR_LEN_TYPE
#define STR_LEN_TYPE int8_t
#endif

typedef STR_LEN_TYPE __strlen_t;
typedef struct {
    __strlen_t len;
    uint8_t body[STR_MAX_LEN];
} IEC_STRING;

//definition of external blocks - FB_DIANACORE
typedef struct {
  IEC_BOOL *DIN_0;
  IEC_BOOL *DIN_1;
  IEC_BOOL *DIN_2;
  IEC_BOOL *DIN_3;
  IEC_BOOL *DIN_4;
  IEC_INT *AIN_0;
  IEC_INT *AIN_1;
  IEC_INT *AIN_2;
  IEC_INT *AIN_3;
  IEC_INT *AOUT_0;
  IEC_INT *AOUT_1;
  IEC_INT *AOUT_2;
  IEC_INT *AOUT_3;
  IEC_BOOL *DOUT_0;
  IEC_BOOL *DOUT_1;
  IEC_BOOL *DOUT_2;
  IEC_BOOL *DOUT_3;
  IEC_INT *PESO_G;
  IEC_BOOL *LISTO;
  IEC_BOOL *CALIBRANDO;
  IEC_INT *CAL_ESTADO;
  IEC_INT *CAL_REF_X10;
  IEC_INT *CAL_ERROR_X10;
  IEC_INT *CAL_DIGIT;
  IEC_INT *ENC_CONTEO;
  IEC_BOOL *ENC_CLICK;
  IEC_BOOL *ENC_ESTADO;
  IEC_INT *OLED_PAGINA;
  IEC_BOOL *OLED_RETARA;
  IEC_BOOL *OLED_CAL_TRIG;
  IEC_BOOL *OLED_TOGGLERY1;
  IEC_BOOL *OLED_TOG_RY1;
  IEC_BOOL *OLED_TOG_RY2;
  IEC_BOOL *OLED_TOG_TR1;
  IEC_BOOL *OLED_TOG_TR2;
  IEC_INT *AOUT_PCT_AO1;
  IEC_INT *AOUT_PCT_AO2;
  IEC_INT *AOUT_PCT_AO3;
  IEC_INT *AOUT_PCT_AO4;
} FB_DIANACORE_VARS;

extern "C" void fb_dianacore_setup(FB_DIANACORE_VARS *vars);
extern "C" void fb_dianacore_loop(FB_DIANACORE_VARS *vars);

#define din_0 (*(vars->DIN_0))
#define din_1 (*(vars->DIN_1))
#define din_2 (*(vars->DIN_2))
#define din_3 (*(vars->DIN_3))
#define din_4 (*(vars->DIN_4))
#define ain_0 (*(vars->AIN_0))
#define ain_1 (*(vars->AIN_1))
#define ain_2 (*(vars->AIN_2))
#define ain_3 (*(vars->AIN_3))
#define aout_0 (*(vars->AOUT_0))
#define aout_1 (*(vars->AOUT_1))
#define aout_2 (*(vars->AOUT_2))
#define aout_3 (*(vars->AOUT_3))
#define dout_0 (*(vars->DOUT_0))
#define dout_1 (*(vars->DOUT_1))
#define dout_2 (*(vars->DOUT_2))
#define dout_3 (*(vars->DOUT_3))
#define peso_g (*(vars->PESO_G))
#define listo (*(vars->LISTO))
#define calibrando (*(vars->CALIBRANDO))
#define cal_estado (*(vars->CAL_ESTADO))
#define cal_ref_x10 (*(vars->CAL_REF_X10))
#define cal_error_x10 (*(vars->CAL_ERROR_X10))
#define cal_digit (*(vars->CAL_DIGIT))
#define enc_conteo (*(vars->ENC_CONTEO))
#define enc_click (*(vars->ENC_CLICK))
#define enc_estado (*(vars->ENC_ESTADO))
#define oled_pagina (*(vars->OLED_PAGINA))
#define oled_retara (*(vars->OLED_RETARA))
#define oled_cal_trig (*(vars->OLED_CAL_TRIG))
#define oled_togglery1 (*(vars->OLED_TOGGLERY1))
#define oled_tog_ry1 (*(vars->OLED_TOG_RY1))
#define oled_tog_ry2 (*(vars->OLED_TOG_RY2))
#define oled_tog_tr1 (*(vars->OLED_TOG_TR1))
#define oled_tog_tr2 (*(vars->OLED_TOG_TR2))
#define aout_pct_ao1 (*(vars->AOUT_PCT_AO1))
#define aout_pct_ao2 (*(vars->AOUT_PCT_AO2))
#define aout_pct_ao3 (*(vars->AOUT_PCT_AO3))
#define aout_pct_ao4 (*(vars->AOUT_PCT_AO4))

// ============================================================
//  Diana PLC  -  HMI Extension v3  (C++ / OpenPLC v4)
//  File      : diana_hmi.cpp
//  Hardware  : Arduino Mega 2560
//  Peripherals: KY-040 (CLK=3, DT=39, SW=37)
//               HX711  (DT=23, SCK=25)
//               SSD1306 128x64 I2C @0x3C
//  Author    : Jose Pardiñaz - LMHDPRO
//  License   : MIT
//
//  Cambios v3.1:
//    - oled_togglery1 eliminado (era duplicado de oled_tog_ry1)
//    - aout_0..3 agregados como VAR_INPUT para sincronizar
//      setpoints al arrancar desde el estado real del hardware
// ============================================================

#include <Arduino.h>
#include <Wire.h>
#include <HX711.h>
#include <EEPROM.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// --- Pins (DO NOT MOVE) --------------------------------------
#define HX711_DT     23
#define HX711_SCK    25
#define ENC_CLK       3
#define ENC_DT       39
#define ENC_SW       37
#define OLED_ADDR   0x3C
#define OLED_W       128
#define OLED_H        64

// --- HS Counter (optional) -----------------------------------
#define ENABLE_HS_COUNTER  0
#define HS_PIN            30

// --- Timings -------------------------------------------------
#define OLED_MS          80
#define SW_DEBOUNCE      40
#define INTERVAL_MS     200
#define SPLASH_MS      2200
#define ENC_DEBOUNCE_US  800

// --- HX711 / filter ------------------------------------------
#define ALPHA         0.2f
#define DEAD_BAND     2.0f
#define STABLE_N        8
#define DETECT_THR   3000L
#define PESO_MAX_G   50000
#define PESO_BAR_MAX  5000

// --- EEPROM --------------------------------------------------
#define EE_MAGIC    0
#define EE_OFFSET   1
#define EE_FACTOR   5
#define EE_MAGIC_V  0xAB

// --- Pages ---------------------------------------------------
#define PG_COCO     0
#define PG_DIN      1
#define PG_AIN      2
#define PG_DOUT     3
#define PG_AOUT     4
#define PG_HX       5
#define PG_COUNT    6

// --- Submenus ------------------------------------------------
#define DOUT_SUB_N  5
#define AOUT_SUB_N  5
#define HX_SUB_N    3

// --- Calibration states --------------------------------------
#define CS_IDLE      0
#define CS_TARE_WAIT 1
#define CS_TARE_READ 2
#define CS_REF       3
#define CS_WAIT_OBJ  4
#define CS_VERIF     5
#define CS_SAVING    6
#define CS_DONE      7

// --- Coco bitmap 128x64 --------------------------------------
static const uint8_t COCO_BMP[] PROGMEM = {
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xfe, 0x07, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xfe, 0x03, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xfe, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xfc, 0x00, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xfc, 0x00, 0x3f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xfe, 0x00, 0x1f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xfe, 0x00, 0x0f, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xfe, 0x60, 0x07, 0xff, 0xd7, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xfe, 0x78, 0x03, 0xf8, 0x87, 0xff, 0xff, 0xbf, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xfe, 0x74, 0x01, 0xf0, 0x0f, 0xff, 0xff, 0xd7, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xfe, 0x7c, 0x00, 0xc0, 0x07, 0xff, 0xff, 0xc1, 0xbf, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xfe, 0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xc0, 0x7f, 0xff, 0xef, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0x10, 0x00, 0x00, 0x03, 0xff, 0xff, 0xc0, 0x1f, 0xff, 0xcf, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0x08, 0x00, 0x00, 0x03, 0xff, 0xff, 0xc0, 0x03, 0xff, 0x9f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0x0c, 0x00, 0x00, 0x07, 0xff, 0xff, 0xc0, 0x01, 0xfe, 0x3f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x03, 0xff, 0xff, 0xc0, 0x00, 0x78, 0x3f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x01, 0xff, 0xff, 0xd0, 0x00, 0x00, 0x7f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x03, 0xff, 0xff, 0xc0, 0x00, 0x00, 0x5f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0x00, 0x00, 0xe0, 0x03, 0xff, 0xff, 0xc0, 0x00, 0x00, 0x7f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0x80, 0x03, 0xf2, 0x03, 0xff, 0xff, 0xc0, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0x80, 0x07, 0xe3, 0x03, 0xff, 0xff, 0xe1, 0xcf, 0x00, 0x7f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0x80, 0x03, 0xe7, 0x83, 0xff, 0xff, 0xe3, 0xcf, 0x83, 0x1f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0x80, 0x00, 0x67, 0x23, 0xff, 0xff, 0xe7, 0xc7, 0x81, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xc0, 0x00, 0x07, 0x07, 0xff, 0xff, 0xf3, 0xe7, 0x83, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xc0, 0x00, 0x00, 0x1f, 0xff, 0xff, 0xfb, 0xef, 0x00, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xc0, 0x00, 0x07, 0xbf, 0xf0, 0x3e, 0x7c, 0x00, 0x00, 0x7f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0x80, 0x03, 0xff, 0xff, 0xe0, 0x00, 0x3f, 0x00, 0x00, 0x7f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0x80, 0x07, 0xff, 0xff, 0xc0, 0x00, 0x1f, 0xc0, 0x00, 0x3f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0x80, 0x07, 0xff, 0xff, 0xc0, 0x00, 0x0f, 0xe0, 0x00, 0x3f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0x00, 0x3f, 0xff, 0xff, 0x80, 0x00, 0x0f, 0xff, 0x00, 0x3f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0x00, 0x3f, 0xff, 0xff, 0x00, 0x00, 0x0f, 0xff, 0xc0, 0x3f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0x00, 0x1f, 0xff, 0xff, 0x80, 0x00, 0x0f, 0xff, 0xe0, 0x3f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xfe, 0x00, 0x1f, 0xff, 0xff, 0xc0, 0x00, 0x0f, 0xff, 0xf0, 0x1f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xfe, 0x01, 0xff, 0xff, 0xff, 0xf0, 0x00, 0x3f, 0xff, 0xfc, 0x1f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xfc, 0x04, 0x7f, 0xff, 0xff, 0xf8, 0x00, 0x7f, 0xff, 0xfc, 0x1f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xf8, 0x01, 0xff, 0xff, 0xff, 0xfc, 0x00, 0xff, 0xff, 0xfc, 0x1f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xf8, 0x00, 0x7f, 0xff, 0xff, 0xfe, 0x00, 0xff, 0xff, 0xfc, 0x0f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xf0, 0x00, 0xff, 0xff, 0xff, 0xfe, 0x01, 0xff, 0xff, 0xfc, 0x0f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xe0, 0x03, 0xff, 0xff, 0xff, 0xff, 0x03, 0xff, 0xff, 0xff, 0x0f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xc0, 0x00, 0x3f, 0xff, 0xff, 0xff, 0x83, 0xff, 0xff, 0xff, 0x0f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xc0, 0x3d, 0xff, 0xff, 0xff, 0xff, 0xc7, 0xff, 0xff, 0xff, 0x0f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0x81, 0x01, 0xff, 0xff, 0xff, 0xff, 0xcf, 0xff, 0xff, 0xfe, 0x6f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0x98, 0x7f, 0xff, 0xff, 0xff, 0xff, 0xcf, 0xff, 0xff, 0xff, 0x8f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xc3, 0x9f, 0xbf, 0xff, 0xff, 0xff, 0xcf, 0xff, 0xff, 0xfe, 0x2f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xd3, 0xc0, 0x3f, 0xff, 0xff, 0xff, 0xaf, 0xff, 0xff, 0xff, 0x0f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xf0, 0x00, 0x7f, 0xff, 0xff, 0xff, 0xc7, 0xff, 0xff, 0xfe, 0x6f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xe0, 0x00, 0xff, 0xff, 0xff, 0xff, 0xc7, 0xff, 0xff, 0xff, 0x1f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xf8, 0x07, 0xff, 0xff, 0xff, 0xff, 0x07, 0xff, 0xff, 0xff, 0xc7, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xf0, 0x33, 0xff, 0xff, 0xff, 0xfe, 0x01, 0xff, 0xff, 0xff, 0x77, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xf1, 0x03, 0xff, 0xff, 0xff, 0xfc, 0x00, 0xff, 0xff, 0xff, 0x7f, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xf8, 0x0f, 0xff, 0xff, 0xff, 0xf8, 0x00, 0x7f, 0xff, 0xff, 0x07, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xe0, 0x3f, 0xff, 0xff, 0xff, 0xf0, 0x00, 0x3f, 0xff, 0xff, 0x87, 0xff, 0xff, 0xff,
    0xff, 0xff, 0x81, 0xc7, 0xff, 0xff, 0xff, 0x80, 0x07, 0x1f, 0xff, 0xff, 0x07, 0xff, 0xff, 0xff,
    0xff, 0xff, 0x07, 0x03, 0xff, 0xff, 0xff, 0x25, 0x1f, 0xc7, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xf7, 0x0b, 0x7f, 0xff, 0xfc, 0xff, 0x7f, 0xf7, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xfe, 0xe4, 0xff, 0xff, 0xf1, 0xff, 0xff, 0xfb, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xfd, 0xc0, 0xff, 0xff, 0xc3, 0xff, 0xff, 0xfc, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xf7, 0xe1, 0xff, 0xff, 0xc7, 0xff, 0xff, 0xfe, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xdf, 0xf7, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xef, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff
};

// --- Encoder - CLK only in ISR -------------------------------
static volatile int32_t  _enc_cnt     = 0;
static volatile uint32_t _enc_last_us = 0;

static void _enc_isr() {
    uint32_t now_us = micros();
    if (now_us - _enc_last_us < ENC_DEBOUNCE_US) return;
    _enc_last_us = now_us;
    bool clk = digitalRead(ENC_CLK);
    bool dt  = digitalRead(ENC_DT);
    if (clk) { _enc_cnt += (dt ? -1 : 1); }
}

// --- HS counter ----------------------------------------------
#if ENABLE_HS_COUNTER
static volatile uint32_t _hs_raw = 0;
static void _hs_isr() { _hs_raw++; }
#endif

// --- HX711 ---------------------------------------------------
static HX711         _scale;
static long          _cal_offset    = 0;
static float         _cal_factor    = 2280.0f;
static float         _filtered      = 0.0f;
static float         _filtered_prev = 0.0f;
static long          _peso_raw      = 0;
static bool          _peso_estable  = false;
static unsigned long _last_read     = 0;

// --- Calibration ---------------------------------------------
static unsigned long _cal_ts    = 0;
static int           _cs        = CS_IDLE;
static float         _cal_err_g = 0.0f;
static bool          _in_cal    = false;
static int           _odo_val   = 1000;
static int           _odo_digit = 0;
static const int     _odo_base[4] = {1000,100,10,1};

// --- OLED ----------------------------------------------------
static Adafruit_SSD1306 _disp(OLED_W, OLED_H, &Wire, -1);
static bool          _oled_ok   = false;
static unsigned long _last_rend = 0;

// --- HMI navigation ------------------------------------------
static int           _page     = PG_COCO;
static int           _last_nav = 0;
static bool          _in_sub   = false;
static int           _sub_idx  = 0;
static bool          _in_set   = false;
static int           _set_ch   = 0;

// --- Reloj PG_COCO -------------------------------------------
static int           _hora      = 0;
static int           _minuto    = 0;
static int           _edit_mode = 0;   // 0=Off 1=Horas 2=Minutos
static unsigned long _last_clk  = 0;

// --- Splash --------------------------------------------------
static bool          _splash_done = false;
static unsigned long _splash_ts   = 0;

// --- Button --------------------------------------------------
static bool          _sw_prev   = false;
static bool          _sw_stable = false;
static unsigned long _sw_last   = 0;

// --- Sync analógicas al arrancar -----------------------------
// Se ejecuta una sola vez en el primer ciclo para tomar el
// valor real de Out_Volt*/Out_Curr* y convertirlo a 0-100%
static bool          _ao_init  = false;

// --- EEPROM --------------------------------------------------
static void _load_ee() {
    if (EEPROM.read(EE_MAGIC) != EE_MAGIC_V) return;
    EEPROM.get(EE_OFFSET, _cal_offset);
    EEPROM.get(EE_FACTOR, _cal_factor);
}
static void _save_ee() {
    EEPROM.write(EE_MAGIC, EE_MAGIC_V);
    EEPROM.put(EE_OFFSET, _cal_offset);
    EEPROM.put(EE_FACTOR, _cal_factor);
}

// --- HX711 helpers -------------------------------------------
static long _stable_read(int n) {
    long sum = 0;
    for (int i = 0; i < n; i++) {
        unsigned long t = millis();
        while (!_scale.is_ready())
            if (millis()-t > 600) return i>0 ? sum/i : 0L;
        sum += _scale.read();
    }
    return sum / n;
}

static void _odo_turn(int d) {
    int b = _odo_base[_odo_digit];
    int v = (_odo_val/b)%10;
    v = (v + d%10 + 10) % 10;
    _odo_val = _odo_val - ((_odo_val/b)%10)*b + v*b;
    _odo_val = constrain(_odo_val, 10, 9990);
}

// --- Draw helpers --------------------------------------------
static void _hline(int y) {
    _disp.drawFastHLine(0, y, OLED_W, SSD1306_WHITE);
}
static void _bar(int n, int d, int y, int h) {
    int w = d>0 ? constrain(OLED_W*n/d, 0, OLED_W) : 0;
    _disp.drawRect(0, y, OLED_W, h, SSD1306_WHITE);
    if (w>1) _disp.fillRect(1, y+1, w-1, h-2, SSD1306_WHITE);
}
static void _draw_odo(int val, int act) {
    int dg[4] = {(val/1000)%10,(val/100)%10,(val/10)%10,val%10};
    int x = 4;
    _disp.setTextSize(2);
    for (int i=0; i<4; i++) {
        if (i==3) {
            _disp.setTextColor(SSD1306_WHITE,SSD1306_BLACK);
            _disp.setCursor(x,20); _disp.print(F(".")); x+=11;
        }
        _disp.setTextColor(i==act?SSD1306_BLACK:SSD1306_WHITE,
                           i==act?SSD1306_WHITE:SSD1306_BLACK);
        _disp.setCursor(x,20);
        char b[2]; snprintf(b,2,"%d",dg[i]);
        _disp.print(b); x+=13;
    }
    _disp.setTextColor(SSD1306_WHITE,SSD1306_BLACK);
    _disp.setTextSize(1); _disp.setCursor(x,28); _disp.print(F("g"));
}

// =============================================================
//  Forward declarations
// =============================================================
static void _render_hx (FB_DIANACORE_VARS* vars, unsigned long now);
static void _render_sub(FB_DIANACORE_VARS* vars);
static void _render_set(FB_DIANACORE_VARS* vars);

// =============================================================
//  _render_hx
// =============================================================
static void _render_hx(FB_DIANACORE_VARS* vars, unsigned long now) {

    if (_in_cal) {
        switch (_cs) {
            case CS_TARE_WAIT: case CS_TARE_READ:
                _disp.setCursor(0,0); _disp.print(F("CAL 1/4 > Tare"));
                _hline(9);
                _disp.setCursor(0,13); _disp.print(F("Empty cell"));
                _disp.setCursor(0,27); _disp.print(F("Reading"));
                for(int i=0;i<(int)((now/400)%4);i++) _disp.print(F("."));
                _bar(_cs==CS_TARE_READ?2:1, 4, 57, 6);
                break;
            case CS_REF:
                _disp.setCursor(0,0); _disp.print(F("CAL 2/4 > Ref."));
                _hline(9);
                _draw_odo(_odo_val, _odo_digit);
                _disp.setCursor(0,44); _disp.print(F("Turn=digit  SW=next"));
                _bar(2,4,57,6);
                break;
            case CS_WAIT_OBJ: {
                _disp.setCursor(0,0); _disp.print(F("CAL 3/4 > Place obj"));
                _hline(9);
                _disp.setTextSize(2); _disp.setCursor(0,14);
                _disp.print(_odo_val/10); _disp.print(F("g"));
                _disp.setTextSize(1); _disp.setCursor(0,40);
                _disp.print(F("Waiting"));
                for(int i=0;i<(int)((now/500)%4);i++) _disp.print(F("."));
                _bar(3,4,57,6);
                break;
            }
            case CS_VERIF: {
                int ep = (_odo_val>0)?(int)((long)cal_error_x10*100L/_odo_val):0;
                _disp.setCursor(0,0); _disp.print(F("CAL 4/4 > Verify"));
                _hline(9);
                _disp.setCursor(0,13); _disp.print(F("Error: ")); _disp.print(ep); _disp.print(F("%"));
                _disp.setCursor(0,25);
                _disp.print(ep<5 ? F("[OK]  SW = save") : F("[HIGH] SW = repeat"));
                _bar(3,4,57,6);
                break;
            }
            case CS_SAVING:
                _disp.setCursor(0,0); _disp.print(F("Saving EEPROM..."));
                _hline(9);
                _disp.setTextSize(2); _disp.setCursor(10,22); _disp.print(F("SAVING.."));
                _disp.setTextSize(1); _bar(4,4,57,6);
                break;
            case CS_DONE:
                _hline(0);
                _disp.setCursor(14,10); _disp.print(F("Calibration"));
                _disp.setCursor(22,24); _disp.print(F("complete!"));
                _hline(36); _bar(4,4,57,6);
                break;
        }
        return;
    }

    if (abs(peso_g) > PESO_MAX_G) {
        _disp.setCursor(0,0); _disp.print(F("! OUT OF RANGE !"));
        _hline(9);
        _disp.setCursor(0,14); _disp.print(F("Check sensor"));
        _disp.setCursor(0,26); _disp.print(F("or recalibrate."));
        _disp.setCursor(0,48); _disp.print(F("SW = submenu > CAL"));
        return;
    }

    _disp.setCursor(0,0); _disp.print(F("SCALE HX711"));
    _disp.setCursor(96,0); _disp.print(_page); _disp.print(F("/")); _disp.print(PG_COUNT-1);
    _hline(9);

    bool neg = (peso_g < 0);
    char gs[10]; snprintf(gs, 10, "%d", (int)abs(peso_g));
    int chars = (int)strlen(gs) + (neg ? 1 : 0);
    int tw    = chars * 18;
    int x_num = (OLED_W - tw - 22) / 2;
    if (x_num < 0) x_num = 0;

    _disp.setTextSize(3);
    _disp.setCursor(x_num, 11);
    if (neg) _disp.print(F("-"));
    _disp.print((int)abs(peso_g));

    _disp.setTextSize(2);
    _disp.setCursor(x_num + tw, 17);
    _disp.print(F("g"));
    _disp.setTextSize(1);

    if (_peso_estable) {
        _disp.fillRect(0, 37, 56, 10, SSD1306_WHITE);
        _disp.setTextColor(SSD1306_BLACK, SSD1306_WHITE);
        _disp.setCursor(3, 39); _disp.print(F("STABLE"));
        _disp.setTextColor(SSD1306_WHITE, SSD1306_BLACK);
    } else {
        _disp.drawRect(0, 37, 60, 10, SSD1306_WHITE);
        _disp.setCursor(3, 39); _disp.print(F("READING"));
    }

    _disp.setCursor(66, 39);
    _disp.print(F("f:")); _disp.print(_cal_factor, 0);

    int bg = constrain((int)abs(peso_g), 0, PESO_BAR_MAX);
    _bar(bg, PESO_BAR_MAX, 50, 7);

    _disp.setCursor(0,  58); _disp.print(F("0"));
    _disp.setCursor(47, 58); _disp.print(F("2.5kg"));
    _disp.setCursor(101,58); _disp.print(F("5kg"));
}

// =============================================================
//  _render_sub
// =============================================================
static void _render_sub(FB_DIANACORE_VARS* vars) {
    _disp.setTextColor(SSD1306_WHITE, SSD1306_BLACK);

    auto _draw_list = [](const char* const* items, const bool* states,
                         int n, int sub, bool has_val) {
        int vis = 4;
        int start = constrain(sub-1, 0, n-vis);
        for (int i = start; i < start+vis && i < n; i++) {
            int y = 11 + (i-start)*12;
            bool sel = (i==sub);
            if (sel) {
                _disp.fillRect(0, y-1, OLED_W, 11, SSD1306_WHITE);
                _disp.setTextColor(SSD1306_BLACK, SSD1306_WHITE);
            } else {
                _disp.setTextColor(SSD1306_WHITE, SSD1306_BLACK);
            }
            _disp.setCursor(3, y);
            _disp.print(sel ? F(">") : F(" "));
            _disp.print(items[i]);
            if (has_val && states && i < n-1) {
                _disp.setCursor(108, y);
                _disp.print(states[i] ? F("ON") : F("--"));
            }
        }
        _disp.setTextColor(SSD1306_WHITE, SSD1306_BLACK);
    };

    if (_page == PG_DOUT) {
        _disp.setCursor(0,0); _disp.print(F("Digital Out")); _hline(9);
        static const char* it[DOUT_SUB_N] = {
            "SET RY1  P38","SET RY2  P40","SET TR1  P42","SET TR2  P44","< BACK"};
        bool st[4] = {dout_0,dout_1,dout_2,dout_3};
        _draw_list(it, st, DOUT_SUB_N, _sub_idx, true);
    }
    else if (_page == PG_AOUT) {
        _disp.setCursor(0,0); _disp.print(F("Analog Out")); _hline(9);
        static const char* it[AOUT_SUB_N] = {
            "AO1 0-10V","AO2 0-10V","AO3 4-20mA","AO4 4-20mA","< BACK"};
        int pcts[4] = {aout_pct_ao1,aout_pct_ao2,aout_pct_ao3,aout_pct_ao4};
        int vis = 4, start = constrain(_sub_idx-1,0,AOUT_SUB_N-vis);
        for (int i=start; i<start+vis && i<AOUT_SUB_N; i++) {
            int y = 11+(i-start)*12;
            bool sel=(i==_sub_idx);
            if(sel){_disp.fillRect(0,y-1,OLED_W,11,SSD1306_WHITE);_disp.setTextColor(SSD1306_BLACK,SSD1306_WHITE);}
            else   {_disp.setTextColor(SSD1306_WHITE,SSD1306_BLACK);}
            _disp.setCursor(3,y); _disp.print(sel?F(">"):F(" ")); _disp.print(it[i]);
            if(i<4){char vb[5]; snprintf(vb,5,"%3d%%",pcts[i]); _disp.setCursor(104,y); _disp.print(vb);}
        }
        _disp.setTextColor(SSD1306_WHITE,SSD1306_BLACK);
    }
    else if (_page == PG_HX) {
        _disp.setCursor(0,0); _disp.print(F("Weight / Cal.")); _hline(9);
        static const char* it[HX_SUB_N] = {"Tare cell","Calibrate HX711","< BACK"};
        for (int i=0; i<HX_SUB_N; i++) {
            int y=14+i*14; bool sel=(i==_sub_idx);
            if(sel){_disp.fillRect(0,y-2,OLED_W,13,SSD1306_WHITE);_disp.setTextColor(SSD1306_BLACK,SSD1306_WHITE);}
            else   {_disp.setTextColor(SSD1306_WHITE,SSD1306_BLACK);}
            _disp.setCursor(3,y); _disp.print(sel?F(">"):F(" ")); _disp.print(it[i]);
        }
        _disp.setTextColor(SSD1306_WHITE,SSD1306_BLACK);
    }
}

// =============================================================
//  _render_set  -  analog setpoint 0-100%
// =============================================================
static void _render_set(FB_DIANACORE_VARS* vars) {
    int pct = 0;
    switch(_set_ch) {
        case 0: pct=aout_pct_ao1; break; case 1: pct=aout_pct_ao2; break;
        case 2: pct=aout_pct_ao3; break; case 3: pct=aout_pct_ao4; break;
    }
    static const char* chn[4] = {"AO1 0-10V","AO2 0-10V","AO3 4-20mA","AO4 4-20mA"};
    _disp.setCursor(0,0); _disp.print(F("SET: ")); _disp.print(chn[_set_ch]);
    _hline(9);

    char buf[8]; snprintf(buf,8,"%d%%",pct);
    int tw = (int)strlen(buf)*18;
    _disp.setTextSize(3);
    _disp.setCursor((OLED_W-tw)/2, 12);
    _disp.print(buf);
    _disp.setTextSize(1);

    _disp.setCursor(0, 38);
    if (_set_ch<=1) { float v=pct*10.0f/100.0f; _disp.print(v,1); _disp.print(F(" V   (0-10V)")); }
    else            { float m=4.0f+pct*16.0f/100.0f; _disp.print(m,1); _disp.print(F(" mA (4-20mA)")); }

    _bar(pct,100,49,7);
    _disp.setCursor(0,58);  _disp.print(F("0%"));
    _disp.setCursor(56,58); _disp.print(F("Turn=+-10%  SW=OK"));
}

// =============================================================
//  setup()
// =============================================================
void fb_dianacore_setup(FB_DIANACORE_VARS *vars) {
    pinMode(ENC_CLK, INPUT_PULLUP);
    pinMode(ENC_DT,  INPUT_PULLUP);
    pinMode(ENC_SW,  INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(ENC_CLK), _enc_isr, CHANGE);

#if ENABLE_HS_COUNTER
    pinMode(HS_PIN, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(HS_PIN), _hs_isr, RISING);
#endif

    _scale.begin(HX711_DT, HX711_SCK);
    _load_ee();
    _scale.set_scale(_cal_factor);
    _scale.tare();

    _oled_ok = _disp.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
    if (_oled_ok) {
        _disp.clearDisplay();
        _disp.setTextColor(SSD1306_WHITE, SSD1306_BLACK);
        _disp.setTextSize(2);
        _disp.setCursor(10, 0);
        _disp.print(F("DIANA PLC"));
        _hline(17);
        _disp.setTextSize(1);
        _disp.setCursor(0,20); _disp.print(F("HW: Arduino Mega 2560"));
        _disp.setCursor(0,30); _disp.print(F("FW: OpenPLC v4  v1.2"));
        _disp.setCursor(0,40); _disp.print(F("Jose Pardinaz"));
        _hline(51);
        _disp.setCursor(0,54); _disp.print(F("Modular PLC"));
        _disp.display();
    }

    _splash_ts   = millis();
    _splash_done = false;
}

// =============================================================
//  loop()
//  OpenPLC envuelve esto en fb_dianacore_loop(FB_DIANACORE_VARS* vars).
// =============================================================
void fb_dianacore_loop(FB_DIANACORE_VARS *vars) {
    unsigned long now = millis();

    // ---------------------------------------------------------
    //  Sync analógicas: una sola vez al arrancar
    //  aout_0..3 vienen del main.st (Out_Volt*/Out_Curr*)
    //  convertidos de 0-1023 a 0-100%
    // ---------------------------------------------------------
    if (!_ao_init) {
        aout_pct_ao1 = (int)(((long)aout_0 * 100L) / 1023L);
        aout_pct_ao2 = (int)(((long)aout_1 * 100L) / 1023L);
        aout_pct_ao3 = (int)(((long)aout_2 * 100L) / 1023L);
        aout_pct_ao4 = (int)(((long)aout_3 * 100L) / 1023L);
        _ao_init = true;
    }

    // Splash --------------------------------------------------
    if (!_splash_done) {
        bool sw = (digitalRead(ENC_SW)==LOW);
        if ((sw && !_sw_prev) || (now-_splash_ts>=SPLASH_MS)) {
            _splash_done=true; _page=PG_COCO;
        }
        _sw_prev = sw;
        if (!_in_cal && now-_last_read>=INTERVAL_MS) {
            if (_scale.is_ready()) {
                float w=_scale.get_units(3);
                _filtered=ALPHA*w+(1.0f-ALPHA)*_filtered;
                if (_filtered>-DEAD_BAND&&_filtered<DEAD_BAND) _filtered=0;
                _peso_raw=(long)_filtered;
            }
            _last_read=now;
        }
        oled_pagina=PG_COCO;
        return;
    }

    // Encoder -------------------------------------------------
    noInterrupts(); int32_t c=_enc_cnt; interrupts();
    enc_conteo=(int)constrain(c,-32768L,32767L);

    // Button debounce -----------------------------------------
    bool sw_raw=(digitalRead(ENC_SW)==LOW);
    if (sw_raw!=_sw_prev){_sw_last=now;_sw_prev=sw_raw;}
    enc_click=false;
    if (now-_sw_last>=SW_DEBOUNCE) {
        bool prev=_sw_stable; _sw_stable=sw_raw;
        enc_click=(_sw_stable&&!prev); enc_estado=_sw_stable;
    }

    int nav=enc_conteo-_last_nav;
    _last_nav=enc_conteo;

    // Reset pulsos de salida (un solo ciclo activo) -----------
    oled_retara=false; oled_cal_trig=false;
    oled_tog_ry1=false; oled_tog_ry2=false;
    oled_tog_tr1=false; oled_tog_tr2=false;

    // HMI logic -----------------------------------------------
    if (_in_cal) {
        if (nav!=0) _odo_turn(nav);
    }
    else if (_in_set) {
        if (nav!=0) {
            int step=(nav>0)?10:-10;
            switch(_set_ch) {
                case 0: aout_pct_ao1=constrain(aout_pct_ao1+step,0,100); break;
                case 1: aout_pct_ao2=constrain(aout_pct_ao2+step,0,100); break;
                case 2: aout_pct_ao3=constrain(aout_pct_ao3+step,0,100); break;
                case 3: aout_pct_ao4=constrain(aout_pct_ao4+step,0,100); break;
            }
        }
        if (enc_click) _in_set=false;
    }
    else if (_in_sub) {
        if (nav!=0) {
            int tot=(_page==PG_DOUT?DOUT_SUB_N:_page==PG_AOUT?AOUT_SUB_N:HX_SUB_N);
            _sub_idx=(_sub_idx+(nav>0?1:-1)+tot)%tot;
        }
        if (enc_click) {
            if (_page==PG_DOUT) {
                if      (_sub_idx==0){oled_tog_ry1=true;_in_sub=false;}
                else if (_sub_idx==1){oled_tog_ry2=true;_in_sub=false;}
                else if (_sub_idx==2){oled_tog_tr1=true;_in_sub=false;}
                else if (_sub_idx==3){oled_tog_tr2=true;_in_sub=false;}
                else                 {_in_sub=false;}
            } else if (_page==PG_AOUT) {
                if (_sub_idx<=3){_set_ch=_sub_idx;_in_set=true;_in_sub=false;}
                else            {_in_sub=false;}
            } else if (_page==PG_HX) {
                if      (_sub_idx==0){oled_retara=true;_scale.tare();_filtered=0;_in_sub=false;}
                else if (_sub_idx==1){oled_cal_trig=true;_in_cal=true;_in_sub=false;_cs=CS_TARE_WAIT;_cal_ts=now;_filtered=0;}
                else                 {_in_sub=false;}
            }
        }
    }
    else {
        if (nav!=0) {
            int dir=(nav>0)?1:-1;
            if (_page == PG_COCO && _edit_mode > 0) {
                if (_edit_mode == 1) {
                    _hora += dir;
                    if (_hora > 23) _hora = 0;
                    if (_hora < 0)  _hora = 23;
                } else if (_edit_mode == 2) {
                    _minuto += dir;
                    if (_minuto > 59) _minuto = 0;
                    if (_minuto < 0)  _minuto = 59;
                }
            } else {
                _page += dir;
                if (_page < PG_COCO) _page = PG_COUNT-1;
                if (_page >= PG_COUNT) _page = PG_COCO;
                _sub_idx=0;
            }
        }
        if (enc_click) {
            if (_page==PG_COCO) {
                _edit_mode++;
                if (_edit_mode > 2) _edit_mode = 0;
            }
            else if (_page==PG_DOUT||_page==PG_AOUT||_page==PG_HX){
                _in_sub=true; _sub_idx=0;
            }
        }
    }

    oled_pagina=_page;

    // Calibration FSM -----------------------------------------
    switch(_cs){
        case CS_IDLE: break;
        case CS_TARE_WAIT: if(now-_cal_ts>=2500) _cs=CS_TARE_READ; break;
        case CS_TARE_READ:
            _cal_offset=_stable_read(STABLE_N);
            _odo_val=1000;_odo_digit=0;_cs=CS_REF; break;
        case CS_REF:
            if(enc_click&&_in_cal){
                if(_odo_digit<3) _odo_digit++;
                else{_odo_digit=0;_cs=CS_WAIT_OBJ;_cal_ts=now;}
            }
            cal_ref_x10=_odo_val; cal_digit=_odo_digit; break;
        case CS_WAIT_OBJ:{
            long raw=_stable_read(3); long dr=raw-_cal_offset;
            if(abs(dr)>DETECT_THR){
                if(now-_cal_ts>=1200){
                    long avg=_stable_read(STABLE_N); float ref=_odo_val/10.0f;
                    _cal_factor=(float)(avg-_cal_offset)/ref;
                    float m=(float)(avg-_cal_offset)/_cal_factor;
                    _cal_err_g=fabsf(m-ref);
                    cal_error_x10=(int)(_cal_err_g*10.0f); _cs=CS_VERIF;
                }
            } else _cal_ts=now; break;}
        case CS_VERIF:
            if(enc_click&&_in_cal){
                float ref=_odo_val/10.0f; float pct=(_cal_err_g/ref)*100.0f;
                _cs=(pct<5.0f)?CS_SAVING:CS_TARE_WAIT; _cal_ts=now;
            } break;
        case CS_SAVING: _save_ee(); _cs=CS_DONE; _cal_ts=now; break;
        case CS_DONE:
            if(now-_cal_ts>=1500){
                _load_ee();_scale.set_scale(_cal_factor);_scale.tare();
                _filtered=0;_in_cal=false;_cs=CS_IDLE;
            } break;
    }
    cal_estado=_cs; calibrando=_in_cal; listo=!_in_cal;

    // Continuous HX711 read -----------------------------------
    if(!_in_cal && now-_last_read>=INTERVAL_MS){
        if(_scale.is_ready()){
            float w=_scale.get_units(3);
            _filtered=ALPHA*w+(1.0f-ALPHA)*_filtered;
            if(_filtered>-DEAD_BAND&&_filtered<DEAD_BAND) _filtered=0;
            _peso_estable = fabsf(_filtered-_filtered_prev)<1.0f;
            _filtered_prev=_filtered;
            _peso_raw=(long)_filtered;
        }
        _last_read=now;
    }
    peso_g=_in_cal?0:(int)constrain(_peso_raw,-32768L,32767L);

#if ENABLE_HS_COUNTER
    noInterrupts(); hs_counter=(long)_hs_raw; interrupts();
#endif

    // Render --------------------------------------------------
    if(!_oled_ok) return;
    if(now-_last_rend<OLED_MS) return;
    _last_rend=now;

    _disp.clearDisplay();
    _disp.setTextSize(1);
    _disp.setTextColor(SSD1306_WHITE,SSD1306_BLACK);

    if(_in_set)      { _render_set(vars);     _disp.display(); return; }
    if(_in_sub)      { _render_sub(vars);     _disp.display(); return; }
    if(_page==PG_HX) { _render_hx(vars, now); _disp.display(); return; }

    switch(_page){
        case PG_COCO: {
            if (now - _last_clk >= 60000) {
                _last_clk = now;
                if (_edit_mode == 0) {
                    _minuto++;
                    if (_minuto > 59) { _minuto = 0; _hora++; }
                    if (_hora > 23) _hora = 0;
                }
            }
            _disp.drawBitmap(0,0,COCO_BMP,OLED_W,OLED_H,SSD1306_WHITE);
            _disp.fillRect(0,0,128,11,SSD1306_BLACK);
            _disp.setCursor(1,2); _disp.print(F("DIANA PLC"));
            char buf_time[6];
            snprintf(buf_time, sizeof(buf_time), "%02d:%02d", _hora, _minuto);
            if (_edit_mode == 1 && ((now / 500) % 2 != 0)) {
                buf_time[0] = ' '; buf_time[1] = ' ';
            } else if (_edit_mode == 2 && ((now / 500) % 2 != 0)) {
                buf_time[3] = ' '; buf_time[4] = ' ';
            }
            _disp.setCursor(96, 2);
            _disp.print(buf_time);
            break;
        }

        case PG_DIN:
            _disp.setCursor(0,0); _disp.print(F("Digital In"));
            _disp.setCursor(90,0); _disp.print(_page); _disp.print(F("/")); _disp.print(PG_COUNT-1);
            _hline(9);
            _disp.setCursor(0,11);
            _disp.print(F("I0.0: ")); _disp.println(din_0?F("[ON]"):F("[OFF]"));
            _disp.print(F("I0.1: ")); _disp.println(din_1?F("[ON]"):F("[OFF]"));
            _disp.print(F("I0.2: ")); _disp.println(din_2?F("[ON]"):F("[OFF]"));
            _disp.print(F("I0.3: ")); _disp.println(din_3?F("[ON]"):F("[OFF]"));
#if ENABLE_HS_COUNTER
            _disp.print(F("CTR:  ")); _disp.println(hs_counter);
#else
            _disp.print(F("I0.4: ")); _disp.println(din_4?F("[ON]"):F("[OFF]"));
#endif
            break;

        case PG_AIN:{
            _disp.setCursor(0,0); _disp.print(F("Analog In"));
            _disp.setCursor(90,0); _disp.print(_page); _disp.print(F("/")); _disp.print(PG_COUNT-1);
            _hline(9);
            int v0=(int)(((long)ain_0*100L)/1023L);
            int v1=(int)(((long)ain_1*100L)/1023L);
            _disp.setCursor(0,11);
            _disp.print(F("IW0 0-10V:  ")); _disp.print(v0);    _disp.println(F("%"));
            _disp.print(F("IW1 0-10V:  ")); _disp.print(v1);    _disp.println(F("%"));
            _disp.print(F("IW2 4-20mA: ")); _disp.print(ain_2); _disp.println(F(" mA"));
            _disp.print(F("IW3 4-20mA: ")); _disp.print(ain_3); _disp.println(F(" mA"));
            break;}

        case PG_DOUT:
            _disp.setCursor(0,0); _disp.print(F("Digital Out"));
            _disp.setCursor(90,0); _disp.print(_page); _disp.print(F("/")); _disp.print(PG_COUNT-1);
            _hline(9);
            _disp.setCursor(0,11);
            _disp.print(F("RY1: ")); _disp.print(dout_0?F("[ON]"):F("[OFF]"));
            _disp.print(F(" RY2: ")); _disp.println(dout_1?F("[ON]"):F("[OFF]"));
            _disp.print(F("TR1: ")); _disp.print(dout_2?F("[ON]"):F("[OFF]"));
            _disp.print(F(" TR2: ")); _disp.println(dout_3?F("[ON]"):F("[OFF]"));
            _hline(36);
            _disp.setCursor(0,39); _disp.print(F("SW = submenu toggle"));
            break;

        case PG_AOUT:{
            _disp.setCursor(0,0); _disp.print(F("Analog Out"));
            _disp.setCursor(90,0); _disp.print(_page); _disp.print(F("/")); _disp.print(PG_COUNT-1);
            _hline(9);
            float v1=aout_pct_ao1*10.0f/100.0f;
            float v2=aout_pct_ao2*10.0f/100.0f;
            float m3=4.0f+aout_pct_ao3*16.0f/100.0f;
            float m4=4.0f+aout_pct_ao4*16.0f/100.0f;
            _disp.setCursor(0,11);
            _disp.print(F("AO1 0-10V:  ")); _disp.print(v1,1); _disp.println(F(" V"));
            _disp.print(F("AO2 0-10V:  ")); _disp.print(v2,1); _disp.println(F(" V"));
            _disp.print(F("AO3 4-20mA: ")); _disp.print(m3,1); _disp.println(F(" mA"));
            _disp.print(F("AO4 4-20mA: ")); _disp.print(m4,1); _disp.println(F(" mA"));
            _hline(55); _disp.setCursor(0,57); _disp.print(F("SW = setpoint"));
            break;}
    }
    _disp.display();
}

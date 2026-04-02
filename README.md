# 🔷 Diana Modular PLC

> Plataforma PLC industrial modular basada en **Arduino MEGA 2560** + **OpenPLC Runtime**.  
> Interfaces de señal analógicas y digitales de nivel industrial, programación en **Structured Text (IEC 61131-3)**, comunicación **RS485 Modbus RTU** y HMI OLED local. Una base sólida y abierta para construir tu propio controlador industrial.

![Platform](https://img.shields.io/badge/Platform-Arduino%20MEGA%202560-00979D?logo=arduino)
![Runtime](https://img.shields.io/badge/Runtime-OpenPLC%20v3-2c7be5)
![Language](https://img.shields.io/badge/IEC%2061131--3-Structured%20Text-f4a523)
![Protocol](https://img.shields.io/badge/Modbus%20RTU-RS485-e74c3c)
![License SW](https://img.shields.io/badge/Software-MIT%20License-2ecc71)
![License HW](https://img.shields.io/badge/Hardware%20%26%203D-Commercial%20License-8e44ad)

**Autor:** José Pardiñaz  
**Equipo:** Autonomy  
**Contacto:** [tu correo o sitio web]

---

## Tabla de Contenidos

- [¿Qué es Diana Modular PLC?](#-qué-es-diana-modular-plc)
- [Arquitectura de la plataforma](#-arquitectura-de-la-plataforma)
- [Nota importante: salidas analógicas en el MEGA](#-nota-importante-salidas-analógicas-en-el-mega)
- [Módulos de interfaz](#-módulos-de-interfaz)
- [Mapa de I/O](#-mapa-de-io)
- [Estructura del repositorio](#-estructura-del-repositorio)
- [Inicio rápido](#-inicio-rápido)
- [Programación en Structured Text](#-programación-en-structured-text)
- [Comunicación RS485 Modbus RTU](#-comunicación-rs485-modbus-rtu)
- [HMI OLED + Encoder](#-hmi-oled--encoder)
- [Extensión C++ (glueVars)](#-extensión-c-gluevars)
- [Licencia](#-licencia)

---

## 🧠 ¿Qué es Diana Modular PLC?

**Diana Modular PLC** es una plataforma abierta para diseñar y construir un controlador lógico programable (PLC) de nivel industrial sobre hardware accesible. No es una aplicación específica — es la **infraestructura del controlador**: las interfaces de señal, el firmware, las plantillas de programación ST y la comunicación industrial.

El objetivo es que quien use esta plataforma pueda enfocarse en escribir su lógica de control en estándar IEC 61131-3, sin preocuparse por la capa de hardware o comunicación.

### Lo que incluye este repositorio — Software libre (MIT)

- Plantillas ST en blanco y ejemplos comentados
- Código C++ de extensión para OLED, encoder rotativo y DAC externo
- Herramientas Python para test y monitoreo Modbus
- Documentación completa de I/O, registros Modbus y referencia ST
- Scripts de configuración del entorno OpenPLC

### Lo que tiene licencia comercial

- Esquemáticos KiCad de cada módulo (CPU, DI, DO, AI, AO)
- Archivos Gerber para fabricación de PCBs
- Modelos 3D STL de carcasas para riel DIN
- BOM detallada con referencias de proveedores

---

## 🏗️ Arquitectura de la plataforma

```
                    ┌──────────────────────────────────────────┐
                    │          DIANA MODULAR PLC CORE          │
                    │                                          │
  ┌──────────┐      │  ┌───────────────────────────────────┐  │
  │ HMI LOCAL│◀─I2C─┤  │       Arduino MEGA 2560           │  │
  │ OLED 128 │      │  │       OpenPLC Runtime v3          │  │
  │ + Encoder│─GPIO─┤  │       IEC 61131-3 ST Engine       │  │
  └──────────┘      │  └───────┬────┬─────┬────┬───────────┘  │
                    │          │    │     │    │               │
                    │   ┌──────┘    │     │    └────────┐     │
                    │   │      ┌────┘     └────┐        │     │
                    │   ▼      ▼              ▼         ▼     │
                    │  [DI]  [DO]            [AI]      [AO]   │
                    │   4×    4×              4×         4×   │
                    │  24V  NPN/            0-10V/    PWM o   │
                    │      RELAY           4-20mA    DAC ext  │
                    └─────────────────────────────┬───────────┘
                                                  │
                                             MAX485 / RS485
                                                  │
                                        ┌─────────▼──────────┐
                                        │   Modbus RTU Bus   │
                                        │   SCADA / HMI PC   │
                                        │   Otros esclavos   │
                                        └────────────────────┘
```

### Decisiones de diseño

| Componente | Elección | Justificación |
|---|---|---|
| CPU | Arduino MEGA 2560 | Target oficial de OpenPLC. 54 GPIO, 16 entradas analógicas, 4 UART, I2C y SPI nativos. Lógica 5V compatible con señales industriales. |
| Firmware | OpenPLC Runtime v3 | Implementación libre de IEC 61131-3. Mapea `%IX`, `%QX`, `%IW`, `%QW` a pines físicos y levanta Modbus RTU automáticamente. |
| Lenguaje | Structured Text | Estándar industrial universal. Portable a Siemens, Allen-Bradley, Codesys sin reaprender. |
| RS485 | MAX485 | Transceiver half-duplex estándar. Soporta redes de hasta 32 nodos a 1.2 km. |
| Salidas analógicas | PWM + filtro RC (base) / DAC externo (opcional) | Ver sección específica más abajo. |

---

## ⚠️ Nota importante: salidas analógicas en el MEGA

El Arduino MEGA 2560 **no tiene convertidor DAC (Digital-Analógico) verdadero**. Sus salidas analógicas son en realidad señales **PWM** (modulación por ancho de pulso) a ~490 Hz o ~980 Hz.

OpenPLC mapea las variables `%QW0` y `%QW1` a los pines PWM del MEGA (pines 2 y 3 por defecto).

### Opción A — PWM con filtro RC (simple, incluida en la plataforma base)

Adecuada para cargas que toleran cierta ondulación o respuesta lenta (indicadores, pilotos analógicos, referencias no críticas).

```
Pin PWM MEGA ──[R 10kΩ]──┬── Señal filtrada (0–5V aprox.)
                          │
                        [C 10µF]
                          │
                         GND

Frecuencia de corte: fc = 1 / (2π × R × C) ≈ 1.6 Hz
Rizado residual a 490 Hz: < 5 mV (con valores correctos)
```

Para escalar 0–5V a 0–10V se agrega un op-amp (LM358 / TL071) en configuración no inversora con ganancia 2.

### Opción B — DAC externo MCP4728 vía I2C (recomendado para uso industrial)

Para señales 0–10V o 4–20mA con alta precisión y respuesta rápida (variadores de frecuencia, válvulas proporcionales, lazos de control PID), se recomienda añadir el **MCP4728**: un DAC I2C de 4 canales con resolución de 12 bits y referencia interna de 2.048V.

```
Arduino MEGA (I2C) → MCP4728 → op-amp ×2.44 → 0–10V
                             → XTR116         → 4–20mA
```

El driver para MCP4728 está incluido en `firmware/mcp4728.cpp` y es opcional. La plataforma funciona sin él usando PWM + filtro.

> **Resumen:** si tu aplicación requiere señales analógicas de proceso precisas, agrega el MCP4728. Si solo necesitas referencias aproximadas, el PWM con filtro es suficiente y no requiere componentes adicionales.

---

## 🔌 Módulos de interfaz

### Módulo DI — Entradas Digitales 24VDC

Aísla señales de campo de 24VDC hacia lógica 5V mediante optoacopladores PC817. Proporciona aislamiento galvánico de 5000 Vrms.

```
Campo 24VDC ──[R 2.2kΩ]──[PC817]──── GPIO MEGA (5V lógica)

Corriente de entrada:    ~8 mA @ 24VDC
Tiempo de respuesta:     ~5 µs
```

### Módulo DO — Salidas Digitales

**Tipo NPN (transistor TIP120):** para cargas resistivas e inductivas de corriente continua.

```
GPIO MEGA ──[R 1kΩ]──[Base TIP120]
                      [Colector] ──── Carga ──── 24VDC
                      [Emisor]  ──── GND
                      [1N4007 flyback en paralelo con carga]
```

**Tipo RELAY SPDT:** para cargas de corriente alterna o alta tensión.

```
GPIO MEGA ──[R 1kΩ]──[ULN2003A]──[Bobina relay 5V]
                                   [COM / NO / NC]  ← conexión de campo
                                   Máximo: 250VAC / 10A
```

### Módulo AI — Entradas Analógicas

Acondiciona señales industriales al rango 0–5V del ADC del MEGA (10 bits, 0–1023).

```
Señal 0–10V  → Divisor R (10kΩ / 10kΩ) → 0–5V → ADC MEGA
Señal 4–20mA → Shunt 249Ω 0.1% a GND   → 1–5V → ADC MEGA
```

Nota: el ADC del MEGA tiene resolución de 10 bits (0–1023). Para 12 bits se puede usar un ADS1115 externo vía I2C.

### Módulo AO — Salidas Analógicas

Ver sección anterior. Dos rutas posibles:

```
Ruta base:     Pin PWM MEGA → filtro RC → op-amp ×2 → 0–10V
Ruta avanzada: MCP4728 I2C → op-amp    → 0–10V / 4–20mA
```

---

## 🗺️ Mapa de I/O

### Entradas Digitales — `%IX0.0–%IX0.3` · Pines 50–53

| Dirección OpenPLC | Nombre base | Pin MEGA | Señal de campo |
|---|---|---|---|
| `%IX0.0` | `DI_0` | 50 | 24VDC (optoacoplado) |
| `%IX0.1` | `DI_1` | 51 | 24VDC (optoacoplado) |
| `%IX0.2` | `DI_2` | 52 | 24VDC (optoacoplado) |
| `%IX0.3` | `DI_3` | 53 | 24VDC (optoacoplado) |

> Renombrar en el programa ST según la aplicación. Ej: `SENSOR_INICIO AT %IX0.0`.

### Salidas Digitales — `%QX0.0–%QX0.3` · Pines 2–5

| Dirección OpenPLC | Nombre base | Pin MEGA | Tipo | Capacidad |
|---|---|---|---|---|
| `%QX0.0` | `DO_0` | 2 | NPN TIP120 | 24VDC / 500mA |
| `%QX0.1` | `DO_1` | 3 | NPN TIP120 | 24VDC / 500mA |
| `%QX0.2` | `DO_2` | 4 | Relay SPDT | 250VAC / 10A |
| `%QX0.3` | `DO_3` | 5 | Relay SPDT | 250VAC / 10A |

### Entradas Analógicas — `%IW0–%IW3` · A0–A3 · Resolución 10 bits (0–1023)

| Dirección OpenPLC | Nombre base | Pin MEGA | Señales admitidas |
|---|---|---|---|
| `%IW0` | `AI_0` | A0 | 0–10V ó 4–20mA con shunt 249Ω |
| `%IW1` | `AI_1` | A1 | 0–10V ó 4–20mA con shunt 249Ω |
| `%IW2` | `AI_2` | A2 | 0–10V ó 4–20mA con shunt 249Ω |
| `%IW3` | `AI_3` | A3 | 0–10V ó 4–20mA con shunt 249Ω |

Fórmula de escalado en ST:
```pascal
valor_real := REAL(AI_0) * valor_maximo / 1023.0;
```

Para señal 4–20mA (raw entre ~204 y 1023 con shunt 249Ω a 5V):
```pascal
valor_real := (REAL(AI_0) - 204.0) * rango / (1023.0 - 204.0);
valor_real := LIMIT(0.0, valor_real, rango);
```

### Salidas Analógicas — `%QW0–%QW3` · PWM (base) o MCP4728 I2C (avanzado)

| Dirección OpenPLC | Nombre base | Pin PWM MEGA | Señal de salida |
|---|---|---|---|
| `%QW0` | `AO_0` | Pin 2 (Timer3) | 0–5V PWM filtrado / 0–10V con op-amp |
| `%QW1` | `AO_1` | Pin 3 (Timer3) | 0–5V PWM filtrado / 0–10V con op-amp |
| `%QW2` | `AO_2` | DAC externo | 0–10V ó 4–20mA (si MCP4728 presente) |
| `%QW3` | `AO_3` | DAC externo | 0–10V ó 4–20mA (si MCP4728 presente) |

Fórmula de escritura en ST:
```pascal
AO_0 := REAL_TO_INT(porcentaje * 1023.0 / 100.0);
```

### Funciones Especiales — Encoder y Stepper

| Dirección OpenPLC | Nombre base | Pin MEGA | Función |
|---|---|---|---|
| `%IX1.0` | `FAST_CTR_A` | 18 (INT3) | Encoder cuadratura — fase A |
| `%IX1.1` | `FAST_CTR_B` | 19 (INT2) | Encoder cuadratura — fase B |
| `%QX1.0` | `PTO_STEP` | 6 (OC4A) | Salida de pulsos STEP para stepper |
| `%QX1.1` | `PTO_DIR` | 7 | Señal de dirección stepper |

---

## 📁 Estructura del repositorio

```
diana-modular-plc/
│
├── README.md
├── LICENSE-SOFTWARE.md          ← MIT — todo el código y documentación
├── LICENSE-HARDWARE.md          ← Comercial — PCBs, Gerbers, STL
├── CHANGELOG.md
│
├── st/                          ← Programas Structured Text [MIT]
│   ├── template_blank.st        ← Plantilla en blanco, lista para usar
│   ├── template_io_test.st      ← Prueba de todos los I/O secuencialmente
│   ├── template_analog.st       ← Escalado de entradas y salidas analógicas
│   ├── template_modbus.st       ← Variables documentadas para uso SCADA
│   └── examples/
│       ├── blink_do.st          ← Hola mundo PLC: parpadeo de salida digital
│       ├── timers.st            ← TON, TOF, TP con ejemplos de uso
│       ├── counters.st          ← CTU, CTD, CTUD
│       ├── analog_scale.st      ← Escalado AI a unidades de ingeniería
│       └── state_machine.st     ← Patrón CASE/OF para máquinas de estado
│
├── firmware/                    ← Extensiones C++ para OpenPLC [MIT]
│   ├── glueVars.cpp             ← Punto de entrada de la extensión C++
│   ├── glueVars.h
│   ├── oled_hmi.cpp             ← Driver OLED 128×64 + menú navegable
│   ├── oled_hmi.h
│   ├── encoder.cpp              ← ISR para encoder rotativo KY-040
│   ├── encoder.h
│   ├── mcp4728.cpp              ← Driver DAC I2C 12-bit (opcional)
│   └── mcp4728.h
│
├── tools/                       ← Utilidades Python [MIT]
│   ├── modbus_scan.py           ← Escaneo y listado de registros
│   ├── modbus_test.py           ← Test de lectura y escritura Modbus
│   ├── io_monitor.py            ← Monitor de I/O en tiempo real (consola)
│   └── requirements.txt        ← pymodbus, rich, click
│
├── docs/
│   ├── quickstart.md            ← Guía de inicio paso a paso
│   ├── io_map.md                ← Mapa completo de pines y señales
│   ├── modbus_registers.md      ← Tabla de registros Modbus documentada
│   ├── st_reference.md          ← Referencia rápida de ST para esta plataforma
│   ├── openplc_setup.md         ← Instalación de OpenPLC Editor y Runtime
│   └── analog_interfaces.md    ← Diseño de interfaces analógicas (PWM vs DAC)
│
└── hardware/                    ← LICENCIA COMERCIAL
    ├── README_HARDWARE.md       ← Cómo adquirir los diseños de hardware
    ├── kicad/                   ← Esquemáticos y PCB por módulo (privado)
    ├── gerbers/                 ← Archivos de fabricación (privado)
    └── stl/                     ← Modelos 3D para impresión (privado)
```

---

## 🚀 Inicio rápido

### 1. Instalar OpenPLC Editor

```bash
# Linux (Ubuntu/Debian)
git clone https://github.com/thiagoralves/OpenPLC_Editor.git
cd OpenPLC_Editor
./install.sh
```

Windows y macOS: instalar desde [openplcproject.com](https://openplcproject.com/docs/getting-started-with-the-openplc-editor/)

### 2. Flashear el Runtime en el Arduino MEGA

El Runtime es el firmware base que transforma el MEGA en un PLC: mapea los pines según el estándar IEC 61131-3 y levanta el servidor Modbus RTU.

1. Abrir OpenPLC Editor
2. Ir a **Utilities → Upload Runtime to Arduino**
3. Target: `Arduino Mega 2560`
4. Seleccionar el puerto del MEGA (`COM3`, `/dev/ttyUSB0`, etc.)
5. Clic en **Upload** — el IDE compila y flashea automáticamente

### 3. Clonar el repositorio

```bash
git clone https://github.com/tu-usuario/diana-modular-plc.git
cd diana-modular-plc
```

### 4. Abrir la plantilla en blanco

```
OpenPLC Editor → File → Open Project
→ diana-modular-plc/st/template_blank.st
```

### 5. Compilar y transferir el programa

```
Run → Compile Project
Run → Transfer Program to PLC
  → Introducir IP o puerto serial cuando el IDE lo pida
```

### 6. Instalar herramientas Python (opcional)

```bash
cd tools
pip install -r requirements.txt

# Monitor de I/O en tiempo real
python io_monitor.py --port COM3 --slave 1

# Test de comunicación Modbus completo
python modbus_test.py --port COM3 --baud 9600
```

---

## 💻 Programación en Structured Text

### Plantilla base — estructura mínima funcional

```pascal
(* ═══════════════════════════════════════════════════════════════
   Diana Modular PLC — Plantilla base
   Autor:    José Pardiñaz / Equipo Autonomy
   Versión:  1.0
   ═══════════════════════════════════════════════════════════════ *)

PROGRAM diana_base

VAR
    (* ── Entradas Digitales ─────────────────────────────────── *)
    DI_0    AT %IX0.0 : BOOL;   (* Pin 50 — 24VDC optoacoplado *)
    DI_1    AT %IX0.1 : BOOL;   (* Pin 51 — 24VDC optoacoplado *)
    DI_2    AT %IX0.2 : BOOL;   (* Pin 52 — 24VDC optoacoplado *)
    DI_3    AT %IX0.3 : BOOL;   (* Pin 53 — 24VDC optoacoplado *)

    (* ── Salidas Digitales ───────────────────────────────────── *)
    DO_0    AT %QX0.0 : BOOL;   (* Pin 2 — NPN 24VDC/500mA *)
    DO_1    AT %QX0.1 : BOOL;   (* Pin 3 — NPN 24VDC/500mA *)
    DO_2    AT %QX0.2 : BOOL;   (* Pin 4 — Relay SPDT 250VAC/10A *)
    DO_3    AT %QX0.3 : BOOL;   (* Pin 5 — Relay SPDT 250VAC/10A *)

    (* ── Entradas Analógicas ─────────────────────────────────── *)
    AI_0    AT %IW0   : INT;    (* A0 — 0-1023 — 0-10V o 4-20mA *)
    AI_1    AT %IW1   : INT;    (* A1 — 0-1023 — 0-10V o 4-20mA *)
    AI_2    AT %IW2   : INT;    (* A2 — 0-1023 — 0-10V o 4-20mA *)
    AI_3    AT %IW3   : INT;    (* A3 — 0-1023 — 0-10V o 4-20mA *)

    (* ── Salidas Analógicas ──────────────────────────────────── *)
    AO_0    AT %QW0   : INT;    (* Pin 2 PWM — 0-1023 → 0-10V *)
    AO_1    AT %QW1   : INT;    (* Pin 3 PWM — 0-1023 → 0-10V *)
    AO_2    AT %QW2   : INT;    (* DAC externo — 0-1023 → 0-10V / 4-20mA *)
    AO_3    AT %QW3   : INT;    (* DAC externo — 0-1023 → 0-10V / 4-20mA *)

    (* ── Funciones especiales ────────────────────────────────── *)
    ENC_A   AT %IX1.0 : BOOL;  (* Pin 18 INT3 — Encoder fase A *)
    ENC_B   AT %IX1.1 : BOOL;  (* Pin 19 INT2 — Encoder fase B *)
    STEP    AT %QX1.0 : BOOL;  (* Pin 6 OC4A  — Pulsos stepper *)
    DIR     AT %QX1.1 : BOOL;  (* Pin 7       — Dir stepper *)

    (* ── Variables de usuario — declarar aquí ───────────────── *)

END_VAR

(* ── Lógica del programa ──────────────────────────────────────── *)

(* Escribe tu programa aquí *)

END_PROGRAM
```

### Temporizadores (IEC 61131-3)

```pascal
VAR
    t1 : TON;   (* ON delay  — activa tras PT desde flanco subida *)
    t2 : TOF;   (* OFF delay — desactiva tras PT desde flanco bajada *)
    t3 : TP;    (* Pulso     — salida activa exactamente PT *)
END_VAR

t1(IN := DI_0, PT := T#5s);
DO_0 := t1.Q;       (* TRUE cuando han transcurrido 5 s con DI_0=TRUE *)

t2(IN := DI_1, PT := T#2s500ms);
DO_1 := t2.Q;

t3(IN := DI_2, PT := T#500ms);
DO_2 := t3.Q;       (* Pulso de 500 ms cada vez que DI_2 sube *)
```

### Contadores (IEC 61131-3)

```pascal
VAR
    cnt_u : CTU;    (* Ascendente *)
    cnt_d : CTD;    (* Descendente *)
END_VAR

cnt_u(CU := DI_0, R := DI_3, PV := 10);
DO_0 := cnt_u.Q;    (* TRUE cuando cnt_u.CV >= 10 *)

cnt_d(CD := DI_1, LD := DI_2, PV := 10);
DO_1 := cnt_d.Q;    (* TRUE cuando cnt_d.CV = 0 *)
```

### Escalado de señales analógicas

```pascal
VAR
    temperatura  : REAL;    (* en °C *)
    presion      : REAL;    (* en bar *)
    referencia   : REAL;    (* en % *)
END_VAR

(* AI_0: sensor 0-10V = 0-200 °C *)
temperatura := REAL(AI_0) * 200.0 / 1023.0;

(* AI_1: transmisor 4-20mA = 0-10 bar
   Con shunt 249Ω: raw entre 204 (4mA) y 1023 (20mA) *)
presion := (REAL(AI_1) - 204.0) * 10.0 / (1023.0 - 204.0);
presion := LIMIT(0.0, presion, 10.0);

(* AO_0: referencia 0-100% → 0-10V *)
referencia := 75.0;
AO_0 := REAL_TO_INT(referencia * 1023.0 / 100.0);

(* AO_2: salida 4-20mA (con DAC externo)
   204 = 4mA, 1023 = 20mA *)
AO_2 := REAL_TO_INT(204.0 + referencia * (1023.0 - 204.0) / 100.0);
```

### Máquina de estados (patrón recomendado)

```pascal
VAR
    estado    : INT := 0;
    temporizador : TON;
END_VAR

CASE estado OF

    0: (* REPOSO *)
        DO_0 := FALSE;
        IF DI_0 THEN estado := 1; END_IF;

    1: (* ACTIVO *)
        DO_0 := TRUE;
        temporizador(IN := TRUE, PT := T#10s);
        IF temporizador.Q THEN
            temporizador(IN := FALSE);
            estado := 2;
        ELSIF NOT DI_0 THEN
            temporizador(IN := FALSE);
            estado := 0;
        END_IF;

    2: (* CIERRE *)
        DO_0 := FALSE;
        DO_1 := TRUE;
        estado := 0;

    ELSE
        estado := 0;   (* cualquier estado desconocido → reposo *)

END_CASE;
```

---

## 📡 Comunicación RS485 Modbus RTU

### Configuración del puerto

| Parámetro | Valor por defecto | Dónde cambiarlo |
|---|---|---|
| Slave ID | `1` | Panel web OpenPLC → Settings |
| Baud rate | `9600` bps | Panel web OpenPLC → Settings |
| Data bits | `8` | Panel web OpenPLC → Settings |
| Stop bits | `1` | Panel web OpenPLC → Settings |
| Paridad | `None` | Panel web OpenPLC → Settings |
| Puerto | `/dev/ttyUSB0` (Linux) o `COM3` (Windows) | Panel web OpenPLC → Settings |

Panel web del Runtime disponible en `http://[IP-del-PLC]:8080` cuando el MEGA está conectado por red (requiere shield Ethernet) o en modo local durante desarrollo.

### Tabla de registros

#### Salidas digitales — Coils (FC 01 leer / FC 05 escribir)

| Registro | Variable | Descripción |
|---|---|---|
| `0x0000` | `DO_0` | Salida digital 0 (NPN) |
| `0x0001` | `DO_1` | Salida digital 1 (NPN) |
| `0x0002` | `DO_2` | Relay 0 |
| `0x0003` | `DO_3` | Relay 1 |

#### Entradas digitales — Discrete Inputs (FC 02 leer)

| Registro | Variable | Descripción |
|---|---|---|
| `0x0000` | `DI_0` | Entrada digital 0 |
| `0x0001` | `DI_1` | Entrada digital 1 |
| `0x0002` | `DI_2` | Entrada digital 2 |
| `0x0003` | `DI_3` | Entrada digital 3 |

#### Entradas analógicas — Input Registers (FC 04 leer)

| Registro | Variable | Rango | Descripción |
|---|---|---|---|
| `0x0000` | `AI_0` | 0–1023 | Entrada analógica 0 |
| `0x0001` | `AI_1` | 0–1023 | Entrada analógica 1 |
| `0x0002` | `AI_2` | 0–1023 | Entrada analógica 2 |
| `0x0003` | `AI_3` | 0–1023 | Entrada analógica 3 |

#### Salidas analógicas — Holding Registers (FC 03 leer / FC 06 escribir)

| Registro | Variable | Rango | Descripción |
|---|---|---|---|
| `0x0000` | `AO_0` | 0–1023 | Salida analógica 0 |
| `0x0001` | `AO_1` | 0–1023 | Salida analógica 1 |
| `0x0002` | `AO_2` | 0–1023 | Salida analógica 2 (DAC externo) |
| `0x0003` | `AO_3` | 0–1023 | Salida analógica 3 (DAC externo) |

### Test con Python

```python
# tools/modbus_test.py
from pymodbus.client import ModbusSerialClient

client = ModbusSerialClient(
    port='/dev/ttyUSB0',   # Windows: 'COM3'
    baudrate=9600,
    stopbits=1,
    bytesize=8,
    parity='N',
    timeout=1
)

assert client.connect(), "No se pudo conectar al bus Modbus RTU"

# Leer entradas digitales
di = client.read_discrete_inputs(address=0, count=4, slave=1)
print(f"Entradas digitales: {di.bits[:4]}")

# Leer entradas analógicas
ai = client.read_input_registers(address=0, count=4, slave=1)
for i, v in enumerate(ai.registers):
    print(f"  AI_{i}: {v}  ({v * 100 / 1023:.1f}%)")

# Activar salida digital DO_0
client.write_coil(address=0, value=True, slave=1)

# Fijar salida analógica AO_0 al 50%
client.write_register(address=0, value=511, slave=1)

client.close()
```

---

## 📟 HMI OLED + Encoder

El HMI local se implementa en `firmware/glueVars.cpp`. OpenPLC invoca este archivo en cada ciclo de scan, permitiendo leer el encoder y actualizar la pantalla con datos en tiempo real de las variables `%IX`, `%IW`, `%QX`, `%QW`.

### Conexiones

| Componente | Pin MEGA | Bus |
|---|---|---|
| OLED — SDA | 20 | I2C |
| OLED — SCL | 21 | I2C |
| Encoder — A | 18 | INT3 |
| Encoder — B | 19 | INT2 |
| Encoder — SW | 16 | GPIO |

### Pantallas disponibles (configurables)

```
Pantalla 0 — Estado I/O digital    : valores de DI y DO en tiempo real
Pantalla 1 — Señales analógicas    : valores de AI y AO con barra de nivel
Pantalla 2 — Estado Modbus         : conteo de paquetes, errores, Slave ID
Pantalla 3 — Configuración         : parámetros editables con el encoder
```

| Acción encoder | Resultado |
|---|---|
| Girar → | Pantalla siguiente / incrementar valor |
| Girar ← | Pantalla anterior / decrementar valor |
| Pulsar | Entrar a parámetro / confirmar |
| Mantener 3 s | Salir sin guardar |

---

## 🔧 Extensión C++ (glueVars)

OpenPLC permite extender el firmware con C++ puro a través del archivo `glueVars.cpp`, que se ejecuta en cada ciclo de scan y tiene acceso directo a las variables del programa ST.

```cpp
// firmware/glueVars.cpp — Estructura base

#include "glueVars.h"
#include "oled_hmi.h"
#include "encoder.h"
#include "mcp4728.h"   // Eliminar si no se usa DAC externo

// Punteros a variables ST (mapeados por OpenPLC automáticamente)
extern IEC_BOOL *bool_output[BUFFER_SIZE][8];
extern IEC_INT  *int_output[BUFFER_SIZE];
extern IEC_INT  *int_input[BUFFER_SIZE];

OledHMI hmi;
Encoder enc(18, 19, 16);    // pines A, B, SW

// Instanciar DAC solo si está presente en el hardware
#ifdef USE_MCP4728
MCP4728 dac;
#endif

void glueVars() {
    // Ejecutado en cada ciclo de scan

    // Actualizar DAC con valores de %QW (opcional)
    #ifdef USE_MCP4728
    dac.setChannel(0, *int_output[0]);
    dac.setChannel(1, *int_output[1]);
    dac.setChannel(2, *int_output[2]);
    dac.setChannel(3, *int_output[3]);
    #endif

    // Leer encoder y actualizar pantalla OLED
    enc.update();
    hmi.update(enc, int_input, bool_output);
}

void setupGlue() {
    // Ejecutado una sola vez al arrancar

    Wire.begin();
    hmi.begin();
    enc.begin();

    #ifdef USE_MCP4728
    dac.begin();
    #endif
}
```

Para activar el MCP4728, agregar al momento de compilar:
```
-DUSE_MCP4728
```

---

## 📜 Licencia

Este proyecto usa dos licencias diferenciadas según el componente:

### Software — MIT License

El código fuente (ST, C++, Python), la documentación y las herramientas de test se distribuyen bajo licencia **MIT**. Puedes usarlos, modificarlos y distribuirlos libremente, incluso en productos comerciales, siempre que se conserve el aviso de copyright.

```
Copyright (c) 2025 José Pardiñaz — Equipo Autonomy
MIT License — ver LICENSE-SOFTWARE.md
```

### Hardware y modelos 3D — Licencia Comercial

Los esquemáticos KiCad, archivos PCB, Gerbers de fabricación y modelos STL de las carcasas DIN son **propietarios**. Su uso requiere adquirir una licencia comercial.

```
© 2025 José Pardiñaz — Equipo Autonomy. Todos los derechos reservados.
Hardware & 3D Models — ver LICENSE-HARDWARE.md
Contacto: [correo] | [sitio web]
```

Los archivos de hardware **no están incluidos en este repositorio público** y se entregan bajo licencia al comprador.

---

<div align="center">

**Diana Modular PLC**  
Arduino MEGA 2560 · OpenPLC Runtime · IEC 61131-3 · Modbus RTU · RS485

*Diseñado por José Pardiñaz — Equipo Autonomy*

</div>

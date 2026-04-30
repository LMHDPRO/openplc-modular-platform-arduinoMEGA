# 🔷 Diana Modular PLC

> Plataforma PLC industrial modular basada en **Arduino MEGA 2560** y **OpenPLC Runtime**.  
> Diseñada para programarse en **Structured Text (IEC 61131-3)**, con interfaces de señal analógicas y digitales de nivel industrial, comunicación **RS232** y HMI OLED local.

![Platform](https://img.shields.io/badge/Platform-Arduino%20MEGA%202560-00979D?logo=arduino)
![Runtime](https://img.shields.io/badge/Runtime-OpenPLC%20v3-2c7be5)
![Language](https://img.shields.io/badge/IEC%2061131--3-Structured%20Text-f4a523)
![Protocol](https://img.shields.io/badge/RS232-DB9%20THT-e74c3c)
![PCB](https://img.shields.io/badge/PCB-KiCad%20%7C%20JLCPCB-brightgreen)
![License SW](https://img.shields.io/badge/Software-MIT%20License-2ecc71)
![License HW](https://img.shields.io/badge/Hardware%20%26%203D-Commercial%20License-8e44ad)

**Autor:** José Pardiñaz  
**Equipo:** Autonomy

---

## ¿Qué es Diana Modular PLC?

Diana es una plataforma abierta para construir un controlador lógico programable de nivel industrial sobre hardware accesible. No está pensada para una aplicación específica — es la **base del controlador**: las interfaces de señal, el firmware, las plantillas de programación y la infraestructura de comunicación.

La arquitectura está dividida en **cuatro módulos PCB independientes** que se interconectan mediante un **backplane de bus de pines central**, permitiendo expansión, mantenimiento y sustitución modular de cada sección sin rediseñar el sistema completo.

La idea es que quien use Diana pueda enfocarse en escribir su lógica de control en un estándar industrial real, sin preocuparse por la capa de hardware ni por la comunicación.

---

## Arquitectura del sistema

```
┌─────────────────────────────────────────────────────────┐
│                   BACKPLANE (Bus de pines)               │
│         Alimentación · Señales de I/O · RS232            │
└────────┬──────────┬──────────┬──────────┬───────────────┘
         │          │          │          │
   ┌─────┴──┐  ┌────┴───┐  ┌──┴─────┐  ┌─┴──────────┐
   │  POWER │  │  MAIN  │  │  DIO   │  │    AIO     │
   │ BOARD  │  │ BOARD  │  │ BOARD  │  │   BOARD    │
   │        │  │        │  │        │  │            │
   │HiLink  │  │MEGA    │  │4xDI    │  │2xAI 0-10V  │
   │24V+5V  │  │2560    │  │24V opt │  │2xAI 4-20mA │
   │CA/CD   │  │RS232   │  │2xDO    │  │2xAO 0-10V  │
   │110VAC  │  │DB9 THT │  │24V opt │  │2xAO 4-20mA │
   │        │  │OLED+   │  │2xDO    │  │            │
   │        │  │Encoder │  │relay   │  │            │
   └────────┘  └────────┘  └────────┘  └────────────┘
```

---

## Módulos PCB

### Power Board — Fuente de alimentación

Convierte la red eléctrica CA/CD (110V AC) a los niveles de tensión necesarios para toda la plataforma mediante dos módulos HiLink industriales.

| Salida | Módulo | Uso |
|---|---|---|
| 24V DC | HiLink HLK-PM24 | Señales de campo, optoacopladores, relays |
| 5V DC | HiLink HLK-PM05 | Lógica del MEGA, OLED, encoder |

- Diseño en KiCad, 2 capas, componentes THT
- Protección de entrada con fusible
- Bornes de tornillo para conexión de red
- Conectores de salida al backplane

---

### Main Board — CPU y comunicación

Núcleo de la plataforma. Aloja el Arduino MEGA 2560, la interfaz RS232 y el HMI local.

**Microcontrolador:** Arduino MEGA 2560 corriendo OpenPLC Runtime v3, que implementa el motor de ejecución IEC 61131-3 directamente en el microcontrolador. OpenPLC gestiona el ciclo de scan, el mapa de I/O y el servidor Modbus automáticamente.

**Comunicación RS232:** interfaz serial mediante conector **DB9 macho THT**, compatible con convertidores USB-RS232 estándar y con sistemas SCADA o HMI remotas a través de nivel de señal ±12V. El IC transceiver MAX232 (o equivalente) adapta los niveles lógicos del MEGA (5V TTL) al estándar RS232.

**HMI local:** pantalla OLED 128×64 y encoder rotativo KY-040 para visualización de variables y configuración de parámetros sin necesidad de PC. Se gestiona desde la extensión C++ (`glueVars.cpp`) en cada ciclo de scan.

- Diseño en KiCad, 4 capas, componentes SMD + THT
- Puerto USB-B para programación del MEGA y transferencia de programas ST

---

### Digital I/O Board — Entradas y salidas digitales

Módulo de interfaces digitales de nivel industrial con aislamiento óptico en entradas y protección en salidas.

#### Entradas Digitales — 4 canales · 24VDC optoaisladas

Señales de campo de 24VDC aisladas ópticamente hacia la lógica del MEGA. Compatibles con pulsadores, finales de carrera, sensores inductivos, selectores y cualquier dispositivo de campo a 24V.

| Variable OpenPLC | Pin MEGA | Nombre |
|---|---|---|
| `%IX0.0` | 30 | D_INPUT1 |
| `%IX0.1` | 32 | D_INPUT2 |
| `%IX0.2` | 34 | D_INPUT3 |
| `%IX0.3` | 36 | D_INPUT4 |

#### Salidas Digitales — 4 canales

Dos tipos de salida según la carga conectada:

- **Salida transistor NPN optoaislada (24V):** para cargas de corriente continua como solenoides, lámparas 24VDC y relays externos.
- **Salida relay SPDT electromecánico:** para cargas de corriente alterna o alta tensión. Contacto libre de potencial.

| Variable OpenPLC | Pin MEGA | Tipo | Nombre |
|---|---|---|---|
| `%QX0.0` | 38 | Relay SPDT | D_Ouput_RY1 |
| `%QX0.1` | 40 | Relay SPDT | D_Ouput_RY2 |
| `%QX0.2` | 42 | Transistor NPN | D_Ouput_TR1 |
| `%QX0.3` | 44 | Transistor NPN | D_Ouput_TR2 |

Adicionalmente, el pin 2 del MEGA está asignado como `%IX0.4` (D_Input_HS) para entrada de alta velocidad o conteo rápido.

- Diseño en KiCad, 2 capas, componentes THT
- Bornes de tornillo para conexión de campo

---

### Analog I/O Board — Entradas y salidas analógicas

Módulo de interfaces analógicas industriales estándar para señales de proceso.

#### Entradas Analógicas — 4 canales · 10 bits (0–1023)

Admiten señales industriales estándar: **0–10V** y **4–20mA**. La conversión a unidades de ingeniería se realiza dentro del programa ST mediante escalado lineal.

| Variable OpenPLC | Pin MEGA | Señal | Nombre |
|---|---|---|---|
| `%IW0` | A0 | 0–10V | Input_Volt1 |
| `%IW1` | A1 | 0–10V | Input_Volt2 |
| `%IW2` | A2 | 4–20mA | Input_Curr1 |
| `%IW3` | A3 | 4–20mA | Input_Curr2 |

#### Salidas Analógicas — 4 canales

Señales de salida analógica para accionamiento de variadores de frecuencia, válvulas proporcionales y lazos PID.

| Variable OpenPLC | Salida | Rango | Nombre |
|---|---|---|---|
| `%QW0` | AO canal 0 | 0–10V | Out_Volt1 |
| `%QW1` | AO canal 1 | 0–10V | Out_Volt2 |
| `%QW2` | AO canal 2 | 4–20mA | Out_Curr1 |
| `%QW3` | AO canal 3 | 4–20mA | Out_Curr2 |

> Las salidas analógicas se implementan mediante DAC externo **MCP4728** (I2C, 4 canales, 12 bits) con etapas de acondicionamiento de señal para 0–10V y convertidor V/I para 4–20mA. Esto provee precisión industrial real, a diferencia de las salidas PWM nativas del MEGA.

- Diseño en KiCad, 4 capas, componentes SMD + THT

---

## Backplane — Bus de interconexión

El backplane es la PCB que une los cuatro módulos en un sistema coherente. Todos los módulos se conectan físicamente al backplane mediante **headers de pines macho/hembra**, lo que permite:

- Inserción y extracción de módulos individuales sin soldar
- Distribución de alimentación (24V y 5V) a todos los módulos desde la Power Board
- Ruteo de señales de I/O entre el MEGA (Main Board) y los módulos de señal
- Bus RS232 accesible desde el conector DB9 de la Main Board

---

## Cómo funciona

```
OpenPLC Editor (PC)
      │  compila y transfiere por USB
      ▼
Arduino MEGA 2560 (Main Board)
  ├── OpenPLC Runtime (IEC 61131-3 engine)
  ├── RS232 → DB9 THT → PC / SCADA / HMI remota
  ├── Backplane → Digital I/O Board → señales digitales de campo
  ├── Backplane → Analog I/O Board → señales analógicas de campo
  └── glueVars.cpp → OLED + encoder rotativo
```

El programa de control se escribe en **Structured Text (ST)** desde el OpenPLC Editor, se compila y se transfiere al MEGA por USB, que lo ejecuta de forma cíclica como un PLC real.

Para los periféricos que el runtime no cubre nativamente — pantalla OLED, encoder rotativo y DAC externo MCP4728 — se usa el mecanismo de extensión C++ de OpenPLC (`glueVars.cpp`), que se ejecuta en cada ciclo de scan junto al programa ST.

---

## Case y montaje

El sistema completo se monta en un **enclosure personalizado** diseñado en FreeCAD, compatible con **carril DIN estándar (35mm)**. El diseño incluye:

- Sujeción inferior por clips DIN impresos o mecanizados
- Aberturas laterales para bornes de campo y conector DB9
- Ventanas frontales para OLED y encoder
- Acceso posterior para USB de programación
- Diseño modular: posibilidad de extender el enclosure añadiendo módulos adicionales

Los modelos STL y los archivos FreeCAD se distribuyen bajo licencia comercial (ver sección de licencias).

---

## Fabricación PCBs

Todas las PCBs están diseñadas en **KiCad** y preparadas para fabricación directa en **JLCPCB**:

| Módulo | Capas | Tecnología principal |
|---|---|---|
| Power Board | 2 capas | THT |
| Main Board | 4 capas | SMD + THT |
| Digital I/O Board | 2 capas | THT |
| Analog I/O Board | 4 capas | SMD + THT |

Los archivos Gerber, BOM y CPL para ensamblado JLCPCB se encuentran en la carpeta `hardware/` (licencia comercial).

---

## Componentes principales

**Arduino MEGA 2560** — CPU de la plataforma. 54 pines digitales, 16 entradas analógicas, 4 puertos UART, I2C y SPI nativos. Target oficial de OpenPLC, garantiza compatibilidad total con el runtime.

**OpenPLC Runtime v3** — firmware libre que implementa el motor de ejecución IEC 61131-3. Gestiona el ciclo de scan, el mapa de I/O y la comunicación serial automáticamente.

**MAX232** — transceiver RS232 que adapta los niveles TTL del MEGA (5V) al estándar RS232 (±12V). Permite conexión directa a PC o SCADA mediante conector DB9 macho THT.

**MCP4728** — DAC I2C de 4 canales y 12 bits con referencia interna. Provee salidas analógicas precisas para señales 0–10V y 4–20mA. Se gestiona desde `glueVars.cpp`.

**HiLink HLK-PM24 / HLK-PM05** — módulos de alimentación industriales CA/DC compactos. Convierten 110V AC a 24V y 5V DC directamente en la Power Board.

**OLED 128×64 + Encoder KY-040** — HMI local navegable para visualización y configuración sin PC.

---

## Estructura del repositorio

```
diana-modular-plc/
│
├── README.md
├── LICENSE-SOFTWARE.md       ← MIT — código, plantillas, herramientas
├── LICENSE-HARDWARE.md       ← Comercial — PCBs, Gerbers, modelos 3D
│
├── st/                       ← Programas Structured Text
│   ├── template_blank.st     ← Plantilla en blanco lista para usar
│   ├── template_io_test.st   ← Prueba de todos los I/O
│   ├── template_analog.st    ← Escalado de señales analógicas
│   └── examples/             ← Ejemplos básicos comentados
│
├── firmware/                 ← Extensiones C++ para OpenPLC
│   ├── glueVars.cpp/h        ← Punto de entrada de extensiones
│   ├── oled_hmi.cpp/h        ← Driver OLED + menú navegable
│   ├── encoder.cpp/h         ← ISR encoder rotativo
│   └── mcp4728.cpp/h         ← Driver DAC I2C (salidas analógicas)
│
├── tools/                    ← Utilidades Python
│   ├── rs232_test.py         ← Test de comunicación RS232
│   ├── io_monitor.py         ← Monitor de I/O en tiempo real
│   └── requirements.txt
│
├── docs/                     ← Documentación
│   ├── quickstart.md
│   ├── io_map.md
│   ├── rs232_config.md
│   └── openplc_setup.md
│
└── hardware/                 ← LICENCIA COMERCIAL
    ├── kicad/                ← Esquemáticos y PCBs (privado)
    │   ├── power_board/
    │   ├── main_board/
    │   ├── digital_io_board/
    │   ├── analog_io_board/
    │   └── backplane/
    ├── gerbers/              ← Archivos de fabricación JLCPCB (privado)
    └── stl/                  ← Modelos 3D enclosure + RailDin (privado)
```

---

## Licencia

**Software (MIT):** el código fuente, plantillas ST, herramientas Python y documentación son libres. Puedes usarlos, modificarlos y distribuirlos, incluso en proyectos comerciales, conservando el aviso de copyright.

**Hardware y modelos 3D (Comercial):** los esquemáticos KiCad, PCBs, Gerbers, archivos de fabricación y modelos STL/FreeCAD son propietarios y no están incluidos en este repositorio público. Se entregan bajo licencia comercial. https://cults3d.com/es/usuarios/josepardinaz/modelos-3d

```
Copyright (c) 2025 José Pardiñaz, Universidad Anahuac Mayab & comunidad de Autonomy OPENPLC
```

---

<div align="center">

**Diana Modular PLC** · Arduino MEGA 2560 · OpenPLC Runtime · IEC 61131-3 · RS232

*Diseñado por José Pardiñaz — Equipo Autonomy*

</div>

# 🔷 Diana Modular PLC

> Plataforma PLC industrial modular basada en **Arduino MEGA 2560** y **OpenPLC Runtime**.  
> Diseñada para programarse en **Structured Text (IEC 61131-3)**, con interfaces de señal analógicas y digitales de nivel industrial, comunicación **RS485 Modbus RTU** y HMI OLED local.

![Platform](https://img.shields.io/badge/Platform-Arduino%20MEGA%202560-00979D?logo=arduino)
![Runtime](https://img.shields.io/badge/Runtime-OpenPLC%20v3-2c7be5)
![Language](https://img.shields.io/badge/IEC%2061131--3-Structured%20Text-f4a523)
![Protocol](https://img.shields.io/badge/Modbus%20RTU-RS485-e74c3c)
![License SW](https://img.shields.io/badge/Software-MIT%20License-2ecc71)
![License HW](https://img.shields.io/badge/Hardware%20%26%203D-Commercial%20License-8e44ad)

**Autor:** José Pardiñaz  
**Equipo:** Autonomy

---

## ¿Qué es Diana Modular PLC?

Diana es una plataforma abierta para construir un controlador lógico programable de nivel industrial sobre hardware accesible. No está pensada para una aplicación específica — es la **base del controlador**: las interfaces de señal, el firmware, las plantillas de programación y la infraestructura de comunicación.

La idea es que quien use Diana pueda enfocarse en escribir su lógica de control en un estándar industrial real, sin preocuparse por la capa de hardware ni por la comunicación.

---

## Cómo funciona

El núcleo de la plataforma es un **Arduino MEGA 2560** corriendo **OpenPLC Runtime**, un firmware libre que implementa el estándar IEC 61131-3 directamente sobre el microcontrolador. OpenPLC se encarga de mapear automáticamente las variables del programa (`%IX`, `%QX`, `%IW`, `%QW`) a los pines físicos del MEGA, y levanta un servidor **Modbus RTU** sobre el bus RS485 sin necesidad de código adicional.

El programa de control se escribe en **Structured Text (ST)** desde el OpenPLC Editor, se compila y se transfiere al MEGA, que lo ejecuta de forma cíclica como un PLC real.

Para los periféricos que el runtime no cubre de forma nativa — pantalla OLED, encoder rotativo y DAC externo — se usa el mecanismo de extensión C++ de OpenPLC (`glueVars.cpp`), que se ejecuta en cada ciclo de scan junto al programa ST.

```
OpenPLC Editor (PC)
      │  compila y transfiere por USB
      ▼
Arduino MEGA 2560
  ├── OpenPLC Runtime (IEC 61131-3 engine)
  ├── Modbus RTU server → RS485 → SCADA / HMI remota
  ├── Módulos de I/O → señales de campo
  └── glueVars.cpp → OLED + encoder + DAC
```

---

## Entradas y Salidas

### Entradas Digitales — 4 canales · 24VDC

Señales de campo de 24VDC aisladas ópticamente hacia la lógica del MEGA. Pensadas para pulsadores, finales de carrera, sensores inductivos, selectores y cualquier dispositivo de campo a 24V.

| Variable | Pin MEGA |
|---|---|
| `%IX0.0` | 50 |
| `%IX0.1` | 51 |
| `%IX0.2` | 52 |
| `%IX0.3` | 53 |

### Salidas Digitales — 4 canales

Dos tipos de salida según la carga:

- **NPN (transistor):** para cargas de corriente continua como solenoides, relays externos, lámparas 24VDC.
- **Relay SPDT:** para cargas de corriente alterna o alta tensión. Contacto libre de potencial.

| Variable | Pin MEGA | Tipo |
|---|---|---|
| `%QX0.0` | 2 | NPN |
| `%QX0.1` | 3 | NPN |
| `%QX0.2` | 4 | Relay SPDT |
| `%QX0.3` | 5 | Relay SPDT |

### Entradas Analógicas — 4 canales · 10 bits (0–1023)

Admiten señales industriales estándar: **0–10V** y **4–20mA**. La conversión a unidades de ingeniería se hace dentro del programa ST mediante escalado lineal.

| Variable | Pin MEGA | Señal admitida |
|---|---|---|
| `%IW0` | A0 | 0–10V / 4–20mA |
| `%IW1` | A1 | 0–10V / 4–20mA |
| `%IW2` | A2 | 0–10V / 4–20mA |
| `%IW3` | A3 | 0–10V / 4–20mA |

### Salidas Analógicas — 4 canales

El Arduino MEGA no tiene DAC verdadero — sus salidas analógicas son señales PWM. OpenPLC mapea `%QW0` y `%QW1` a pines PWM del MEGA, que pueden filtrarse con un circuito RC para obtener una tensión aproximada de 0–10V.

Para aplicaciones que requieren señales analógicas precisas (variadores de frecuencia, válvulas proporcionales, lazos PID), la plataforma soporta un DAC externo **MCP4728** vía I2C de 4 canales y 12 bits, con salidas de 0–10V y 4–20mA.

| Variable | Salida base (PWM) | Salida avanzada (DAC I2C) |
|---|---|---|
| `%QW0` | PWM filtrado → 0–10V | MCP4728 ch0 → 0–10V |
| `%QW1` | PWM filtrado → 0–10V | MCP4728 ch1 → 0–10V |
| `%QW2` | — | MCP4728 ch2 → 4–20mA |
| `%QW3` | — | MCP4728 ch3 → 4–20mA |

### Funciones Especiales

| Variable | Pin MEGA | Función |
|---|---|---|
| `%IX1.0` | 18 (INT3) | Encoder cuadratura — fase A |
| `%IX1.1` | 19 (INT2) | Encoder cuadratura — fase B |
| `%QX1.0` | 6 (OC4A) | Salida de pulsos STEP — motor stepper |
| `%QX1.1` | 7 | Señal de dirección — motor stepper |

---

## Componentes principales

**Arduino MEGA 2560** — CPU de la plataforma. 54 pines digitales, 16 entradas analógicas, 4 puertos UART, I2C y SPI nativos. Es uno de los targets oficiales de OpenPLC, lo que garantiza compatibilidad total con el runtime.

**OpenPLC Runtime v3** — firmware libre que implementa el motor de ejecución IEC 61131-3 directamente en el microcontrolador. Gestiona el ciclo de scan, el mapa de I/O y el servidor Modbus RTU de forma automática.

**Structured Text (IEC 61131-3)** — lenguaje de programación estándar de la industria. Portable entre PLCs de diferentes fabricantes (Siemens, Allen-Bradley, Codesys). Toda la lógica de control del usuario se escribe en ST desde el OpenPLC Editor.

**MAX485** — transceiver RS485 half-duplex que conecta el MEGA al bus de campo. Permite redes Modbus RTU de hasta 32 dispositivos a distancias de hasta 1.2 km.

**MCP4728 (opcional)** — DAC I2C de 4 canales y 12 bits con referencia interna. Se usa cuando las salidas analógicas necesitan precisión industrial real (0–10V y 4–20mA). No es necesario si las aplicaciones toleran señal PWM filtrada.

**OLED 128×64 + Encoder KY-040** — HMI local para visualización de variables y configuración de parámetros sin necesidad de PC. Se gestiona desde la extensión C++ (`glueVars.cpp`) en cada ciclo de scan.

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
│   ├── glueVars.cpp/h        ← Punto de entrada
│   ├── oled_hmi.cpp/h        ← Driver OLED + menú navegable
│   ├── encoder.cpp/h         ← ISR encoder rotativo
│   └── mcp4728.cpp/h         ← Driver DAC I2C (opcional)
│
├── tools/                    ← Utilidades Python
│   ├── modbus_test.py        ← Test de comunicación Modbus
│   ├── io_monitor.py         ← Monitor de I/O en tiempo real
│   └── requirements.txt
│
├── docs/                     ← Documentación
│   ├── quickstart.md
│   ├── io_map.md
│   ├── modbus_registers.md
│   └── openplc_setup.md
│
└── hardware/                 ← LICENCIA COMERCIAL
    ├── kicad/                ← Esquemáticos y PCB (privado)
    ├── gerbers/              ← Archivos de fabricación (privado)
    └── stl/                  ← Modelos 3D para impresión (privado)
```

---

## Licencia

**Software (MIT):** el código fuente, plantillas ST, herramientas Python y documentación son libres. Puedes usarlos, modificarlos y distribuirlos, incluso en proyectos comerciales, conservando el aviso de copyright.

**Hardware y modelos 3D (Comercial):** los esquemáticos KiCad, PCBs, Gerbers y archivos STL son propietarios y no están incluidos en este repositorio público. Se entregan bajo licencia comercial. https://cults3d.com/es/usuarios/josepardinaz/modelos-3d

```
Copyright (c) 2025 José Pardiñaz, Universidad Anahuac Mayab & comunidad de Autonomy OPENPLC
```

---

<div align="center">

**Diana Modular PLC** · Arduino MEGA 2560 · OpenPLC Runtime · IEC 61131-3 · Modbus RTU

*Diseñado por José Pardiñaz — Equipo Autonomy*

</div>

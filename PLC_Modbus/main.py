"""
PAR PLC Monitor — Modbus RTU
Diseño de Interfaces Analógicas y Digitales | Ordinario 2026
"""

import sys
import serial.tools.list_ports
from PySide6.QtWidgets import (
    QApplication, QMainWindow, QWidget, QVBoxLayout, QHBoxLayout,
    QTabWidget, QLabel, QPushButton, QComboBox, QGridLayout,
    QGroupBox, QFrame, QSpinBox, QSlider, QProgressBar,
    QStatusBar, QSplitter, QScrollArea, QDoubleSpinBox,
    QCheckBox, QTextEdit, QSizePolicy, QDialog
)
from PySide6.QtCore import Qt, QTimer, QThread, Signal, QDateTime
from PySide6.QtGui import QFont, QPalette, QColor, QPainter, QPen, QBrush, QPixmap
import pymodbus.client as modbus_client
from pymodbus.exceptions import ModbusException
import time
from collections import deque

# ─── Constantes Modbus ────────────────────────────────────────────────────────
# Coils (Digital Outputs) - Read/Write  → FC1 read, FC5 write
COIL_RY1   = 0   # %QX0.0 → D_OuputRY1
COIL_RY2   = 1   # %QX0.1 → D_OuputRY2
COIL_TR1   = 2   # %QX0.2 → D_OuputTR1
COIL_TR2   = 3   # %QX0.3 → D_OuputTR2

# Discrete Inputs (Digital Inputs) - Read Only → FC2
DI_INPUT1  = 0   # %IX0.0 → D_INPUT1
DI_INPUT2  = 1   # %IX0.1 → D_INPUT2
DI_INPUT3  = 2   # %IX0.2 → D_INPUT3
DI_INPUT4  = 3   # %IX0.3 → D_INPUT4
DI_INPUT_HS= 4   # %IX0.4 → D_Input_HS

# Input Registers (Analog Inputs) - Read Only → FC4
IR_VOLT1   = 0   # %IW0 → Input_Volt1
IR_VOLT2   = 1   # %IW1 → Input_Volt2
IR_CURR1   = 2   # %IW2 → Input_Curr1
IR_CURR2   = 3   # %IW3 → Input_Curr2

# Holding Registers (Analog Outputs) - Read/Write → FC3 read, FC6 write
HR_OUT_VOLT1 = 0  # %QW0 → Out_Volt1
HR_OUT_VOLT2 = 1  # %QW1 → Out_Volt2
HR_OUT_CURR1 = 2  # %QW2 → Out_Curr1
HR_OUT_CURR2 = 3  # %QW3 → Out_Curr2

SLAVE_ID = 1

# ─── Colores ──────────────────────────────────────────────────────────────────
C_BG       = "#0d1117"
C_SURFACE  = "#161b22"
C_BORDER   = "#30363d"
C_TEXT     = "#e6edf3"
C_MUTED    = "#8b949e"
C_GREEN    = "#3fb950"
C_RED      = "#f85149"
C_BLUE     = "#58a6ff"
C_ORANGE   = "#d29922"
C_PURPLE   = "#bc8cff"
C_YELLOW   = "#e3b341"

STYLESHEET = f"""
QMainWindow, QDialog {{
    background-color: {C_BG};
    color: {C_TEXT};
}}
QWidget {{
    background-color: {C_BG};
    color: {C_TEXT};
    font-family: 'Segoe UI', sans-serif;
    font-size: 13px;
}}
QTabWidget::pane {{
    border: 1px solid {C_BORDER};
    background-color: {C_SURFACE};
    border-radius: 6px;
}}
QTabBar::tab {{
    background-color: {C_BG};
    color: {C_MUTED};
    padding: 8px 20px;
    border: 1px solid {C_BORDER};
    border-bottom: none;
    border-top-left-radius: 6px;
    border-top-right-radius: 6px;
    min-width: 120px;
}}
QTabBar::tab:selected {{
    background-color: {C_SURFACE};
    color: {C_TEXT};
    border-bottom: 2px solid {C_BLUE};
}}
QTabBar::tab:hover {{
    background-color: {C_SURFACE};
    color: {C_TEXT};
}}
QGroupBox {{
    border: 1px solid {C_BORDER};
    border-radius: 8px;
    margin-top: 12px;
    padding: 12px;
    font-weight: bold;
    color: {C_MUTED};
    font-size: 12px;
}}
QGroupBox::title {{
    subcontrol-origin: margin;
    left: 12px;
    padding: 0 6px;
}}
QPushButton {{
    background-color: {C_SURFACE};
    color: {C_TEXT};
    border: 1px solid {C_BORDER};
    border-radius: 6px;
    padding: 8px 16px;
    font-weight: 600;
}}
QPushButton:hover {{
    background-color: #21262d;
    border-color: {C_BLUE};
}}
QPushButton:pressed {{
    background-color: #0d419d;
}}
QPushButton:disabled {{
    color: {C_MUTED};
    border-color: {C_BORDER};
}}
QPushButton#btn_connect {{
    background-color: #196c2e;
    border-color: {C_GREEN};
    color: {C_GREEN};
    font-weight: 700;
}}
QPushButton#btn_connect:hover {{
    background-color: #238636;
}}
QPushButton#btn_disconnect {{
    background-color: #6e1c1c;
    border-color: {C_RED};
    color: {C_RED};
    font-weight: 700;
}}
QPushButton#on_btn {{
    background-color: #196c2e;
    border-color: {C_GREEN};
    color: {C_GREEN};
}}
QPushButton#off_btn {{
    background-color: #6e1c1c;
    border-color: {C_RED};
    color: {C_RED};
}}
QComboBox {{
    background-color: {C_SURFACE};
    color: {C_TEXT};
    border: 1px solid {C_BORDER};
    border-radius: 6px;
    padding: 6px 12px;
    min-width: 150px;
}}
QComboBox::drop-down {{
    border: none;
    width: 20px;
}}
QComboBox QAbstractItemView {{
    background-color: {C_SURFACE};
    color: {C_TEXT};
    border: 1px solid {C_BORDER};
    selection-background-color: #21262d;
}}
QSpinBox, QDoubleSpinBox {{
    background-color: {C_SURFACE};
    color: {C_TEXT};
    border: 1px solid {C_BORDER};
    border-radius: 6px;
    padding: 6px;
}}
QProgressBar {{
    background-color: {C_SURFACE};
    border: 1px solid {C_BORDER};
    border-radius: 4px;
    text-align: center;
    color: {C_TEXT};
    height: 20px;
}}
QProgressBar::chunk {{
    background-color: {C_BLUE};
    border-radius: 3px;
}}
QSlider::groove:horizontal {{
    background: {C_BORDER};
    height: 6px;
    border-radius: 3px;
}}
QSlider::handle:horizontal {{
    background: {C_BLUE};
    width: 16px;
    height: 16px;
    margin: -5px 0;
    border-radius: 8px;
}}
QSlider::sub-page:horizontal {{
    background: {C_BLUE};
    border-radius: 3px;
}}
QTextEdit {{
    background-color: {C_SURFACE};
    color: {C_TEXT};
    border: 1px solid {C_BORDER};
    border-radius: 6px;
    font-family: 'Consolas', monospace;
    font-size: 12px;
}}
QScrollBar:vertical {{
    background: {C_BG};
    width: 8px;
    border-radius: 4px;
}}
QScrollBar::handle:vertical {{
    background: {C_BORDER};
    border-radius: 4px;
    min-height: 20px;
}}
QLabel#title_label {{
    font-size: 22px;
    font-weight: 700;
    color: {C_TEXT};
}}
QLabel#subtitle_label {{
    font-size: 13px;
    color: {C_MUTED};
}}
QLabel#value_large {{
    font-size: 32px;
    font-weight: 700;
    color: {C_BLUE};
}}
QLabel#value_medium {{
    font-size: 20px;
    font-weight: 600;
    color: {C_TEXT};
}}
QLabel#status_ok {{
    color: {C_GREEN};
    font-weight: 700;
}}
QLabel#status_err {{
    color: {C_RED};
    font-weight: 700;
}}
QFrame#card {{
    background-color: {C_SURFACE};
    border: 1px solid {C_BORDER};
    border-radius: 8px;
}}
QFrame#divider {{
    background-color: {C_BORDER};
    max-height: 1px;
}}
"""

# ─── Worker Thread ─────────────────────────────────────────────────────────────
class ModbusWorker(QThread):
    data_ready   = Signal(dict)
    error_signal = Signal(str)
    connected    = Signal()
    disconnected = Signal()

    def __init__(self):
        super().__init__()
        self.client   = None
        self.running  = False
        self.port     = ""
        self.baud     = 115200
        self.slave_id = SLAVE_ID
        self._pending_writes = []

    def connect(self, port, baud, slave_id=1):
        self.port     = port
        self.baud     = baud
        self.slave_id = slave_id
        self.running  = True
        self.start()

    def disconnect(self):
        self.running = False

    def write_coil(self, address, value):
        self._pending_writes.append(("coil", address, value))

    def write_holding(self, address, value):
        self._pending_writes.append(("holding", address, value))

    def run(self):
        try:
            self.client = modbus_client.ModbusSerialClient(
                port=self.port,
                baudrate=self.baud,
                bytesize=8,
                parity='N',
                stopbits=1,
                timeout=1
            )
            if not self.client.connect():
                self.error_signal.emit(f"No se pudo conectar al puerto {self.port}")
                return
            self.connected.emit()
        except Exception as e:
            self.error_signal.emit(str(e))
            return

        while self.running:
            try:
                # Writes pendientes
                for write in self._pending_writes[:]:
                    if write[0] == "coil":
                        self.client.write_coil(write[1], write[2], slave=self.slave_id)
                    elif write[0] == "holding":
                        self.client.write_register(write[1], write[2], slave=self.slave_id)
                    self._pending_writes.remove(write)

                data = {}

                # Leer Coils (DO) → FC1
                r = self.client.read_coils(0, 4, slave=self.slave_id)
                if not r.isError():
                    data['coils'] = r.bits[:4]

                # Leer Entradas Digitales → FC2
                r = self.client.read_discrete_inputs(0, 5, slave=self.slave_id)
                if not r.isError():
                    data['di'] = r.bits[:5]

                # Leer Input Registers (AI) → FC4
                r = self.client.read_input_registers(0, 4, slave=self.slave_id)
                if not r.isError():
                    data['ir'] = r.registers

                # Leer Holding Registers (AO) → FC3
                r = self.client.read_holding_registers(0, 4, slave=self.slave_id)
                if not r.isError():
                    data['hr'] = r.registers

                if data:
                    self.data_ready.emit(data)

            except Exception as e:
                self.error_signal.emit(str(e))

            time.sleep(0.2)

        if self.client:
            self.client.close()
        self.disconnected.emit()


# ─── Widget: LED Indicator ─────────────────────────────────────────────────────
class LedIndicator(QWidget):
    def __init__(self, color_on=C_GREEN, color_off="#2d2d2d", size=18):
        super().__init__()
        self._on = False
        self._color_on  = QColor(color_on)
        self._color_off = QColor(color_off)
        self._size = size
        self.setFixedSize(size, size)

    def setState(self, on: bool):
        self._on = on
        self.update()

    def paintEvent(self, e):
        p = QPainter(self)
        p.setRenderHint(QPainter.RenderHint.Antialiasing)
        color = self._color_on if self._on else self._color_off
        p.setBrush(QBrush(color))
        glow = QColor(color)
        glow.setAlpha(80)
        pen = QPen(glow, 2)
        p.setPen(pen)
        p.drawEllipse(2, 2, self._size-4, self._size-4)


# ─── Widget: Mini Chart (últimos N valores) ────────────────────────────────────
class MiniChart(QWidget):
    def __init__(self, color=C_BLUE, max_val=1023, n=60):
        super().__init__()
        self._data    = deque([0]*n, maxlen=n)
        self._color   = QColor(color)
        self._max_val = max_val
        self.setMinimumHeight(60)
        self.setMinimumWidth(200)

    def push(self, value):
        self._data.append(value)
        self.update()

    def paintEvent(self, e):
        p = QPainter(self)
        p.setRenderHint(QPainter.RenderHint.Antialiasing)
        w, h = self.width(), self.height()

        # Fondo
        p.fillRect(0, 0, w, h, QColor(C_SURFACE))

        # Grid horizontal
        p.setPen(QPen(QColor(C_BORDER), 1))
        for i in range(1, 4):
            y = int(h * i / 4)
            p.drawLine(0, y, w, y)

        # Línea de datos
        data = list(self._data)
        n = len(data)
        if n < 2:
            return

        p.setPen(QPen(self._color, 2))
        step = w / (n - 1)
        pts = []
        for i, v in enumerate(data):
            x = int(i * step)
            y = int(h - (v / max(self._max_val, 1)) * h)
            y = max(2, min(h-2, y))
            pts.append((x, y))

        for i in range(len(pts)-1):
            p.drawLine(pts[i][0], pts[i][1], pts[i+1][0], pts[i+1][1])

        # Fill bajo la curva
        fill_color = QColor(self._color)
        fill_color.setAlpha(30)
        p.setBrush(QBrush(fill_color))
        p.setPen(Qt.PenStyle.NoPen)
        from PySide6.QtGui import QPolygon
        from PySide6.QtCore import QPoint
        poly = [QPoint(pts[0][0], h)]
        for pt in pts:
            poly.append(QPoint(pt[0], pt[1]))
        poly.append(QPoint(pts[-1][0], h))
        p.drawPolygon(poly)


# ─── Card helper ──────────────────────────────────────────────────────────────
def make_card(layout):
    frame = QFrame()
    frame.setObjectName("card")
    frame.setLayout(layout)
    return frame


# ─── Tab: Conexión ─────────────────────────────────────────────────────────────
class ConnectionTab(QWidget):
    connect_requested    = Signal(str, int, int)
    disconnect_requested = Signal()

    def __init__(self):
        super().__init__()
        self._build()

    def _build(self):
        main = QVBoxLayout(self)
        main.setContentsMargins(40, 40, 40, 40)
        main.setSpacing(24)

        # Header
        title = QLabel("Configuración de Conexión")
        title.setObjectName("title_label")
        sub = QLabel("Selecciona el puerto COM y parámetros Modbus RTU")
        sub.setObjectName("subtitle_label")
        main.addWidget(title)
        main.addWidget(sub)

        line = QFrame(); line.setObjectName("divider"); line.setFixedHeight(1)
        main.addWidget(line)

        # Formulario
        form_layout = QGridLayout()
        form_layout.setSpacing(16)
        form_layout.setColumnStretch(1, 1)

        # Puerto COM
        form_layout.addWidget(QLabel("Puerto COM:"), 0, 0)
        self.combo_port = QComboBox()
        self._refresh_ports()
        form_layout.addWidget(self.combo_port, 0, 1)

        btn_refresh = QPushButton("↻ Refrescar")
        btn_refresh.clicked.connect(self._refresh_ports)
        form_layout.addWidget(btn_refresh, 0, 2)

        # Baud Rate
        form_layout.addWidget(QLabel("Baud Rate:"), 1, 0)
        self.combo_baud = QComboBox()
        for b in [9600, 19200, 38400, 57600, 115200]:
            self.combo_baud.addItem(str(b), b)
        self.combo_baud.setCurrentText("115200")
        form_layout.addWidget(self.combo_baud, 1, 1)

        # Slave ID
        form_layout.addWidget(QLabel("Slave ID:"), 2, 0)
        self.spin_slave = QSpinBox()
        self.spin_slave.setRange(1, 247)
        self.spin_slave.setValue(1)
        form_layout.addWidget(self.spin_slave, 2, 1)

        form_card_layout = QVBoxLayout()
        form_card_layout.addLayout(form_layout)
        main.addWidget(make_card(form_card_layout))

        # Botones
        btn_row = QHBoxLayout()
        self.btn_connect = QPushButton("⚡ Conectar")
        self.btn_connect.setObjectName("btn_connect")
        self.btn_connect.setMinimumHeight(44)
        self.btn_connect.clicked.connect(self._on_connect)

        self.btn_disconnect = QPushButton("✕ Desconectar")
        self.btn_disconnect.setObjectName("btn_disconnect")
        self.btn_disconnect.setMinimumHeight(44)
        self.btn_disconnect.setEnabled(False)
        self.btn_disconnect.clicked.connect(self.disconnect_requested.emit)

        btn_row.addWidget(self.btn_connect)
        btn_row.addWidget(self.btn_disconnect)
        btn_row.addStretch()
        main.addLayout(btn_row)

        # Estado
        self.lbl_status = QLabel("● Desconectado")
        self.lbl_status.setObjectName("status_err")
        self.lbl_status.setFont(QFont("Segoe UI", 13, QFont.Weight.Bold))
        main.addWidget(self.lbl_status)

        main.addStretch()

    def _refresh_ports(self):
        self.combo_port.clear()
        ports = serial.tools.list_ports.comports()
        for p in ports:
            self.combo_port.addItem(f"{p.device} — {p.description}", p.device)
        if not ports:
            self.combo_port.addItem("No hay puertos disponibles", "")

    def _on_connect(self):
        port = self.combo_port.currentData()
        baud = self.combo_baud.currentData()
        slave = self.spin_slave.value()
        if port:
            self.connect_requested.emit(port, baud, slave)

    def set_connected(self, ok: bool):
        self.btn_connect.setEnabled(not ok)
        self.btn_disconnect.setEnabled(ok)
        if ok:
            self.lbl_status.setText("● Conectado")
            self.lbl_status.setObjectName("status_ok")
        else:
            self.lbl_status.setText("● Desconectado")
            self.lbl_status.setObjectName("status_err")
        self.lbl_status.style().unpolish(self.lbl_status)
        self.lbl_status.style().polish(self.lbl_status)


# ─── Tab: Entradas Digitales ───────────────────────────────────────────────────
class DigitalInputTab(QWidget):
    DI_NAMES = ["D_INPUT1 (P30)", "D_INPUT2 (P32)", "D_INPUT3 (P34)",
                "D_INPUT4 (P36)", "D_Input_HS (P2)"]

    def __init__(self):
        super().__init__()
        self.leds   = []
        self.labels = []
        self._build()

    def _build(self):
        main = QVBoxLayout(self)
        main.setContentsMargins(30, 30, 30, 30)
        main.setSpacing(20)

        title = QLabel("Entradas Digitales")
        title.setObjectName("title_label")
        main.addWidget(title)

        grid = QGridLayout()
        grid.setSpacing(16)

        for i, name in enumerate(self.DI_NAMES):
            card_layout = QHBoxLayout()
            card_layout.setSpacing(14)

            led = LedIndicator(C_GREEN, "#1a2a1a", 22)
            self.leds.append(led)

            lbl_name = QLabel(name)
            lbl_name.setFont(QFont("Segoe UI", 13, QFont.Weight.Bold))

            lbl_val = QLabel("OFF")
            lbl_val.setObjectName("status_err")
            lbl_val.setFont(QFont("Segoe UI", 12, QFont.Weight.Bold))
            lbl_val.setMinimumWidth(40)
            self.labels.append(lbl_val)

            card_layout.addWidget(led)
            card_layout.addWidget(lbl_name)
            card_layout.addStretch()
            card_layout.addWidget(lbl_val)

            card = make_card(card_layout)
            card.setMinimumHeight(56)
            grid.addWidget(card, i // 2, i % 2)

        main.addLayout(grid)
        main.addStretch()

    def update_data(self, bits):
        for i, (led, lbl) in enumerate(zip(self.leds, self.labels)):
            val = bits[i] if i < len(bits) else False
            led.setState(val)
            if val:
                lbl.setText("ON")
                lbl.setObjectName("status_ok")
            else:
                lbl.setText("OFF")
                lbl.setObjectName("status_err")
            lbl.style().unpolish(lbl); lbl.style().polish(lbl)


# ─── Tab: Salidas Digitales ────────────────────────────────────────────────────
class DigitalOutputTab(QWidget):
    write_coil = Signal(int, bool)

    DO_NAMES = [
        ("RY1", "Relé 1 (P38)", COIL_RY1, C_GREEN),
        ("RY2", "Relé 2 (P40)", COIL_RY2, C_GREEN),
        ("TR1", "Transistor 1 (P42)", COIL_TR1, C_ORANGE),
        ("TR2", "Transistor 2 (P44)", COIL_TR2, C_ORANGE),
    ]

    def __init__(self):
        super().__init__()
        self.leds   = []
        self.states = [False]*4
        self._build()

    def _build(self):
        main = QVBoxLayout(self)
        main.setContentsMargins(30, 30, 30, 30)
        main.setSpacing(20)

        title = QLabel("Salidas Digitales")
        title.setObjectName("title_label")
        main.addWidget(title)
        sub = QLabel("Control manual de relés y transistores")
        sub.setObjectName("subtitle_label")
        main.addWidget(sub)

        grid = QGridLayout()
        grid.setSpacing(16)

        for i, (short, name, coil_addr, color) in enumerate(self.DO_NAMES):
            card_layout = QVBoxLayout()
            card_layout.setSpacing(10)

            # Header
            top = QHBoxLayout()
            led = LedIndicator(color, "#1a1a2a", 22)
            self.leds.append(led)
            lbl = QLabel(name)
            lbl.setFont(QFont("Segoe UI", 13, QFont.Weight.Bold))
            top.addWidget(led)
            top.addWidget(lbl)
            top.addStretch()
            card_layout.addLayout(top)

            # Botones
            btn_row = QHBoxLayout()
            btn_on = QPushButton("ON")
            btn_on.setObjectName("on_btn")
            btn_on.setMinimumHeight(36)
            btn_off = QPushButton("OFF")
            btn_off.setObjectName("off_btn")
            btn_off.setMinimumHeight(36)

            btn_on.clicked.connect(lambda checked, a=coil_addr: self.write_coil.emit(a, True))
            btn_off.clicked.connect(lambda checked, a=coil_addr: self.write_coil.emit(a, False))

            btn_row.addWidget(btn_on)
            btn_row.addWidget(btn_off)
            card_layout.addLayout(btn_row)

            card = make_card(card_layout)
            grid.addWidget(card, i // 2, i % 2)

        main.addLayout(grid)
        main.addStretch()

    def update_data(self, bits):
        for i, led in enumerate(self.leds):
            val = bits[i] if i < len(bits) else False
            led.setState(val)
            self.states[i] = val


# ─── Tab: Entradas Analógicas ──────────────────────────────────────────────────
class AnalogInputTab(QWidget):
    AI_CFG = [
        ("Voltaje 1", "Input_Volt1", "%IW0", "A0", C_BLUE,   "volt"),
        ("Voltaje 2", "Input_Volt2", "%IW1", "A1", C_PURPLE, "volt"),
        ("Corriente 1", "Input_Curr1", "%IW2", "A2", C_GREEN, "curr"),
        ("Corriente 2", "Input_Curr2", "%IW3", "A3", C_ORANGE,"curr"),
    ]

    def __init__(self):
        super().__init__()
        self.bars    = []
        self.val_lbls = []
        self.pct_lbls = []
        self.charts  = []
        self._build()

    def _pct_volt(self, raw): return int((raw * 100) / 1023)
    def _pct_curr(self, raw): return max(0, int(((raw - 204) * 100) / 816))

    def _build(self):
        main = QVBoxLayout(self)
        main.setContentsMargins(30, 30, 30, 30)
        main.setSpacing(16)

        title = QLabel("Entradas Analógicas")
        title.setObjectName("title_label")
        main.addWidget(title)

        scroll = QScrollArea()
        scroll.setWidgetResizable(True)
        scroll.setFrameShape(QFrame.Shape.NoFrame)
        inner = QWidget()
        inner_layout = QVBoxLayout(inner)
        inner_layout.setSpacing(16)

        for name, var, addr, pin, color, kind in self.AI_CFG:
            card_layout = QVBoxLayout()
            card_layout.setSpacing(8)

            # Título
            row1 = QHBoxLayout()
            lbl_name = QLabel(f"  {name}")
            lbl_name.setFont(QFont("Segoe UI", 13, QFont.Weight.Bold))
            lbl_addr = QLabel(f"{addr}  •  Pin {pin}")
            lbl_addr.setObjectName("subtitle_label")
            row1.addWidget(lbl_name)
            row1.addStretch()
            row1.addWidget(lbl_addr)
            card_layout.addLayout(row1)

            # Valor + %
            row2 = QHBoxLayout()
            val_lbl = QLabel("0")
            val_lbl.setObjectName("value_large")
            val_lbl.setFont(QFont("Segoe UI", 28, QFont.Weight.Bold))
            val_lbl.setStyleSheet(f"color: {color};")
            pct_lbl = QLabel("0 %")
            pct_lbl.setObjectName("value_medium")
            pct_lbl.setStyleSheet(f"color: {C_MUTED};")
            self.val_lbls.append(val_lbl)
            self.pct_lbls.append(pct_lbl)
            row2.addWidget(val_lbl)
            row2.addWidget(QLabel(" raw  "))
            row2.addWidget(pct_lbl)
            row2.addStretch()
            card_layout.addLayout(row2)

            # Barra
            bar = QProgressBar()
            bar.setRange(0, 100)
            bar.setValue(0)
            bar.setFormat("")
            bar.setStyleSheet(f"QProgressBar::chunk {{ background-color: {color}; }}")
            self.bars.append(bar)
            card_layout.addWidget(bar)

            # Mini gráfica
            chart = MiniChart(color=color, max_val=1023)
            self.charts.append((chart, kind))
            card_layout.addWidget(chart)

            inner_layout.addWidget(make_card(card_layout))

        inner_layout.addStretch()
        scroll.setWidget(inner)
        main.addWidget(scroll)

    def update_data(self, regs):
        for i, (bar, val_lbl, pct_lbl, (chart, kind)) in enumerate(
                zip(self.bars, self.val_lbls, self.pct_lbls, self.charts)):
            raw = regs[i] if i < len(regs) else 0
            pct = self._pct_volt(raw) if kind == "volt" else self._pct_curr(raw)
            val_lbl.setText(str(raw))
            pct_lbl.setText(f"{pct} %")
            bar.setValue(pct)
            chart.push(raw)


# ─── Tab: Salidas Analógicas ───────────────────────────────────────────────────
class AnalogOutputTab(QWidget):
    write_holding = Signal(int, int)

    AO_CFG = [
        ("Out Volt1", "%QW0", "P5",  HR_OUT_VOLT1, C_BLUE),
        ("Out Volt2", "%QW1", "P6",  HR_OUT_VOLT2, C_PURPLE),
        ("Out Curr1", "%QW2", "P7",  HR_OUT_CURR1, C_GREEN),
        ("Out Curr2", "%QW3", "P8",  HR_OUT_CURR2, C_ORANGE),
    ]

    def __init__(self):
        super().__init__()
        self.sliders  = []
        self.spins    = []
        self.cur_lbls = []
        self._build()

    def _build(self):
        main = QVBoxLayout(self)
        main.setContentsMargins(30, 30, 30, 30)
        main.setSpacing(16)

        title = QLabel("Salidas Analógicas")
        title.setObjectName("title_label")
        main.addWidget(title)
        sub = QLabel("Rango: 0–1023 (10-bit PWM)")
        sub.setObjectName("subtitle_label")
        main.addWidget(sub)

        for name, addr, pin, hr_addr, color in self.AO_CFG:
            card_layout = QVBoxLayout()
            card_layout.setSpacing(10)

            row1 = QHBoxLayout()
            lbl = QLabel(f"  {name}")
            lbl.setFont(QFont("Segoe UI", 13, QFont.Weight.Bold))
            lbl_addr = QLabel(f"{addr}  •  Pin {pin}")
            lbl_addr.setObjectName("subtitle_label")
            row1.addWidget(lbl)
            row1.addStretch()
            row1.addWidget(lbl_addr)
            card_layout.addLayout(row1)

            # Valor actual leído
            cur_lbl = QLabel("Actual: 0")
            cur_lbl.setStyleSheet(f"color: {C_MUTED};")
            self.cur_lbls.append(cur_lbl)
            card_layout.addWidget(cur_lbl)

            row2 = QHBoxLayout()
            slider = QSlider(Qt.Orientation.Horizontal)
            slider.setRange(0, 1023)
            slider.setValue(0)
            slider.setStyleSheet(f"QSlider::sub-page:horizontal {{ background: {color}; }}")

            spin = QSpinBox()
            spin.setRange(0, 1023)
            spin.setValue(0)
            spin.setFixedWidth(80)

            btn_send = QPushButton("Enviar")
            btn_send.setFixedWidth(80)

            # Sync slider ↔ spin
            slider.valueChanged.connect(spin.setValue)
            spin.valueChanged.connect(slider.setValue)
            btn_send.clicked.connect(
                lambda checked, a=hr_addr, s=spin: self.write_holding.emit(a, s.value()))

            self.sliders.append(slider)
            self.spins.append(spin)

            row2.addWidget(slider)
            row2.addWidget(spin)
            row2.addWidget(btn_send)
            card_layout.addLayout(row2)

            main.addWidget(make_card(card_layout))

        main.addStretch()

    def update_data(self, regs):
        for i, lbl in enumerate(self.cur_lbls):
            val = regs[i] if i < len(regs) else 0
            lbl.setText(f"Actual: {val}")


# ─── Tab: Consola / Log ────────────────────────────────────────────────────────
class ConsoleTab(QWidget):
    def __init__(self):
        super().__init__()
        self._build()

    def _build(self):
        main = QVBoxLayout(self)
        main.setContentsMargins(30, 30, 30, 30)
        main.setSpacing(12)

        row = QHBoxLayout()
        title = QLabel("Consola / Log")
        title.setObjectName("title_label")
        row.addWidget(title)
        row.addStretch()
        btn_clear = QPushButton("Limpiar")
        btn_clear.setFixedWidth(90)
        row.addWidget(btn_clear)
        main.addLayout(row)

        self.text = QTextEdit()
        self.text.setReadOnly(True)
        main.addWidget(self.text)

        btn_clear.clicked.connect(self.text.clear)

    def log(self, msg, level="INFO"):
        colors = {"INFO": C_MUTED, "OK": C_GREEN, "ERR": C_RED, "WARN": C_ORANGE}
        color = colors.get(level, C_MUTED)
        ts = QDateTime.currentDateTime().toString("hh:mm:ss.zzz")
        self.text.append(
            f'<span style="color:{C_MUTED}">[{ts}]</span> '
            f'<span style="color:{color}">[{level}]</span> '
            f'<span style="color:{C_TEXT}">{msg}</span>'
        )


# ─── Tab: Acerca de ───────────────────────────────────────────────────────────
class AboutTab(QWidget):
    def __init__(self):
        super().__init__()
        self._build()

    def _build(self):
        main = QVBoxLayout(self)
        main.setContentsMargins(40, 40, 40, 40)
        main.setSpacing(20)
        main.setAlignment(Qt.AlignmentFlag.AlignTop)

        title = QLabel("PAR PLC Monitor")
        title.setObjectName("title_label")
        title.setFont(QFont("Segoe UI", 24, QFont.Weight.Bold))
        main.addWidget(title)

        sub = QLabel("Monitor Modbus RTU para Arduino Mega 2560 + OpenPLC Runtime")
        sub.setObjectName("subtitle_label")
        main.addWidget(sub)

        line = QFrame(); line.setObjectName("divider"); line.setFixedHeight(1)
        main.addWidget(line)

        info_layout = QGridLayout()
        info_layout.setSpacing(12)
        info_layout.setColumnStretch(1, 1)

        def info_row(label, value, row, color=C_TEXT):
            l = QLabel(label)
            l.setStyleSheet(f"color: {C_MUTED};")
            v = QLabel(value)
            v.setStyleSheet(f"color: {color}; font-weight: 600;")
            info_layout.addWidget(l, row, 0)
            info_layout.addWidget(v, row, 1)

        info_row("Materia:",    "Diseño de Interfaces Analógicas y Digitales", 0)
        info_row("Tipo:",       "Ordinario", 1)
        info_row("Proyecto:",   "Diseño y fabricación de una PCB para un PLC", 2, C_BLUE)
        info_row("Profesor:",   "Dr. Rodrigo Solis Ortega", 3, C_PURPLE)
        info_row("Fecha entrega:", "11 de mayo de 2026", 4, C_ORANGE)

        main.addWidget(make_card(info_layout))

        # Alumnos
        alumnos_layout = QVBoxLayout()
        alumnos_title = QLabel("Equipo")
        alumnos_title.setFont(QFont("Segoe UI", 14, QFont.Weight.Bold))
        alumnos_title.setStyleSheet(f"color: {C_TEXT};")
        alumnos_layout.addWidget(alumnos_title)

        alumnos = [
            ("👤", "Alejandro Castillo Castro",               C_BLUE),
            ("👤", "William Alejandro Monje Cano",            C_TEXT),
            ("👤", "José Eduardo Pardiñaz Mercado",           C_TEXT),
            ("👤", "Daniela de la Peña Pasos",                C_TEXT),
            ("👤", "Alejandra Montserrat Rodríguez Maldonado",C_TEXT),
            ("👤", "Romina Solar Carvallo",                   C_TEXT),
        ]
        for icon, nombre, color in alumnos:
            row = QHBoxLayout()
            lbl = QLabel(f"  {icon}  {nombre}")
            lbl.setStyleSheet(f"color: {color}; font-size: 13px;")
            row.addWidget(lbl)
            row.addStretch()
            alumnos_layout.addLayout(row)

        main.addWidget(make_card(alumnos_layout))
        main.addStretch()


# ─── Ventana Principal ─────────────────────────────────────────────────────────
class MainWindow(QMainWindow):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("PAR PLC Monitor — Modbus RTU")
        self.setMinimumSize(1000, 700)
        self.resize(1200, 800)

        self.worker = ModbusWorker()
        self.worker.data_ready.connect(self._on_data)
        self.worker.error_signal.connect(self._on_error)
        self.worker.connected.connect(self._on_connected)
        self.worker.disconnected.connect(self._on_disconnected)

        self._build_ui()
        self.setStyleSheet(STYLESHEET)

    def _build_ui(self):
        central = QWidget()
        self.setCentralWidget(central)
        root = QVBoxLayout(central)
        root.setContentsMargins(0, 0, 0, 0)
        root.setSpacing(0)

        # Header bar
        header = QWidget()
        header.setFixedHeight(52)
        header.setStyleSheet(f"background-color: {C_SURFACE}; border-bottom: 1px solid {C_BORDER};")
        h_layout = QHBoxLayout(header)
        h_layout.setContentsMargins(20, 0, 20, 0)

        logo = QLabel("⬡ PAR PLC Monitor")
        logo.setFont(QFont("Segoe UI", 14, QFont.Weight.Bold))
        logo.setStyleSheet(f"color: {C_BLUE};")
        h_layout.addWidget(logo)
        h_layout.addStretch()

        self.lbl_conn_status = QLabel("● Sin conexión")
        self.lbl_conn_status.setStyleSheet(f"color: {C_RED}; font-weight: 700;")
        h_layout.addWidget(self.lbl_conn_status)

        self.lbl_scan = QLabel("")
        self.lbl_scan.setStyleSheet(f"color: {C_MUTED}; margin-left: 16px;")
        h_layout.addWidget(self.lbl_scan)

        root.addWidget(header)

        # Tabs
        self.tabs = QTabWidget()
        self.tabs.setDocumentMode(True)

        self.tab_conn   = ConnectionTab()
        self.tab_di     = DigitalInputTab()
        self.tab_do     = DigitalOutputTab()
        self.tab_ai     = AnalogInputTab()
        self.tab_ao     = AnalogOutputTab()
        self.tab_log    = ConsoleTab()
        self.tab_about  = AboutTab()

        self.tabs.addTab(self.tab_conn,  "🔌  Conexión")
        self.tabs.addTab(self.tab_di,    "⬇  Entradas DIG")
        self.tabs.addTab(self.tab_do,    "⬆  Salidas DIG")
        self.tabs.addTab(self.tab_ai,    "〰  Entradas AN")
        self.tabs.addTab(self.tab_ao,    "〰  Salidas AN")
        self.tabs.addTab(self.tab_log,   "📋  Consola")
        self.tabs.addTab(self.tab_about, "ℹ  Acerca de")

        root.addWidget(self.tabs)

        # Signals
        self.tab_conn.connect_requested.connect(self._do_connect)
        self.tab_conn.disconnect_requested.connect(self._do_disconnect)
        self.tab_do.write_coil.connect(self.worker.write_coil)
        self.tab_ao.write_holding.connect(self.worker.write_holding)

        # Scan counter
        self._scan_count = 0
        self._timer_scan = QTimer()
        self._timer_scan.timeout.connect(self._update_scan_rate)
        self._timer_scan.start(1000)

    def _do_connect(self, port, baud, slave):
        self.tab_log.log(f"Conectando a {port} @ {baud} baud, Slave {slave}...", "INFO")
        self.worker.connect(port, baud, slave)

    def _do_disconnect(self):
        self.tab_log.log("Desconectando...", "WARN")
        self.worker.disconnect()

    def _on_connected(self):
        self.tab_conn.set_connected(True)
        self.lbl_conn_status.setText("● Conectado")
        self.lbl_conn_status.setStyleSheet(f"color: {C_GREEN}; font-weight: 700;")
        self.tab_log.log("Conexión establecida", "OK")

    def _on_disconnected(self):
        self.tab_conn.set_connected(False)
        self.lbl_conn_status.setText("● Sin conexión")
        self.lbl_conn_status.setStyleSheet(f"color: {C_RED}; font-weight: 700;")
        self.tab_log.log("Desconectado", "WARN")

    def _on_error(self, msg):
        self.tab_log.log(msg, "ERR")

    def _on_data(self, data):
        self._scan_count += 1
        if 'di' in data:
            self.tab_di.update_data(data['di'])
        if 'coils' in data:
            self.tab_do.update_data(data['coils'])
        if 'ir' in data:
            self.tab_ai.update_data(data['ir'])
        if 'hr' in data:
            self.tab_ao.update_data(data['hr'])

    def _update_scan_rate(self):
        if self._scan_count > 0:
            self.lbl_scan.setText(f"{self._scan_count} scans/s")
            self._scan_count = 0

    def closeEvent(self, e):
        self.worker.disconnect()
        self.worker.wait(2000)
        super().closeEvent(e)


def main():
    app = QApplication(sys.argv)
    app.setApplicationName("PAR PLC Monitor")
    win = MainWindow()
    win.show()
    sys.exit(app.exec())


if __name__ == "__main__":
    main()
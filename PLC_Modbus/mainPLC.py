"""
PAR PLC Monitor — SCADA HMI Modbus RTU v3.1
Diseño de Interfaces Analógicas y Digitales
(Mapeo Exacto - Sin TARA)
"""

import sys
import os
import json
import serial.tools.list_ports
from PySide6.QtWidgets import (
    QApplication, QMainWindow, QWidget, QVBoxLayout, QHBoxLayout,
    QTabWidget, QLabel, QPushButton, QComboBox, QGridLayout,
    QGroupBox, QFrame, QSpinBox, QSlider, QProgressBar,
    QTextEdit, QLineEdit, QDoubleSpinBox
)
from PySide6.QtCore import Qt, QTimer, QThread, Signal, QDateTime
from PySide6.QtGui import QFont, QColor, QPainter, QPen, QBrush
import pymodbus.client as modbus_client
import pyqtgraph as pg
import time
from collections import deque

# ─── Sistema de Configuración Persistente ──────────────────────────────────────
CONFIG_FILE = "scada_config_v3.json"

def load_config():
    if os.path.exists(CONFIG_FILE):
        try:
            with open(CONFIG_FILE, 'r', encoding='utf-8') as f: return json.load(f)
        except: return {}
    return {}

def save_config(cfg):
    with open(CONFIG_FILE, 'w', encoding='utf-8') as f: json.dump(cfg, f, indent=4)

APP_CONFIG = load_config()

# ─── Constantes Modbus ────────────────────────────────────────────────────────
SLAVE_ID = 1

# ─── Colores SCADA ─────────────────────────────────────────────────────────────
C_BG       = "#090c10"
C_SURFACE  = "#161b22"
C_BORDER   = "#30363d"
C_TEXT     = "#e6edf3"
C_MUTED    = "#8b949e"
C_GREEN    = "#3fb950"
C_RED      = "#f85149"
C_BLUE     = "#58a6ff"
C_ORANGE   = "#d29922"
C_PURPLE   = "#bc8cff"

STYLESHEET = f"""
QMainWindow, QDialog {{ background-color: {C_BG}; color: {C_TEXT}; }}
QWidget {{ background-color: {C_BG}; color: {C_TEXT}; font-family: 'Segoe UI', sans-serif; font-size: 13px; }}
QTabWidget::pane {{ border: 1px solid {C_BORDER}; background-color: {C_SURFACE}; border-radius: 6px; }}
QTabBar::tab {{ background-color: {C_BG}; color: {C_MUTED}; padding: 10px 24px; border: 1px solid {C_BORDER}; border-bottom: none; border-top-left-radius: 6px; border-top-right-radius: 6px; min-width: 140px; font-weight: bold; font-size: 14px; }}
QTabBar::tab:selected {{ background-color: {C_SURFACE}; color: {C_BLUE}; border-bottom: 2px solid {C_BLUE}; }}
QGroupBox {{ border: 1px solid {C_BORDER}; border-radius: 8px; margin-top: 14px; padding: 16px; font-weight: bold; color: {C_BLUE}; font-size: 14px; }}
QGroupBox::title {{ subcontrol-origin: margin; left: 12px; padding: 0 6px; }}
QPushButton {{ background-color: {C_SURFACE}; color: {C_TEXT}; border: 1px solid {C_BORDER}; border-radius: 6px; padding: 8px 16px; font-weight: 600; }}
QPushButton:hover {{ background-color: #21262d; border-color: {C_BLUE}; }}
QComboBox, QSpinBox, QDoubleSpinBox {{ background-color: {C_BG}; color: {C_TEXT}; border: 1px solid {C_BORDER}; border-radius: 6px; padding: 6px 12px; }}
QProgressBar {{ background-color: {C_BG}; border: none; border-radius: 4px; text-align: center; color: transparent; height: 8px; }}
QProgressBar::chunk {{ border-radius: 4px; }}
QSlider::groove:horizontal {{ background: {C_BG}; height: 8px; border-radius: 4px; border: 1px solid {C_BORDER}; }}
QSlider::handle:horizontal {{ background: {C_TEXT}; width: 18px; height: 18px; margin: -6px 0; border-radius: 9px; }}
QTextEdit {{ background-color: {C_SURFACE}; color: {C_TEXT}; border: 1px solid {C_BORDER}; border-radius: 6px; font-family: 'Consolas', monospace; font-size: 12px; }}
QLabel#title_label {{ font-size: 20px; font-weight: 800; color: {C_TEXT}; text-transform: uppercase; letter-spacing: 1px; }}
QLabel#value_large {{ font-size: 30px; font-weight: 800; color: {C_TEXT}; }}
QLabel#lcd_counter {{ font-family: 'Consolas', monospace; font-size: 42px; font-weight: 900; color: #00ff00; background-color: #051405; border: 2px solid #00ff00; border-radius: 6px; padding: 12px; letter-spacing: 4px; }}
QFrame#card {{ background-color: {C_SURFACE}; border: 1px solid {C_BORDER}; border-radius: 8px; }}
QFrame#card[alarm="true"] {{ background-color: #2b1414; border: 2px solid {C_RED}; }}
"""

# ─── Worker Thread (Modbus RTU) ────────────────────────────────────────────────
class ModbusWorker(QThread):
    data_ready = Signal(dict)
    error_signal = Signal(str)
    connected, disconnected = Signal(), Signal()

    def __init__(self):
        super().__init__()
        self.client, self.running, self._pending_writes = None, False, []

    def connect(self, port, baud, slave_id=1):
        self.port, self.baud, self.slave_id = port, baud, slave_id
        self.running = True; self.start()

    def disconnect(self): self.running = False

    def write_coil(self, address, value): self._pending_writes.append(("coil", address, value))
    def write_holding(self, address, value): self._pending_writes.append(("holding", address, value))

    def run(self):
        try:
            self.client = modbus_client.ModbusSerialClient(
                port=self.port, baudrate=self.baud, bytesize=8, parity='N', stopbits=1, timeout=0.2
            )
            if not self.client.connect():
                self.error_signal.emit(f"Fallo de conexión en {self.port}"); return
            self.connected.emit()
        except Exception as e:
            self.error_signal.emit(str(e)); return

        while self.running:
            try:
                for w in self._pending_writes[:]:
                    if w[0] == "coil": self.client.write_coil(w[1], w[2], slave=self.slave_id)
                    elif w[0] == "holding": self.client.write_register(w[1], w[2], slave=self.slave_id)
                    self._pending_writes.remove(w)
                    time.sleep(0.01)

                data = {}
                # Salidas Digitales (0-3)
                r_coil = self.client.read_coils(0, 4, slave=self.slave_id)
                if not r_coil.isError(): data['coils'] = r_coil.bits[:4]

                # Entradas Digitales (0-4)
                r_di = self.client.read_discrete_inputs(0, 5, slave=self.slave_id)
                if not r_di.isError(): data['di'] = r_di.bits[:5]

                # Entradas Analógicas (0-4: 4 canales + 1 registro para el HSC acumulado)
                r_ir = self.client.read_input_registers(0, 5, slave=self.slave_id)
                if not r_ir.isError(): data['ir'] = r_ir.registers

                # Salidas Analógicas (0-3)
                r_hr = self.client.read_holding_registers(0, 4, slave=self.slave_id)
                if not r_hr.isError(): data['hr'] = r_hr.registers

                if data: self.data_ready.emit(data)
            except Exception as e:
                if "Timeout" not in str(e): self.error_signal.emit(f"Error Modbus: {e}")
            time.sleep(0.1)

        if self.client: self.client.close()
        self.disconnected.emit()

# ─── Componentes Gráficos ──────────────────────────────────────────────────────
class EditableTitle(QLineEdit):
    def __init__(self, config_key, default_text, color=C_TEXT, font_size=14):
        super().__init__()
        self.config_key, self.default_text = config_key, default_text
        self.setText(APP_CONFIG.get(config_key, default_text))
        self.base_style = f"background: transparent; color: {color}; font-size: {font_size}px; font-weight: bold; border: 1px dashed transparent; padding: 2px;"
        self.edit_style = f"background: {C_BG}; color: {C_TEXT}; font-size: {font_size}px; font-weight: bold; border: 1px dashed {C_BLUE}; border-radius: 4px;"
        self.setStyleSheet(self.base_style); self.setReadOnly(True)

    def mouseDoubleClickEvent(self, event):
        self.setReadOnly(False); self.setStyleSheet(self.edit_style); self.setFocus(); self.selectAll()

    def focusOutEvent(self, event):
        self.setReadOnly(True); self.setStyleSheet(self.base_style)
        APP_CONFIG[self.config_key] = self.text().strip() or self.default_text
        save_config(APP_CONFIG)
        
    def keyPressEvent(self, event):
        if event.key() in (Qt.Key.Key_Return, Qt.Key.Key_Enter): self.clearFocus()
        else: super().keyPressEvent(event)

class LedIndicator(QWidget):
    def __init__(self, color_on=C_GREEN, size=20):
        super().__init__()
        self._on, self._c_on, self._c_off, self._size = False, QColor(color_on), QColor("#1a1a2a"), size
        self.setFixedSize(size, size)

    def setState(self, on): self._on = on; self.update()

    def paintEvent(self, e):
        p = QPainter(self); p.setRenderHint(QPainter.RenderHint.Antialiasing)
        c = self._c_on if self._on else self._c_off
        p.setBrush(QBrush(c)); p.setPen(QPen(c, 2))
        p.drawEllipse(2, 2, self._size-4, self._size-4)

class InteractiveChart(QWidget):
    def __init__(self, color=C_BLUE, max_val=10.0, n=150):
        super().__init__()
        layout = QVBoxLayout(self); layout.setContentsMargins(0, 0, 0, 0)
        self.setMinimumHeight(120)
        pg.setConfigOption('background', 'transparent'); pg.setConfigOption('foreground', C_MUTED)
        self.pw = pg.PlotWidget(); self.pw.showGrid(x=True, y=True, alpha=0.2); self.pw.setYRange(0, max_val)
        self.pw.getAxis('bottom').setStyle(showValues=False); self.pw.getAxis('left').setWidth(30)
        layout.addWidget(self.pw)
        self._data, self.x_data = deque([0]*n, maxlen=n), list(range(n))
        brush = QColor(color); brush.setAlpha(30)
        self.curve = self.pw.plot(self.x_data, list(self._data), pen=pg.mkPen(color=color, width=2.5), fillLevel=0, fillBrush=pg.mkBrush(brush))

    def push(self, value):
        self._data.append(value); self.curve.setData(self.x_data, list(self._data))

def make_card(layout):
    f = QFrame(); f.setObjectName("card"); f.setLayout(layout)
    return f

# ─── Pestaña 1: Conexión ───────────────────────────────────────────────────────
class ConnectionTab(QWidget):
    connect_requested = Signal(str, int, int)
    disconnect_requested = Signal()

    def __init__(self):
        super().__init__()
        main = QVBoxLayout(self)
        main.setContentsMargins(40, 40, 40, 40); main.setSpacing(24)

        main.addWidget(QLabel("Módulo de Conexión RTU", objectName="title_label"))
        
        form_layout = QGridLayout(); form_layout.setSpacing(16)
        self.combo_port = QComboBox(); self._refresh_ports()
        btn_refresh = QPushButton("↻ Refrescar")
        btn_refresh.clicked.connect(self._refresh_ports)
        self.combo_baud = QComboBox(); self.combo_baud.addItems(["9600", "19200", "38400", "57600", "115200"]); self.combo_baud.setCurrentText("115200")
        self.spin_slave = QSpinBox(); self.spin_slave.setRange(1, 247); self.spin_slave.setValue(1)

        form_layout.addWidget(QLabel("Puerto COM:"), 0, 0); form_layout.addWidget(self.combo_port, 0, 1); form_layout.addWidget(btn_refresh, 0, 2)
        form_layout.addWidget(QLabel("Baud Rate:"), 1, 0); form_layout.addWidget(self.combo_baud, 1, 1)
        form_layout.addWidget(QLabel("Slave ID:"), 2, 0); form_layout.addWidget(self.spin_slave, 2, 1)
        main.addWidget(make_card(form_layout))

        btn_row = QHBoxLayout()
        self.btn_connect = QPushButton("⚡ Iniciar Conexión")
        self.btn_connect.setStyleSheet(f"background-color: #196c2e; color: {C_GREEN}; height: 40px;")
        self.btn_connect.clicked.connect(lambda: self.connect_requested.emit(self.combo_port.currentData(), int(self.combo_baud.currentText()), self.spin_slave.value()))
        self.btn_disconnect = QPushButton("✕ Detener")
        self.btn_disconnect.setStyleSheet(f"background-color: #6e1c1c; color: {C_RED}; height: 40px;"); self.btn_disconnect.setEnabled(False)
        self.btn_disconnect.clicked.connect(self.disconnect_requested.emit)

        btn_row.addWidget(self.btn_connect); btn_row.addWidget(self.btn_disconnect); btn_row.addStretch()
        main.addLayout(btn_row); main.addStretch()

    def _refresh_ports(self):
        self.combo_port.clear()
        for p in serial.tools.list_ports.comports(): self.combo_port.addItem(p.device, p.device)

    def set_connected(self, ok):
        self.btn_connect.setEnabled(not ok); self.btn_disconnect.setEnabled(ok)

# ─── Pestaña 2: Panel Digital (Con HSC) ────────────────────────────────────────
class DigitalPanelTab(QWidget):
    write_coil = Signal(int, bool)
    
    DI_NAMES = [
        ("di_in1", "D_INPUT1", "Pin 30"), 
        ("di_in2", "D_INPUT2", "Pin 32"), 
        ("di_in3", "D_INPUT3", "Pin 34"), 
        ("di_in4", "D_INPUT4", "Pin 36")
    ]
    
    DO_NAMES = [
        ("do_ry1", "D_Output_RY1", "Pin 38", 0, C_GREEN), 
        ("do_ry2", "D_Output_RY2", "Pin 40", 1, C_GREEN), 
        ("do_tr1", "D_Output_TR1", "Pin 42", 2, C_ORANGE), 
        ("do_tr2", "D_Output_TR2", "Pin 44", 3, C_ORANGE)
    ]

    def __init__(self):
        super().__init__()
        self.di_leds, self.di_lbls, self.do_leds = [], [], []
        self._build()

    def _build(self):
        main = QVBoxLayout(self); main.setContentsMargins(20, 20, 20, 20)
        split = QHBoxLayout(); split.setSpacing(20)

        left_col = QVBoxLayout()
        gb_in = QGroupBox("Entradas Digitales (%IX0.0 a %IX0.3)")
        lay_in = QVBoxLayout(gb_in); lay_in.setSpacing(12)
        for conf_key, def_name, pin in self.DI_NAMES:
            row = QHBoxLayout(); led = LedIndicator(C_BLUE)
            lbl = EditableTitle(conf_key, f"{def_name} ({pin})", font_size=13)
            status = QLabel("OFF", styleSheet=f"color: {C_RED}; font-weight: bold;")
            self.di_leds.append(led); self.di_lbls.append(status)
            row.addWidget(led); row.addWidget(lbl, 1); row.addWidget(status)
            lay_in.addLayout(row)
        left_col.addWidget(gb_in)

        # HSC Display
        gb_hsc = QGroupBox("Módulo de Conteo Rápido (HSC)")
        lay_hsc = QVBoxLayout(gb_hsc)
        lay_hsc.addWidget(QLabel("D_Input_HS | Mapeado al Registro %IW4", styleSheet=f"color:{C_MUTED}; font-size:11px;"))
        self.lbl_hsc = QLabel("000000", objectName="lcd_counter")
        self.lbl_hsc.setAlignment(Qt.AlignmentFlag.AlignRight)
        lay_hsc.addWidget(self.lbl_hsc)
        left_col.addWidget(gb_hsc)
        left_col.addStretch()
        split.addLayout(left_col)

        gb_out = QGroupBox("Salidas Digitales (%QX0.0 a %QX0.3)")
        lay_out = QVBoxLayout(gb_out); lay_out.setSpacing(16)
        for conf_key, def_name, pin, addr, color in self.DO_NAMES:
            c_lay = QVBoxLayout(); top = QHBoxLayout()
            led = LedIndicator(color)
            lbl = EditableTitle(conf_key, f"{def_name} ({pin})", font_size=13)
            top.addWidget(led); top.addWidget(lbl, 1); self.do_leds.append(led); c_lay.addLayout(top)
            
            btn_row = QHBoxLayout()
            b_on = QPushButton("ACTIVAR"); b_on.setStyleSheet(f"color: {C_GREEN}; border-color: {C_GREEN};")
            b_off = QPushButton("CORTAR"); b_off.setStyleSheet(f"color: {C_RED}; border-color: {C_RED};")
            b_on.clicked.connect(lambda c, a=addr: self.write_coil.emit(a, True))
            b_off.clicked.connect(lambda c, a=addr: self.write_coil.emit(a, False))
            btn_row.addWidget(b_on); btn_row.addWidget(b_off); c_lay.addLayout(btn_row)
            lay_out.addWidget(make_card(c_lay))
        lay_out.addStretch()
        split.addWidget(gb_out)
        main.addLayout(split)

    def update_di(self, bits):
        for i, (led, lbl) in enumerate(zip(self.di_leds, self.di_lbls)):
            v = bits[i] if i < len(bits) else False
            led.setState(v)
            lbl.setText("ON" if v else "OFF")
            lbl.setStyleSheet(f"color: {C_GREEN if v else C_RED}; font-weight: bold;")

    def update_do(self, bits):
        for i, led in enumerate(self.do_leds): led.setState(bits[i] if i < len(bits) else False)
        
    def update_hsc(self, count):
        self.lbl_hsc.setText(f"{count:06d}")

# ─── Pestaña 3: Dashboard Analógico (Escalado Simple - 4 Entradas) ─────────────
class AnalogDashboardTab(QWidget):
    write_holding = Signal(int, int)
    log_event = Signal(str, str)

    # config_key, default_name, pin, color, unit, map_min, map_max, default_limit
    AI_CFG = [
        ("ai_v1", "Input_Volt1", "Pin A0", C_BLUE, "V", 0.0, 10.0, 8.5),
        ("ai_v2", "Input_Volt2", "Pin A1", C_PURPLE, "V", 0.0, 10.0, 8.5),
        ("ai_c1", "Input_Curr1", "Pin A2", C_GREEN, "mA", 4.0, 20.0, 18.0),
        ("ai_c2", "Input_Curr2", "Pin A3", C_ORANGE, "mA", 4.0, 20.0, 18.0),
    ]

    AO_CFG = [
        ("ao_v1", "Out_Volt1", "Pin 5", 0, C_BLUE), 
        ("ao_v2", "Out_Volt2", "Pin 6", 1, C_PURPLE),
        ("ao_c1", "Out_Curr1", "Pin 7", 2, C_GREEN), 
        ("ao_c2", "Out_Curr2", "Pin 8", 3, C_ORANGE)
    ]

    def __init__(self):
        super().__init__()
        self.ai_cards, self.bars, self.val_lbls, self.charts, self.alarm_lbls, self.titles, self.limit_spins = [], [], [], [], [], [], []
        self.ao_sliders, self.ao_spins, self.ao_cur_lbls = [], [], []
        self.alarm_states = [False]*4
        self._build()
        self.blink_state = False
        self.blink_timer = QTimer(self); self.blink_timer.timeout.connect(self._blink_alarms); self.blink_timer.start(500)

    def _build(self):
        main = QVBoxLayout(self); main.setContentsMargins(20, 20, 20, 20); main.setSpacing(20)

        gb_in = QGroupBox("Entradas Analógicas %IW0 a %IW3 (Escalado)")
        grid_in = QGridLayout(gb_in); grid_in.setSpacing(16)
        
        for i, (cfg_key, def_name, pin, color, unit, m_min, m_max, def_lim) in enumerate(self.AI_CFG):
            c_lay = QVBoxLayout(); c_lay.setSpacing(4)
            
            row1 = QHBoxLayout()
            lbl_title = EditableTitle(cfg_key, f"● {def_name} ({pin})", color=color)
            self.titles.append(lbl_title)
            
            lbl_alarm = QLabel("⚠ ALERTA"); lbl_alarm.setStyleSheet(f"color: {C_RED}; font-weight: 800; background-color: #401010; padding: 2px 6px; border-radius: 4px;"); lbl_alarm.setVisible(False)
            self.alarm_lbls.append(lbl_alarm)
            row1.addWidget(lbl_title, 1); row1.addWidget(lbl_alarm)
            c_lay.addLayout(row1)

            row2 = QHBoxLayout()
            val_lbl = QLabel("0.00", objectName="value_large")
            val_lbl.setStyleSheet(f"color: {color};")
            self.val_lbls.append(val_lbl)
            
            spin_lim = QDoubleSpinBox(); spin_lim.setRange(m_min, m_max); spin_lim.setSingleStep(0.1); spin_lim.setSuffix(f" {unit}")
            saved_lim = APP_CONFIG.get(f"{cfg_key}_limit", def_lim)
            spin_lim.setValue(float(saved_lim))
            spin_lim.valueChanged.connect(lambda v, k=f"{cfg_key}_limit": self._save_limit(k, v))
            self.limit_spins.append(spin_lim)

            row2.addWidget(val_lbl); row2.addWidget(QLabel(f" {unit}   | Límite: ", styleSheet=f"color:{C_MUTED}")); row2.addWidget(spin_lim)
            row2.addStretch()
            c_lay.addLayout(row2)

            bar = QProgressBar(); bar.setRange(0, 1023); bar.setStyleSheet(f"QProgressBar::chunk {{ background-color: {color}; }}")
            self.bars.append(bar); c_lay.addWidget(bar)

            chart = InteractiveChart(color=color, max_val=m_max)
            self.charts.append(chart); c_lay.addWidget(chart)

            card = make_card(c_lay); self.ai_cards.append(card)
            grid_in.addWidget(card, i // 2, i % 2)
        
        main.addWidget(gb_in, stretch=2)

        gb_out = QGroupBox("Salidas Analógicas %QW0 a %QW3 (Inyección PWM/DAC)")
        lay_out = QHBoxLayout(gb_out); lay_out.setSpacing(12)
        for cfg_key, def_name, pin, hr_addr, color in self.AO_CFG:
            c_lay = QVBoxLayout()
            c_lay.addWidget(EditableTitle(cfg_key, f"{def_name} ({pin})", font_size=13))
            cur_lbl = QLabel("Feedback: 0", objectName="subtitle_label")
            self.ao_cur_lbls.append(cur_lbl); c_lay.addWidget(cur_lbl)
            
            slider = QSlider(Qt.Orientation.Horizontal); slider.setRange(0, 1023)
            slider.setStyleSheet(f"QSlider::sub-page:horizontal {{ background: {color}; }}")
            row_ctrl = QHBoxLayout()
            spin = QSpinBox(); spin.setRange(0, 1023); spin.setFixedWidth(60)
            btn = QPushButton("SET"); btn.setFixedWidth(50)
            row_ctrl.addWidget(spin); row_ctrl.addWidget(btn)
            
            slider.valueChanged.connect(spin.setValue); spin.valueChanged.connect(slider.setValue)
            btn.clicked.connect(lambda c, a=hr_addr, s=spin: self.write_holding.emit(a, s.value()))
            self.ao_sliders.append(slider); self.ao_spins.append(spin)
            c_lay.addWidget(slider); c_lay.addLayout(row_ctrl)
            lay_out.addWidget(make_card(c_lay))
        main.addWidget(gb_out, stretch=0)

    def _save_limit(self, key, value):
        APP_CONFIG[key] = value; save_config(APP_CONFIG)

    def _blink_alarms(self):
        self.blink_state = not self.blink_state
        for i, in_alarm in enumerate(self.alarm_states):
            if in_alarm: self.alarm_lbls[i].setVisible(self.blink_state)

    def update_ai(self, regs):
        for i, (card, bar, val_lbl, chart, alarm_lbl, spin) in enumerate(zip(self.ai_cards, self.bars, self.val_lbls, self.charts, self.alarm_lbls, self.limit_spins)):
            raw = regs[i] if i < len(regs) else 0
            
            # Escalado puro matemático
            m_min, m_max = self.AI_CFG[i][5], self.AI_CFG[i][6]
            scaled = m_min + (raw / 1023.0) * (m_max - m_min)
            limit = spin.value()
            
            val_lbl.setText(f"{scaled:.2f}")
            bar.setValue(raw)
            chart.push(scaled)

            is_alarm = scaled > limit
            if is_alarm != self.alarm_states[i]:
                self.alarm_states[i] = is_alarm
                card.setProperty("alarm", is_alarm); card.style().unpolish(card); card.style().polish(card)
                curr_name = self.titles[i].text().replace("● ", "")
                if is_alarm: self.log_event.emit(f"ALARMA: {curr_name} superó límite ({scaled:.2f} > {limit})", "ERR")
                else: alarm_lbl.setVisible(False); self.log_event.emit(f"NORMALIZADO: {curr_name} en rango ({scaled:.2f})", "OK")

    def update_ao(self, regs):
        for i, lbl in enumerate(self.ao_cur_lbls): lbl.setText(f"Feedback: {regs[i] if i < len(regs) else 0}")

# ─── Pestaña 4: Eventos ────────────────────────────────────────────────────────
class ConsoleTab(QWidget):
    def __init__(self):
        super().__init__()
        main = QVBoxLayout(self); main.setContentsMargins(20, 20, 20, 20)
        row = QHBoxLayout(); row.addWidget(QLabel("Registro de Eventos y Alarmas SCADA", objectName="title_label")); row.addStretch()
        btn = QPushButton("Limpiar Historial"); btn.clicked.connect(lambda: self.text.clear()); row.addWidget(btn)
        main.addLayout(row)
        self.text = QTextEdit(); self.text.setReadOnly(True); main.addWidget(self.text)

    def log(self, msg, level="INFO"):
        c = {"INFO": C_MUTED, "OK": C_GREEN, "ERR": C_RED, "WARN": C_ORANGE}.get(level, C_MUTED)
        ts = QDateTime.currentDateTime().toString("hh:mm:ss")
        self.text.append(f'<span style="color:{C_MUTED}">[{ts}]</span> <span style="color:{c}"><b>[{level}]</b></span> <span style="color:{C_TEXT}">{msg}</span>')

# ─── Main Window ───────────────────────────────────────────────────────────────
class MainWindow(QMainWindow):
    def __init__(self):
        super().__init__()
        self.setWindowTitle("HMI SCADA — PAR PLC Monitor"); self.setMinimumSize(1150, 850)
        self.worker = ModbusWorker()
        self.worker.data_ready.connect(self._on_data)
        self.worker.error_signal.connect(self._on_error)
        self.worker.connected.connect(self._on_connected)
        self.worker.disconnected.connect(self._on_disconnected)
        self._build_ui(); self.setStyleSheet(STYLESHEET)
        
        self._scan_count = 0; self._timer_scan = QTimer(); self._timer_scan.timeout.connect(self._update_scan); self._timer_scan.start(1000)

    def _build_ui(self):
        central = QWidget(); self.setCentralWidget(central); root = QVBoxLayout(central); root.setContentsMargins(0,0,0,0); root.setSpacing(0)
        
        header = QFrame(); header.setFixedHeight(60); header.setStyleSheet(f"background-color: #0d1117; border-bottom: 2px solid {C_BORDER};")
        h_lay = QHBoxLayout(header); h_lay.setContentsMargins(24, 0, 24, 0)
        logo = QLabel("⚙ HMI SCADA V3.1 | Interfaces"); logo.setStyleSheet(f"color: {C_BLUE}; font-size: 18px; font-weight: 800; letter-spacing: 2px;")
        h_lay.addWidget(logo); h_lay.addStretch()
        self.lbl_conn = QLabel("● OFFLINE", objectName="status_err")
        self.lbl_scan = QLabel("0 hz", styleSheet=f"color: {C_MUTED}; margin-left: 20px;")
        h_lay.addWidget(self.lbl_conn); h_lay.addWidget(self.lbl_scan); root.addWidget(header)

        self.tabs = QTabWidget(); self.tabs.setDocumentMode(True)
        self.t_conn, self.t_digi, self.t_anal, self.t_cons = ConnectionTab(), DigitalPanelTab(), AnalogDashboardTab(), ConsoleTab()
        self.tabs.addTab(self.t_conn, "🔌 Configuración")
        self.tabs.addTab(self.t_digi, "⚡ Panel Digital")
        self.tabs.addTab(self.t_anal, "📈 Dash Analógico")
        self.tabs.addTab(self.t_cons, "📋 Eventos")
        root.addWidget(self.tabs)

        self.t_conn.connect_requested.connect(self.worker.connect)
        self.t_conn.disconnect_requested.connect(self.worker.disconnect)
        self.t_digi.write_coil.connect(self.worker.write_coil)
        self.t_anal.write_holding.connect(self.worker.write_holding)
        self.t_anal.log_event.connect(self.t_cons.log)

    def _on_connected(self):
        self.t_conn.set_connected(True)
        self.lbl_conn.setText("● ONLINE"); self.lbl_conn.setObjectName("status_ok"); self.lbl_conn.style().unpolish(self.lbl_conn); self.lbl_conn.style().polish(self.lbl_conn)
        self.t_cons.log("Enlace Modbus activo.", "OK")

    def _on_disconnected(self):
        self.t_conn.set_connected(False)
        self.lbl_conn.setText("● OFFLINE"); self.lbl_conn.setObjectName("status_err"); self.lbl_conn.style().unpolish(self.lbl_conn); self.lbl_conn.style().polish(self.lbl_conn)

    def _on_error(self, e): self.t_cons.log(e, "ERR")

    def _on_data(self, data):
        self._scan_count += 1
        if 'di' in data: self.t_digi.update_di(data['di'])
        if 'coils' in data: self.t_digi.update_do(data['coils'])
        if 'ir' in data:
            self.t_anal.update_ai(data['ir'][:4]) # Canales 0-3 para las gráficas
            if len(data['ir']) > 4: 
                self.t_digi.update_hsc(data['ir'][4]) # Canal 4 para el contador acumulado
        if 'hr' in data: self.t_anal.update_ao(data['hr'])

    def _update_scan(self):
        self.lbl_scan.setText(f"{self._scan_count} hz"); self._scan_count = 0

    def closeEvent(self, e):
        self.worker.disconnect(); self.worker.wait(1000); super().closeEvent(e)

if __name__ == "__main__":
    app = QApplication(sys.argv); app.setApplicationName("HMI SCADA")
    win = MainWindow(); win.show()
    sys.exit(app.exec())
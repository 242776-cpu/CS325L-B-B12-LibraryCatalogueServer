"""Glass + neumorphic theme for the B12 desktop (PyQt5 only, no extra deps)."""
from PyQt5.QtCore import Qt, QPointF, QRectF
from PyQt5.QtGui import QColor, QPainter, QPen, QLinearGradient, QRadialGradient, QPainterPath, QBrush
from PyQt5.QtWidgets import (QGraphicsDropShadowEffect, QPushButton, QLineEdit, QComboBox,
                             QSpinBox, QTableWidget, QPlainTextEdit, QTabWidget)

INK, MUTED, ACCENT, ACCENT2, BASE = '#2b3550', '#6d7a96', '#5b6cff', '#8a5bff', '#e8edf7'

STYLE = """
* {font: 13px "Segoe UI","Inter","Ubuntu","DejaVu Sans"; color:#2b3550; background:transparent; outline:0}
QLabel {background:transparent}
QLabel#title {font-size:25px;font-weight:700;color:#232c4a;letter-spacing:.3px}
QLabel#eyebrow {font-size:11px;font-weight:700;color:#5b6cff;letter-spacing:1.6px}
QLabel#hint {color:#6d7a96}

QPushButton {background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 #f6f8fd,stop:1 #e3e9f4);
  border:1px solid rgba(255,255,255,.9); border-radius:12px; padding:9px 16px; font-weight:600; color:#3a4666}
QPushButton:hover {background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 #ffffff,stop:1 #e9eef8); color:#5b6cff}
QPushButton:pressed {background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 #dfe5f1,stop:1 #eef2fa); padding-top:10px; padding-bottom:8px}
QPushButton#primary {background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 #6f7dff,stop:1 #8a5bff); color:white; border:1px solid rgba(255,255,255,.55)}
QPushButton#primary:hover {background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 #8290ff,stop:1 #9a70ff); color:white}
QPushButton#primary:pressed {background:#5b4fe0}
QPushButton#danger {color:#d2475c}
QPushButton#danger:hover {color:#e5384f;background:#fff1f3}
QPushButton:disabled {color:#a6b0c6; background:rgba(235,239,247,.7); border:1px solid rgba(255,255,255,.6)}

QLineEdit, QComboBox, QSpinBox {background:rgba(255,255,255,.55); border:1px solid rgba(150,165,200,.35);
  border-top:1px solid rgba(120,135,175,.45); border-radius:12px; padding:8px 12px; selection-background-color:#c9d0ff; selection-color:#232c4a}
QLineEdit:focus, QComboBox:focus, QSpinBox:focus {background:rgba(255,255,255,.85); border:1px solid #7b88ff}
QLineEdit:disabled, QSpinBox:disabled, QComboBox:disabled {color:#a6b0c6; background:rgba(235,239,247,.5)}
QComboBox::drop-down {border:none; width:26px}
QComboBox::down-arrow {image:url(@DOWN@); width:12px; height:10px; margin-right:8px}
QComboBox QAbstractItemView {background:#f4f6fc; border:1px solid rgba(150,165,200,.5); border-radius:10px; padding:4px;
  selection-background-color:#dfe3ff; selection-color:#3b3fb0; outline:0}
QSpinBox::up-button, QSpinBox::down-button {width:18px; border:none; background:transparent}
QSpinBox::up-arrow {image:url(@UP@); width:10px; height:8px}
QSpinBox::down-arrow {image:url(@DOWN@); width:10px; height:8px}

QTabWidget::pane {border:1px solid rgba(255,255,255,.85); border-radius:20px; background:rgba(255,255,255,.42); top:-1px}
QTabBar {background:transparent}
QTabBar::tab {padding:10px 28px; min-width:40px; margin:0 4px 10px 0; background:rgba(255,255,255,.35); color:#4f5c7c; font-weight:400;
  border:1px solid rgba(255,255,255,.7); border-radius:14px}
QTabBar::tab:hover {background:rgba(255,255,255,.7); color:#5b6cff}
QTabBar::tab:selected {color:white; border:1px solid rgba(255,255,255,.6);
  background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 #6f7dff,stop:1 #8a5bff)}

QTableWidget {background:rgba(255,255,255,.5); alternate-background-color:rgba(238,242,252,.75);
  border:1px solid rgba(255,255,255,.9); border-radius:16px; gridline-color:transparent;
  selection-background-color:rgba(111,125,255,.22); selection-color:#2b3550}
QTableWidget::item {padding:4px 10px; border:none}
QTableWidget::item:selected {background:rgba(111,125,255,.22); color:#2b3550}
QHeaderView {background:transparent}
QHeaderView::section {background:rgba(225,231,245,.85); border:none; color:#5a6788; font-weight:700; font-size:12px; padding:9px 10px}
QTableCornerButton::section {background:transparent; border:none}

QPlainTextEdit {background:qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 rgba(38,46,84,.93),stop:1 rgba(28,34,64,.95));
  color:#d6dcff; font:12px "JetBrains Mono","DejaVu Sans Mono",monospace; border:1px solid rgba(255,255,255,.25); border-radius:16px; padding:10px}

QScrollArea {border:none; background:transparent}
QScrollBar:vertical {background:transparent; width:12px; margin:4px 2px}
QScrollBar::handle:vertical {background:rgba(120,135,190,.4); border-radius:4px; min-height:30px}
QScrollBar::handle:vertical:hover {background:rgba(91,108,255,.6)}
QScrollBar:horizontal {background:transparent; height:12px; margin:2px 4px}
QScrollBar::handle:horizontal {background:rgba(120,135,190,.4); border-radius:4px; min-width:30px}
QScrollBar::add-line, QScrollBar::sub-line {width:0;height:0}
QScrollBar::add-page, QScrollBar::sub-page {background:transparent}
QSplitter::handle {background:transparent}
QToolTip {background:#2b3550; color:white; border:none; padding:6px 8px; border-radius:6px}
"""

import os as _os
_A = _os.path.join(_os.path.dirname(_os.path.abspath(__file__)), 'assets').replace('\\', '/')
STYLE = STYLE.replace('@DOWN@', _A + '/arrow_down.svg').replace('@UP@', _A + '/arrow_up.svg')

def soft_shadow(widget, blur=22, dy=6, alpha=60, color=(90, 105, 160)):
    """Neumorphic lift: soft, wide, low-contrast shadow."""
    fx = QGraphicsDropShadowEffect(widget)
    fx.setBlurRadius(blur); fx.setOffset(0, dy)
    fx.setColor(QColor(color[0], color[1], color[2], alpha))
    widget.setGraphicsEffect(fx)

def decorate(root):
    """Add lift to every button, input and table under root."""
    for b in root.findChildren(QPushButton):
        if b.graphicsEffect() is None:
            soft_shadow(b, 16, 4, 70 if b.objectName() != 'primary' else 110,
                        (90, 105, 160) if b.objectName() != 'primary' else (91, 108, 255))
    for cls in (QLineEdit, QComboBox, QSpinBox):
        for w in root.findChildren(cls):
            if w.graphicsEffect() is None and w.parent() is not None and w.parent().metaObject().className() != 'QAbstractSpinBox':
                if cls is QLineEdit and w.parent().metaObject().className() in ('QSpinBox', 'QComboBox'):
                    continue
                soft_shadow(w, 14, 3, 35)

def paint_backdrop(widget, painter):
    """Aurora-style pastel gradient behind the glass panels."""
    r = widget.rect()
    g = QLinearGradient(0, 0, r.width(), r.height())
    g.setColorAt(0, QColor('#e6ecfa')); g.setColorAt(.55, QColor('#eee9fa')); g.setColorAt(1, QColor('#e3f1f6'))
    painter.fillRect(r, g)
    painter.setRenderHint(QPainter.Antialiasing)
    for cx, cy, rad, col in ((.12, .08, .42, (122, 140, 255, 95)), (.92, .18, .38, (190, 130, 255, 80)),
                             (.78, .95, .45, (110, 205, 230, 85)), (.05, .85, .30, (255, 170, 210, 60))):
        rg = QRadialGradient(QPointF(cx * r.width(), cy * r.height()), rad * max(r.width(), r.height()))
        rg.setColorAt(0, QColor(*col)); rg.setColorAt(1, QColor(col[0], col[1], col[2], 0))
        painter.fillRect(r, rg)

def paint_glass_card(painter, rect, radius=18):
    path = QPainterPath(); path.addRoundedRect(QRectF(rect), radius, radius)
    g = QLinearGradient(rect.topLeft(), rect.bottomRight())
    g.setColorAt(0, QColor(255, 255, 255, 190)); g.setColorAt(1, QColor(255, 255, 255, 105))
    painter.fillPath(path, g)
    painter.setPen(QPen(QColor(255, 255, 255, 230), 1.2)); painter.drawPath(path)

def fix_tabs(tabs):
    """Measure tabs with the same bold font they are painted with, and never elide/clip."""
    from PyQt5.QtGui import QFont
    bar = tabs.tabBar()
    f = QFont(bar.font()); f.setBold(False); f.setPixelSize(13)
    bar.setFont(f)
    bar.setElideMode(Qt.ElideNone)
    bar.setUsesScrollButtons(True)
    bar.setExpanding(False)

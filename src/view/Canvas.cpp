#include "Canvas.h"
#include <QMouseEvent>
#include <QPainter>
#include <qlocale.h>
#include <qnamespace.h>
#include <qpainter.h>
#include <qpen.h>

Canvas::Canvas(Document *doc, QWidget *parent)
    : QWidget(parent), m_document(doc) {
  setMinimumSize(800, 600);
  setStyleSheet("background-color: #ffffff;"
                "border: 1px solid #F5AED6");
  setCursor(Qt::CrossCursor);
}

void Canvas::setColor(const QColor &color) { m_currentColor = color; }

void Canvas::setBrushSize(int size) { m_brushSize = size; }

void Canvas::paintEvent(QPaintEvent *event) {
  QPainter painter(this);
  painter.drawImage(0, 0, m_document->image());
}

void Canvas::mousePressEvent(QMouseEvent *event) {
  if (event->button() == Qt::LeftButton) {
    m_drawing = true;
    m_lastPos = event->position().toPoint();
  }
}

void Canvas::mouseMoveEvent(QMouseEvent *event) {
  if (!m_drawing) {
    return;
  }
  QPainter painter(&m_document->image());
  painter.setPen(QPen(m_currentColor, m_brushSize));
  painter.drawLine(m_lastPos, event->position().toPoint());

  m_lastPos = event->position().toPoint();

  update();
}

void Canvas::mouseReleaseEvent(QMouseEvent *event) {
  if (event->button() == Qt::LeftButton) {
    m_drawing = false;
  }
}

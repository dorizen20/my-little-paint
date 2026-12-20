#include "Canvas.h"
#include "../commands/DrawCommand.h"
#include "../tools/BrushTool.h"
#include "../tools/EraserTool.h"
#include <QMouseEvent>
#include <QPainter>

Canvas::Canvas(Document *doc, CommandHistory *history, QWidget *parent)
    : QWidget(parent), m_document(doc), m_history(history) {
  setMinimumSize(800, 600);
  setStyleSheet("background-color: #ffffff; border: 1px solid #F5AED6;");
  setCursor(Qt::CrossCursor);
}

void Canvas::setTool(Tool *tool) { m_currentTool = tool; }

void Canvas::setColor(const QColor &color) {
  if (auto brush = dynamic_cast<BrushTool *>(m_currentTool))
    brush->setColor(color);
}

void Canvas::setBrushSize(int size) {
  if (auto brush = dynamic_cast<BrushTool *>(m_currentTool))
    brush->setSize(size);
  else if (auto eraser = dynamic_cast<EraserTool *>(m_currentTool))
    eraser->setSize(size);
}

int Canvas::getBrushSize() const {
  if (auto brush = dynamic_cast<const BrushTool *>(m_currentTool))
    return brush->getSize();
  if (auto eraser = dynamic_cast<const EraserTool *>(m_currentTool))
    return eraser->getSize();
  return 3;
}

QColor Canvas::getColor() const {
  if (auto brush = dynamic_cast<const BrushTool *>(m_currentTool))
    return brush->getColor();
  return Qt::black;
}

void Canvas::paintEvent(QPaintEvent *event) {
  Q_UNUSED(event);
  QPainter painter(this);
  painter.drawImage(0, 0, m_document->image());
}

void Canvas::mousePressEvent(QMouseEvent *event) {
  if (event->button() == Qt::LeftButton) {
    m_drawing = true;
    m_lastPos = event->position().toPoint();
    m_strokeStartImage = m_document->image().copy();
  }
}

void Canvas::mouseMoveEvent(QMouseEvent *event) {
  if (!m_drawing || !m_currentTool)
    return;

  m_currentTool->drawLine(&m_document->image(), m_lastPos,
                          event->position().toPoint());
  m_lastPos = event->position().toPoint();
  update();
}

void Canvas::mouseReleaseEvent(QMouseEvent *event) {
  if (event->button() == Qt::LeftButton && m_drawing) {
    m_drawing = false;

    QImage afterState = m_document->image().copy();

    DrawCommand *cmd =
        new DrawCommand(&m_document->image(), m_strokeStartImage, afterState);
    m_history->execute(cmd);
    update();
  }
}

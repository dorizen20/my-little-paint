#include "BrushTool.h"
#include <QPainter>
#include <QPen>
#include <qpainter.h>

BrushTool::BrushTool(const QColor &color, int size)
    : m_color(color), m_size(size) {}
void BrushTool::drawLine(QImage *image, const QPoint &from, const QPoint &to) {
  QPainter painter(image);
  painter.setPen(QPen(m_color, m_size));
  painter.drawLine(from, to);
}
void BrushTool::setColor(const QColor &color) { m_color = color; }
void BrushTool::setSize(int size) { m_size = size; }

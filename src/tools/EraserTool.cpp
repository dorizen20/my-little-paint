#include "EraserTool.h"
#include <QPainter>
#include <QPen>
#include <qnamespace.h>
#include <qpainter.h>

EraserTool::EraserTool(int size) : m_size(size) {}
void EraserTool::drawLine(QImage *image, const QPoint &from, const QPoint &to) {
  QPainter painter(image);
  painter.setPen(QPen(Qt::white, m_size));
  painter.drawLine(from, to);
}

void EraserTool::setSize(int size) { m_size = size; }

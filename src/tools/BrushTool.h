#ifndef BRUSHTOOL_H
#define BRUSHTOOL_H

#include "Tool.h"
#include <QColor>
#include <qcolor.h>

class BrushTool : public Tool {
public:
  BrushTool(const QColor &color, int size);

  void drawLine(QImage *image, const QPoint &from, const QPoint &to) override;

  void setColor(const QColor &color);
  void setSize(int size);

  QColor getColor() const { return m_color; }
  int getSize() const { return m_size; }

private:
  QColor m_color;
  int m_size;
};

#endif // !BRUSHTOOL_H

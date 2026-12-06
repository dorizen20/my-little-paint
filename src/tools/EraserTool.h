#ifndef ERASERTOOL_H
#define ERASERTOOL_H

#include "Tool.h"
#include <qimage.h>
#include <qpoint.h>

class EraserTool : public Tool {
public:
  EraserTool(int size);
  void drawLine(QImage *image, const QPoint &from, const QPoint &to) override;
  void setSize(int size);
  int getSize() const { return m_size; }

private:
  int m_size;
};

#endif // !ERASERTOOL_H

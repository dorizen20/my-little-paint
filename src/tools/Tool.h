#ifndef TOOL_H
#define TOOL_H

#include <QColor>
#include <QImage>
#include <QPoint>

class Tool {
public:
  virtual ~Tool() = default;

  virtual void drawLine(QImage *image, const QPoint &from,
                        const QPoint &to) = 0;
};

#endif // !TOOL_H

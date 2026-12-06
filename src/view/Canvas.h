#ifndef CANVAS_H
#define CANVAS_H

#include "../model/Document.h"
#include "../tools/Tool.h"
#include <QColor>
#include <QWidget>
#include <qcolor.h>
#include <qnamespace.h>
#include <qpoint.h>
#include <qtmetamacros.h>
#include <qwidget.h>

class Canvas : public QWidget {
  Q_OBJECT

public:
  explicit Canvas(Document *doc, QWidget *parent = nullptr);
  void setTool(Tool *tool);
  int getBrushSize() const;
  QColor getColor() const;

public slots:
  void setColor(const QColor &color);
  void setBrushSize(int size);

protected:
  void paintEvent(QPaintEvent *event) override;
  void mousePressEvent(QMouseEvent *event) override;
  void mouseMoveEvent(QMouseEvent *event) override;
  void mouseReleaseEvent(QMouseEvent *event) override;

private:
  Document *m_document;
  Tool *m_currentTool = nullptr;
  bool m_drawing = false;
  QPoint m_lastPos;
};

#endif // CANVAS_H

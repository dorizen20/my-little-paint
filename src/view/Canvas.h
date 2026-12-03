#ifndef CANVAS_H
#define CANVAS_H

#include "../model/Document.h"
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

public slots:
  void setColor(const QColor &color);
  void setBrushSize(int size);
  int getBrushSize() const { return m_brushSize; }
  QColor setColor() const { return m_currentColor; }

protected:
  void paintEvent(QPaintEvent *event) override;
  void mousePressEvent(QMouseEvent *event) override;
  void mouseMoveEvent(QMouseEvent *event) override;
  void mouseReleaseEvent(QMouseEvent *event) override;

private:
  Document *m_document;
  bool m_drawing = false;
  QPoint m_lastPos;
  QColor m_currentColor = Qt::black;
  int m_brushSize = 3;
};

#endif // CANVAS_H

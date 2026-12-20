#ifndef CANVAS_H
#define CANVAS_H

#include "../commands/CommandHistory.h"
#include "../model/Document.h"
#include "../tools/Tool.h"
#include <QColor>
#include <QImage>
#include <QWidget>

class Canvas : public QWidget {
  Q_OBJECT

public:
  Canvas(Document *doc, CommandHistory *history, QWidget *parent = nullptr);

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
  CommandHistory *m_history;
  Tool *m_currentTool = nullptr;
  bool m_drawing = false;
  QPoint m_lastPos;
  QImage m_strokeStartImage;
};

#endif // CANVAS_H

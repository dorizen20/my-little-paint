#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class Document;
class CommandHistory;
class Canvas;
class BrushTool;
class EraserTool;

class MainWindow : public QMainWindow {
  Q_OBJECT
public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

private:
  Document *m_doc;
  CommandHistory *m_history;
  Canvas *m_canvas;
  BrushTool *m_brush;
  EraserTool *m_eraser;
};

#endif // MAINWINDOW_H

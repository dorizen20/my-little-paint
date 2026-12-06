#include <QAction>
#include <QColorDialog>
#include <QInputDialog>
#include <QStatusBar>
#include <QToolBar>
#include <qaction.h>
#include <qcolor.h>
#include <qcolordialog.h>
#include <qnamespace.h>
#include <qobject.h>

#include "../model/Document.h"
#include "../tools/BrushTool.h"
#include "../tools/EraserTool.h"
#include "Canvas.h"
#include "MainWindow.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  setWindowTitle("Paint");
  resize(1000, 700);

  Document *document = new Document(800, 600);

  Canvas *canvas = new Canvas(document, this);
  setCentralWidget(canvas);

  BrushTool *brush = new BrushTool(Qt::black, 3);
  EraserTool *eraser = new EraserTool(10);
  canvas->setTool(brush);

  QToolBar *toolBar = addToolBar("Main");
  toolBar->setMovable(false);
  toolBar->setIconSize(QSize(24, 24));

  // make action/button
  QAction *brushAction = toolBar->addAction("brush");
  QAction *eraserAction = toolBar->addAction("eraser");
  QAction *lineAction = toolBar->addAction("line");
  QAction *rectAction = toolBar->addAction("rectangle");

  toolBar->addSeparator(); // separator-line

  QAction *colorAction = toolBar->addAction("Color");
  QAction *sizeAction = toolBar->addAction("Size");

  QObject::connect(brushAction, &QAction::triggered,
                   [canvas, brush]() { canvas->setTool(brush); });
  QObject::connect(eraserAction, &QAction::triggered,
                   [canvas, eraser]() { canvas->setTool(eraser); });

  QObject::connect(colorAction, &QAction::triggered, [this, canvas]() {
    QColor selectedColor =
        QColorDialog::getColor(Qt::black, this, "choose color");
    if (selectedColor.isValid()) {
      canvas->setColor(selectedColor);
    }
  });

  QObject::connect(sizeAction, &QAction::triggered, [this, canvas]() {
    bool ok;
    int size = QInputDialog::getInt(this, "Brush size",
                                    "Size(1-50): ", canvas->getBrushSize(), 1,
                                    50, 1, &ok);
    if (ok) {
      canvas->setBrushSize(size);
    }
  });

  QStatusBar *status = statusBar();
  status->showMessage("Allright");
}

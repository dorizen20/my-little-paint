#include "MainWindow.h"
#include "../commands/CommandHistory.h"
#include "../model/Document.h"
#include "../tools/BrushTool.h"
#include "../tools/EraserTool.h"
#include "Canvas.h"

#include <QAction>
#include <QColorDialog>
#include <QInputDialog>
#include <QKeySequence>
#include <QShortcut>
#include <QStatusBar>
#include <QToolBar>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  setWindowTitle("Paint");
  resize(1000, 700);

  Document *document = new Document(800, 600);
  CommandHistory *history = new CommandHistory();

  Canvas *canvas = new Canvas(document, history, this);
  setCentralWidget(canvas);

  BrushTool *brush = new BrushTool(Qt::black, 3);
  EraserTool *eraser = new EraserTool(10);
  canvas->setTool(brush);

  QToolBar *toolBar = addToolBar("Main");
  toolBar->setMovable(false);
  toolBar->setIconSize(QSize(24, 24));

  QAction *brushAction = toolBar->addAction("Brush");
  QAction *eraserAction = toolBar->addAction("Eraser");
  QAction *lineAction = toolBar->addAction("Line");
  QAction *rectAction = toolBar->addAction("Rectangle");

  toolBar->addSeparator();

  QAction *colorAction = toolBar->addAction("Color");
  QAction *sizeAction = toolBar->addAction("Size");

  QObject::connect(brushAction, &QAction::triggered,
                   [canvas, brush]() { canvas->setTool(brush); });
  QObject::connect(eraserAction, &QAction::triggered,
                   [canvas, eraser]() { canvas->setTool(eraser); });

  QObject::connect(colorAction, &QAction::triggered, [this, canvas]() {
    QColor color = QColorDialog::getColor(Qt::black, this, "Choose color");
    if (color.isValid()) {
      canvas->setColor(color);
    }
  });

  QObject::connect(sizeAction, &QAction::triggered, [this, canvas]() {
    bool ok;
    int size =
        QInputDialog::getInt(this, "Brush size", "Size:", 3, 1, 50, 1, &ok);
    if (ok) {
      canvas->setBrushSize(size);
    }
  });

  QShortcut *undoShortcut = new QShortcut(QKeySequence("Ctrl+Z"), this);
  QObject::connect(undoShortcut, &QShortcut::activated, this,
                   [history, canvas]() {
                     history->undo();
                     canvas->update();
                   });

  QShortcut *redoShortcut = new QShortcut(QKeySequence("Ctrl+Y"), this);
  QObject::connect(redoShortcut, &QShortcut::activated, this,
                   [history, canvas]() {
                     history->redo();
                     canvas->update();
                   });

  statusBar()->showMessage("Ready");
}

MainWindow::~MainWindow() {}

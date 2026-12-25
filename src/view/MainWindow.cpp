#include "MainWindow.h"
#include "../commands/CommandHistory.h"
#include "../model/Document.h"
#include "../tools/BrushTool.h"
#include "../tools/EraserTool.h"
#include "Canvas.h"

#include <QAction>
#include <QColorDialog>
#include <QFileDialog>
#include <QFileInfo>
#include <QInputDialog>
#include <QKeySequence>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QScrollArea>
#include <QShortcut>
#include <QStatusBar>
#include <QToolBar>
#include <qaction.h>
#include <qfiledialog.h>
#include <qfileinfo.h>
#include <qkeysequence.h>
#include <qmenu.h>
#include <qmessagebox.h>
#include <qobject.h>
#include <qscrollarea.h>
#include <qshortcut.h>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
  setWindowTitle("Paint");
  resize(1000, 700);

  Document *document = new Document(800, 600);
  CommandHistory *history = new CommandHistory();

  Canvas *canvas = new Canvas(document, history, this);

  QScrollArea *scrollArea = new QScrollArea(this);
  scrollArea->setWidget(canvas);
  scrollArea->setWidgetResizable(true);

  setCentralWidget(scrollArea);

  QMenu *fileMenu = menuBar()->addMenu("File");

  QAction *openAction = fileMenu->addAction("Open");
  openAction->setShortcut(QKeySequence("Ctrl+O"));

  QAction *saveAction = fileMenu->addAction("Save As");
  saveAction->setShortcut(QKeySequence("Ctrl+Shift+S"));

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

  QObject::connect(
      openAction, &QAction::triggered, this,
      [this, document, history, canvas]() {
        QString filePath = QFileDialog::getOpenFileName(
            this, "Open image", "", "Images (*.png *.jpg *.jpeg *.bmp)");

        if (filePath.isEmpty()) {
          return;
        }
        if (!document->load(filePath)) {
          QMessageBox::warning(this, "Error", "Failed to open image");
          return;
        }
        history->clear();
        canvas->setMinimumSize(
            document->image().size().expandedTo(QSize(800, 600)));
        canvas->update();
        statusBar()->showMessage("Image opened", 3000);
      });

  QObject::connect(saveAction, &QAction::triggered, this, [this, document]() {
    QString selectedFilter;

    QString filePath = QFileDialog::getSaveFileName(
        this, "Save Image", "drawing.png", "PNG (*.png); JPEG (*.jpg *.jpeg)",
        &selectedFilter);

    if (filePath.isEmpty()) {
      return;
    }

    if (QFileInfo(filePath).suffix().isEmpty()) {
      if (selectedFilter == "JPEG( *.jpg *.jpeg)") {
        filePath += ".jpg";
      } else {
        filePath += ".png";
      }
    }

    if (document->save(filePath)) {
      statusBar()->showMessage("Image saved", 3000);
    } else {
      QMessageBox::warning(this, "Error", "Failed to save image");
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

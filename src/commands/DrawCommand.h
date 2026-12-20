#ifndef DRAWCOMMAND_H
#define DRAWCOMMAND_H

#include "Command.h"
#include <QImage>

class DrawCommand : public Command {
public:
  DrawCommand(QImage *image, const QImage &before, const QImage &after);

  void execute() override;
  void undo() override;

private:
  QImage *m_image; // холст
  QImage m_before; // холтс до
  QImage m_after;  // холст после
};

#endif // DRAWCOMMAND_H

#include "DrawCommand.h"
#include "Command.h"
#include "CommandHistory.h"

DrawCommand::DrawCommand(QImage *image, const QImage &before,
                         const QImage &after)
    : m_image(image), m_before(before), m_after(after) {}

void DrawCommand::execute() { *m_image = m_after; }

void DrawCommand::undo() { *m_image = m_before; }

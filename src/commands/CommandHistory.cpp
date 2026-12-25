#include "CommandHistory.h"

CommandHistory::CommandHistory() = default;

CommandHistory::~CommandHistory() { clear(); }

void CommandHistory::execute(Command *cmd) {
  cmd->execute();
  m_undoStack.push_back(cmd);
  m_redoStack.clear();
}

void CommandHistory::undo() {
  if (m_undoStack.empty()) {
    return;
  }

  Command *cmd = m_undoStack.back();
  m_undoStack.pop_back();

  cmd->undo();
  m_redoStack.push_back(cmd);
}

void CommandHistory::redo() {
  if (m_redoStack.empty()) {
    return;
  }

  Command *cmd = m_redoStack.back();
  m_redoStack.pop_back();

  cmd->execute();
  m_undoStack.push_back(cmd);
}

void CommandHistory::clear() {
  for (Command *cmd : m_undoStack) {
    delete cmd;
  }

  for (Command *cmd : m_redoStack) {
    delete cmd;
  }

  m_undoStack.clear();
  m_redoStack.clear();
}

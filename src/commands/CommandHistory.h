#ifndef COMMANDHISTORY_H
#define COMMANDHISTORY_H

#include "Command.h"
#include <vector>

class CommandHistory {
public:
  CommandHistory();
  ~CommandHistory();

  void execute(Command *cmd);
  void undo();
  void redo();
  void clear();

  bool canUndo() const { return !m_undoStack.empty(); }
  bool canRedo() const { return !m_redoStack.empty(); }

private:
  std::vector<Command *> m_undoStack;
  std::vector<Command *> m_redoStack;
};

#endif // COMMANDHISTORY_H

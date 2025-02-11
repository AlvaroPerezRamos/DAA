// Debugger.cpp
#include "debugger.h"

void Debugger::logProgramState(
    const std::string& file_name, const std::vector<std::string>& program,
    const std::vector<std::pair<std::string, int>>& labels) {
  std::ofstream file(file_name);
  for (const auto& label : labels) {
    file << "Label: " << label.first << " PC: " << label.second << std::endl;
  }
  for (const auto& instruction : program) {
    file << "Instruction: " << instruction << std::endl;
  }
}
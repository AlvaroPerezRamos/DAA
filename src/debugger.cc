// Debugger.cpp
#include "debugger.h"

/**
 * @brief Show a debug message of the current state of the program
 * @param file_name line program to be debugged
 * @param program full instruction program
 * @param labels labels of the program, if exist
 * @note This function will write the current state of the program to a file
 */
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
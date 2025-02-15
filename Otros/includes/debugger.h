#ifndef DEBUGGER_H
#define DEBUGGER_H

#include <fstream>
#include <iostream>
#include <vector>

class Debugger {
 public:
  static void logProgramState(
      const std::string& file_name, const std::vector<std::string>& program,
      const std::vector<std::pair<std::string, int>>& labels);
};

#endif  // DEBUGGER_H
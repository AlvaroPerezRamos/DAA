// Debugger.hpp
#pragma once
#include <fstream>
#include <iostream>
#include <vector>

class Debugger {
 public:
  static void logProgramState(
      const std::string& file_name, const std::vector<std::string>& program,
      const std::vector<std::pair<std::string, int>>& labels);
};
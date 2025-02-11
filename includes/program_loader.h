#ifndef PROGRAM_LOADER_H
#define PROGRAM_LOADER_H

#include <fstream>
#include <iostream>
#include <regex>
#include <vector>

class ProgramLoader {
 public:
  static void loadProgram(const std::string& file_name,
                          std::vector<std::string>& program,
                          std::vector<std::pair<std::string, int>>& labels);
};

#endif  // PROGRAM_LOADER_H
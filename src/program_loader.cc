// ProgramLoader.cpp
#include "program_loader.h"

const std::regex kLabelRegex(R"(^\s*([A-Z_]\w*):)");

void ProgramLoader::loadProgram(
    const std::string& file_name, std::vector<std::string>& program,
    std::vector<std::pair<std::string, int>>& labels) {
  std::ifstream file(file_name);
  std::string line;

  while (std::getline(file, line)) {
    program.push_back(line);
    std::smatch match;
    if (std::regex_search(line, match, kLabelRegex)) {
      std::string label = match[1];
      labels.push_back({label, program.size() - 1});
    }
  }
  std::cout << "Program loaded successfully" << std::endl;
}
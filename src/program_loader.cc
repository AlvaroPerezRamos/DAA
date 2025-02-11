// ProgramLoader.cpp
#include "program_loader.h"

/**
 * @brief Regural expression to check if a line have a label
 */
const std::regex kLabelRegex(R"(^\s*([A-Z_]\w*):)");

/**
 * @brief Load a program from a file
 * @param file_name file to load the program
 * @param program vector to store the program
 * @param labels vector to store the labels of the program
 */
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
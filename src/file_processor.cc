
// FileProcessor.cpp
#include "file_processor.h"

void FileProcessor::processFile(const std::string& input_file,
                                const std::string& output_file) {
  std::ifstream file(input_file);
  std::ofstream output(output_file);
  std::string line;
  const std::regex kComments("^#.*");

  while (std::getline(file, line)) {
    std::transform(line.begin(), line.end(), line.begin(), ::toupper);
    if (std::regex_match(line, kComments) || line.empty()) {
      continue;
    }
    output << line << std::endl;
  }
  std::cout << "File processed successfully: Comments and empty lines removed"
            << std::endl;
}

#ifndef FILE_PROCESSOR_H
#define FILE_PROCESSOR_H

#include <fstream>
#include <iostream>
#include <regex>
#include <vector>

class FileProcessor {
 public:
  static void processFile(const std::string& input_file,
                          const std::string& output_file);
};

#endif  // FILE_PROCESSOR_H

// FileProcessor.hpp
#pragma once
#include <fstream>
#include <iostream>
#include <regex>
#include <vector>

class FileProcessor {
 public:
  static void processFile(const std::string& input_file,
                          const std::string& output_file);
};

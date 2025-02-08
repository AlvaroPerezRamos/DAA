/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Diseño y Analisis de Algoritmos (DAA)
 *
 * @authors Álvaro Pérez Ramos alu0101574042@ull.eud.es
 *          Gerard A.Caramazza Vila alu0101229775@ull.edu.es
 * @date 08 FEB 2025
 * @brief This file Tetsts codes after implement in source code
 */

#include "bits/stdc++.h"

// Regex si empieza por # es comentario inorar procesamiento
const std::regex kComments("^#.*");

void processFile(const std::string& file_name) {
  std::ifstream file(file_name);
  std::string line;
  std::ofstream output("output.txt");
  while (std::getline(file, line)) {
    if (std::regex_match(line, kComments) || line.empty()) {
      //std::cout << "Comment: " << line << std::endl;
      continue;
    }
    output << line << std::endl;
  }
}

int main(int argc, char* argv[]) {
  if (argc != 2) {
    std::cerr << "Error: Invalid number of arguments" << std::endl;
    return 1;
  }
  processFile(argv[1]);
  return 0;
}
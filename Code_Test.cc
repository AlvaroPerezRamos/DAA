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

// Regex para etiquetas que empiezan por una letra y terminan con : 
// Ejemplo: LABEL: intrcucción op
// Ejemplo: LABEL_1: 
// Ejemplo: LABEL_LABEL:
const std::regex kLabels("^.*:.*");

// Instrucciones que se pueden procesar
const std::vector<std::string> kInstructions = {
  "LOAD", "STORE", "ADD", "SUB", "MUL", "DIV", "READ", "WRITE", "JUMP", "JGTZ", "JZERO", "HALT"
};

void processFile(const std::string& file_name, std::ofstream& output) {
  std::ifstream file(file_name);
  std::string line;
  while (std::getline(file, line)) {
    std::transform(line.begin(), line.end(), line.begin(), ::toupper);
    if (std::regex_match(line, kComments) || line.empty()) {
      std::cout << "Comment: " << line << std::endl;
      continue;
    }
    if (std::regex_match(line, kLabels)) {
      std::cout << "Label: " << line << std::endl;
    }
    // escribir en el archivo de salida todo en mayusculas
    output << line << std::endl;
  }
}

int main(int argc, char* argv[]) {
  if (argc != 3) {
    std::cerr << "Error: Invalid number of arguments" << std::endl;
    std::cerr << "Usage: " << argv[0] << " <input_file> <output_file>" << std::endl;
    return 1;
  }
  std::ofstream output(argv[2]);
  processFile(argv[1], output);
  output.close();
  return 0;
}
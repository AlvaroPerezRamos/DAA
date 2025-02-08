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
    if (std::regex_match(line, kComments) || line.empty()) {
      //std::cout << "Comment: " << line << std::endl;
      continue;
    }
    // escribir en el archivo de salida todo en mayusculas
    std::transform(line.begin(), line.end(), line.begin(), ::toupper);
    output << line << std::endl;
  }
}

int main(int argc, char* argv[]) {
  if (argc != 2) {
    std::cerr << "Error: Invalid number of arguments" << std::endl;
    return 1;
  }
  std::ofstream output("output.txt");
  processFile(argv[1], output);
  output.close();
  // Buscar etiquetas
  std::ifstream file("output.txt");
  std::string line;
  while (std::getline(file, line)) {
    if (std::regex_match(line, kLabels)) {
      std::cout << "Label: " << line << std::endl;
    }
  }
  return 0;
}
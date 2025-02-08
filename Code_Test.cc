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

// Instrucciones que se pueden procesar
const std::regex kInstructionRegex(
    R"(^\s*(\w+:)?\s*(LOAD|STORE|ADD|SUB|MUL|DIV|READ|WRITE|JUMP|JGTZ|JZERO|HALT)(\s.*|$))");

void processFile(const std::string& file_name, std::ofstream& output) {
  const std::regex kComments("^#.*");
  const std::regex kLabels("^.*:.*");
  std::ifstream file(file_name);
  std::string line;
  int line_number = 1;
  while (std::getline(file, line)) {
    // escribir en el archivo de salida todo en mayusculas
    std::transform(line.begin(), line.end(), line.begin(), ::toupper);
    if (std::regex_match(line, kComments) || line.empty()) {
      continue;
    }
    output << line << std::endl;
  }
}

void chargeProgram(const std::string& file_name, std::vector<std::string>& program, std::vector<std::pair<std::string, int>>& labels, std::ofstream& debugerFile) {
  const std::regex kLabels("^.*:.*");
  std::ifstream file(file_name);
  std::string line;
  while (std::getline(file, line)) {
    program.push_back(line);
    if (std::regex_match(line, kLabels)) {
      std::string label = line.substr(0, line.find(':'));
      labels.push_back(std::make_pair(label, program.size() - 1));
      debugerFile << "Label: " << label << " PC: " << program.size() - 1 << std::endl;
    }
  }
}

std::pair<bool, int> checkJumpLabels(const std::vector<std::string>& program,
                     const std::vector<std::pair<std::string, int>>& labels) {
  std::regex jumpRegex(R"(^\s*(JUMP|JGTZ|JZERO)\s+(\w+)\s*$)");
  std::smatch match;

  for (const std::string& line : program) {
    if (std::regex_search(line, match, jumpRegex)) {
      std::string jumpLabel = match[2];  // Extrae la etiqueta destino
      bool labelExists = false;

      // Verificamos si la etiqueta existe en el vector `labels`
      for (const auto& label : labels) {
        if (label.first == jumpLabel) {
          labelExists = true;
          break;
        }
      }

      if (!labelExists) {
        int line_number = &line - &program[0]; 
        return {false, line_number};
      }
    }
  }
  return {true, -1};
}

bool chechInstructionName(const std::string& instruction) {
  if (std::regex_match(instruction, kInstructionRegex)) {
    return true;
  }
  return false;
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

  std::ofstream debugerFile("debuger.txt");
  unsigned int PC = 0;
  std::vector<std::string> program;
  std::vector<std::pair<std::string, int>> labels;
  chargeProgram(argv[2], program, labels, debugerFile);
  // Comprobar que las instrucciones son correctas ignorando la parte de las etiquetas, pero comprobando que las instrucciones son correctas
  for (const std::string& instruction : program) {
        debugerFile << (chechInstructionName(instruction) ? "Instruction: " : "Error: ") << instruction << std::endl;
  }
  // Comprobar que las etiquetas de salto existen
  auto [check, line_number] = checkJumpLabels(program, labels);
  if (!check) {
    std::cerr << "Compilation failed\n" 
              << "Error: Undefined label in jump instruction in line: " << line_number
              << "\nInstruction: " << program[line_number] << std::endl;
    return 1;
  }
  std::string instruction;
  std::ofstream output2("output2.txt");
  return 0;
}
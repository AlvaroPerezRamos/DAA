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

void chargeProgram(const std::string& file_name,
                   std::vector<std::string>& program,
                   std::vector<std::pair<std::string, int>>& labels,
                   std::ofstream& debugerFile) {
  const std::regex kLabels("^.*:.*");
  std::ifstream file(file_name);
  std::string line;
  while (std::getline(file, line)) {
    program.push_back(line);
    if (std::regex_match(line, kLabels)) {
      std::string label = line.substr(0, line.find(':'));
      labels.push_back(std::make_pair(label, program.size() - 1));
      debugerFile << "Label: " << label << " PC: " << program.size() - 1
                  << std::endl;
    }
  }
}

std::pair<bool, int> checkJumpLabels(
    const std::vector<std::string>& program,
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

bool validateNoTwoLabels(const std::string& line, int lineNumber) {
  std::regex labelRegex(R"(^\s*([A-Za-z_]\w*):\s*(.*)?)");
  std::smatch match;

  if (std::regex_match(line, match, labelRegex)) {
    std::string contentAfterLabel = match[2].str();
    if (contentAfterLabel.find(":") != std::string::npos) {
      std::cerr << "Error en línea " << lineNumber
                << ": Más de una etiqueta en la misma línea.\n";
      return false;
    }
  }
  return true;
}

bool validateNoTwoInstruccions(const std::string& line, int lineNumber) {
  std::regex instructionRegex(
      R"(^\s*(LOAD|STORE|ADD|SUB|MUL|DIV|READ|WRITE|JUMP|JGTZ|JZERO|HALT)\s*(.*)?)");
  std::smatch match;

  std::istringstream instructionStream(line);
  std::string word;
  int instructionCount = 0;

  while (instructionStream >> word) {
    if (std::regex_match(word, instructionRegex)) {
      ++instructionCount;
    }
  }

  if (instructionCount > 1) {
    std::cerr << "Error en línea " << lineNumber
              << ": Más de una instrucción en la misma línea.\n";
    return false;
  }
  return true;
}

//validar que no hay una instrucción seguida de una etiqueta
bool valiedateNoInstructionLabel(const std::string& line, int lineNumber) {
  std::regex instructionLabel(R"(^\s*(LOAD|STORE|ADD|SUB|MUL|DIV|READ|WRITE|JUMP|JGTZ|JZERO|HALT)\s+[A-Za-z_]\w*:.*$)");
  std::smatch match;

  if (std::regex_match(line, match, instructionLabel)) {
    std::cerr << "Error en línea " << lineNumber
              << ": Instrucción seguida de una etiqueta.\n";
    return false;
  }

  return true;
}

// Nombres de etiquetas NO pueden ser iguales a las instrucciones
bool validateLabelName(const std::string& line, int lineNumber) {
  std::vector<std::string> instructions = {
      "LOAD", "STORE", "ADD",  "SUB", "MUL",
      "DIV",  "READ",  "WRITE", "JUMP", "JGTZ",
      "JZERO", "HALT"};
  std::regex labelRegex(R"(^\s*([A-Za-z_]\w*):\s*(.*)?)");
  std::smatch match;

  if (std::regex_match(line, match, labelRegex)) {
    std::string label = match[1].str();
    for (const std::string& instruction : instructions) {
      if (label == instruction) {
        std::cerr << "Error en línea " << lineNumber
                  << ": Nombre de etiqueta igual a una instrucción.\n";
        return false;
      }
    }
  }
  return true;
}

// Comprobar que la asignacion de las instrucciónes es correcta
bool validateInstruction(const std::string& line, int lineNumber) {
  std::vector<std::string> instructions = {
      "LOAD", "STORE", "ADD",  "SUB", "MUL",
      "DIV",  "READ",  "WRITE", "JUMP", "JGTZ",
      "JZERO", "HALT"};

  /**
   * NO se puede asignar una instrucción de igualacion si la instrucción es de tipo STORE =
   * NO se mude hecer un READ/WRITE = => R/W =R0
   * NO usar R0 en R/W, ni *op si este apunta a R0
   * NO se puede hacer un JUMP a una etiqueta que no existe
   */
  std::regex instructionRegex(
      R"(^\s*(LOAD|STORE|ADD|SUB|MUL|DIV|READ|WRITE|JUMP|JGTZ|JZERO|HALT)\s*(.*)?)");
  std::smatch match;

  if (std::regex_match(line, match, instructionRegex)) {
    std::string instruction = match[1].str();
    std::string content = match[2].str();

    if (instruction == "STORE" && content.find("=") != std::string::npos && content.find("*") != std::string::npos) {
      std::cerr << "Error en línea " << lineNumber
                << ": STORE no puede ser asignado con" << (content.find("=") != std::string::npos ? " '='." : " '*'.") << line << "\n";
      return false;
    }

    if ((instruction == "READ" || instruction == "WRITE") &&
        content.find("=") != std::string::npos && content.find("*") != std::string::npos) {
      std::cerr << "Error en línea " << lineNumber
                << ": READ/WRITE no puede ser asignado con '='.\n";
      return false;
    }

    if (content.find("0") != std::string::npos) {
      std::cerr << "Error en línea " << lineNumber
                << ": No se puede usar R0 en R/W.\n";
      return false;
    }

    if (content.find("*0") != std::string::npos) {
      std::cerr << "Error en línea " << lineNumber
                << ": No se puede usar *R0 en R/W.\n";
      return false;
    }

    if (instruction == "JUMP" || instruction == "JGTZ" ||
        instruction == "JZERO") {
      std::string label = content;
      bool labelExists = false;

      for (const std::string& instruction : instructions) {
        if (label == instruction) {
          labelExists = true;
          break;
        }
      }

      if (!labelExists) {
        std::cerr << "Error en línea " << lineNumber
                  << ": JUMP a una etiqueta que no existe.\n";
        return false;
      }
    }
  }

  return true;
}

int main(int argc, char* argv[]) {
  if (argc != 3) {
    std::cerr << "Error: Invalid number of arguments" << std::endl;
    std::cerr << "Usage: " << argv[0] << " <input_file> <output_file>"
              << std::endl;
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
  // Comprobar que las instrucciones son correctas ignorando la parte de las
  // etiquetas, pero comprobando que las instrucciones son correctas
  for (const std::string& instruction : program) {
    debugerFile << (chechInstructionName(instruction) ? "Instruction: "
                                                      : "Error: ")
                << instruction << std::endl;
  }
  // Comprobar que las etiquetas de salto existen
  auto [check, line_number] = checkJumpLabels(program, labels);
  if (!check) {
    std::cerr << "Compilation failed\n"
              << "Error: Undefined label in jump instruction in line: "
              << line_number << "\nInstruction: " << program[line_number]
              << std::endl;
    return 1;
  }
  // Comprobar que no hay dos etiquetas en la misma línea
  for (int i = 0; i < program.size(); ++i) {
    if (!validateNoTwoLabels(program[i], i)) {
      return 1;
    }
  }
  // Comprobar que no hay dos instrucciones en la misma línea
  for (int i = 0; i < program.size(); ++i) {
    if (!validateNoTwoInstruccions(program[i], i)) {
      return 1;
    }
  }
  // Comprobar que no hay una instrucción seguida de una etiqueta
  for (int i = 0; i < program.size(); ++i) {
    if (!valiedateNoInstructionLabel(program[i], i)) {
      return 1;
    }
  }

  // Comprobar que los nombres de las etiquetas no son iguales a las
  // instrucciones
  for (int i = 0; i < program.size(); ++i) {
    if (!validateLabelName(program[i], i)) {
      return 1;
    }
  }

  // Comprobar que las instrucciones son correctas
  for (int i = 0; i < program.size(); ++i) {
    if (!validateInstruction(program[i], i)) {
      return 1;
    }
  }
  std::cout << "Compilation successful\n";
  return 0;
}
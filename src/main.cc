/** 
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Diseño y Análisis de Algoritmos
 * Curso: 3º
 * Práctica 2: Experimentación y complejidad computacional
 * 
 * @authors
 *   Gerard Antony Caramazza Vilá <alu0101229775@ull.edu.es>
 *   Álvaro Pérez Ramos <alu0101574042@ull.edu.es>
 * 
 * @date 04/02/2025
 * 
 * @file main.cpp
 * @brief Archivo principal que carga y ejecuta un programa RAM utilizando la clase RamMachineSimulator.
 * 
 * Historial de revisiones:
 *   - 04/02/2025 - Creación del archivo.
 * 
 * @see ram_machine_simulator.h
 * 
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <memory>

#include "ram_machine_simulator.h"

// Modos de direccionamiento
#include "direct_memory_addressing_mode.h"
#include "indirect_memory_addressing_mode.h"
#include "immediate_memory_addressing_mode.h"
#include "array_memory_addressing_mode.h"

// Instrucciones
#include "instructions_load_store_add.h"
#include "instructions_sub_mul_div.h"
#include "instructions_read_write.h"
#include "instructions_jumps.h"

/**
* @brief Convierte una cadena a mayúsculas.
* @param str Cadena de entrada.
* @return Cadena convertida a mayúsculas.
*/
static std::string ToUpperCase(const std::string &str) {
  std::string result;
  for (char c : str) {
    result.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(c))));
  }
  return result;
}

/**
* @brief Estructura auxiliar para parsear una línea del programa RAM.
*/
struct ParsedLine {
  std::string label;       ///< Etiqueta (si existe).
  std::string instruction; ///< Instrucción.
  std::string operand;     ///< Operando (si existe).
};

/**
* @brief Parsea una línea del programa RAM.
* @param line Línea de texto a parsear.
* @param parsed Referencia a la estructura donde se almacenarán los datos parseados.
* @return true si la línea es válida (no es comentario o vacía), false en caso contrario.
*/
bool ParseProgramLine(const std::string &line, ParsedLine &parsed) {
  parsed.label.clear();
  parsed.instruction.clear();
  parsed.operand.clear();

  std::string trimmed = line;
  while (!trimmed.empty() && std::isspace(static_cast<unsigned char>(trimmed.front()))) {
    trimmed.erase(trimmed.begin());
  }
  if (trimmed.empty() || trimmed.front() == '#') {
    return false;
  }

  size_t colon_pos = trimmed.find(':');
  if (colon_pos != std::string::npos) {
    parsed.label = trimmed.substr(0, colon_pos);
    trimmed.erase(0, colon_pos + 1);
    while (!trimmed.empty() && std::isspace(static_cast<unsigned char>(trimmed.front()))) {
      trimmed.erase(trimmed.begin());
    }
  }

  size_t space_pos = trimmed.find(' ');
  if (space_pos == std::string::npos) {
    parsed.instruction = trimmed;
  } else {
    parsed.instruction = trimmed.substr(0, space_pos);
    trimmed.erase(0, space_pos + 1);
    while (!trimmed.empty() && std::isspace(static_cast<unsigned char>(trimmed.front()))) {
      trimmed.erase(trimmed.begin());
    }
    parsed.operand = trimmed;
  }
  parsed.instruction = ToUpperCase(parsed.instruction);
  return true;
}

/**
* @brief Crea el modo de direccionamiento apropiado a partir del operando.
* @param operand Cadena que representa el operando.
* @return Puntero único a un objeto IMemoryAddressingMode.
* @throws std::runtime_error Si ocurre un error de sintaxis en el modo array.
*/
std::unique_ptr<IMemoryAddressingMode> CreateMemoryAddressingMode(const std::string &operand) {
  if (operand.empty()) {
    return nullptr;
  }
  if (operand[0] == '=') {
    long long value = std::stoll(operand.substr(1));
    return std::make_unique<ImmediateMemoryAddressingMode>(value);
  } else if (operand[0] == '*') {
    long long reg_index = std::stoll(operand.substr(1));
    return std::make_unique<IndirectMemoryAddressingMode>(static_cast<int>(reg_index));
  } else {
    size_t bracket_pos = operand.find('[');
    if (bracket_pos != std::string::npos) {
      int base_register = std::stoi(operand.substr(0, bracket_pos));
      size_t close_pos = operand.find(']', bracket_pos + 1);
      if (close_pos == std::string::npos) {
        throw std::runtime_error("Error de sintaxis en el modo array: " + operand);
      }
      int array_pos = std::stoi(operand.substr(bracket_pos + 1, close_pos - (bracket_pos + 1)));
      return std::make_unique<ArrayMemoryAddressingMode>(base_register, array_pos);
    } else {
      long long reg_index = std::stoll(operand);
      return std::make_unique<DirectMemoryAddressingMode>(static_cast<int>(reg_index));
    }
  }
}

/**
* @brief Crea la instrucción adecuada a partir del nombre de la instrucción y el operando.
* @param instruction Nombre de la instrucción.
* @param operand Cadena que representa el operando.
* @return Puntero único a un objeto IInstruction.
*/
std::unique_ptr<IInstruction> CreateInstructionFromOperation(const std::string &instruction,
                                                              const std::string &operand) {
  if (instruction == "LOAD") {
    auto mode = CreateMemoryAddressingMode(operand);
    return std::make_unique<InstructionLoad>(std::move(mode));
  }
  if (instruction == "STORE") {
    auto mode = CreateMemoryAddressingMode(operand);
    return std::make_unique<InstructionStore>(std::move(mode));
  }
  if (instruction == "ADD") {
    auto mode = CreateMemoryAddressingMode(operand);
    return std::make_unique<InstructionAdd>(std::move(mode));
  }
  if (instruction == "SUB") {
    auto mode = CreateMemoryAddressingMode(operand);
    return std::make_unique<InstructionSub>(std::move(mode));
  }
  if (instruction == "MUL") {
    auto mode = CreateMemoryAddressingMode(operand);
    return std::make_unique<InstructionMul>(std::move(mode));
  }
  if (instruction == "DIV") {
    auto mode = CreateMemoryAddressingMode(operand);
    return std::make_unique<InstructionDiv>(std::move(mode));
  }
  if (instruction == "READ") {
    auto mode = CreateMemoryAddressingMode(operand);
    return std::make_unique<InstructionRead>(std::move(mode));
  }
  if (instruction == "WRITE") {
    auto mode = CreateMemoryAddressingMode(operand);
    return std::make_unique<InstructionWrite>(std::move(mode));
  }
  if (instruction == "JUMP") {
    return std::make_unique<InstructionJump>(operand);
  }
  if (instruction == "JZERO") {
    return std::make_unique<InstructionJZero>(operand);
  }
  if (instruction == "JGTZ") {
    return std::make_unique<InstructionJgtz>(operand);
  }
  if (instruction == "HALT") {
    return std::make_unique<InstructionHalt>();
  }
  return nullptr;
}

/**
* @brief Carga un programa RAM desde un fichero de texto y lo añade a la máquina.
* @param filename Nombre del fichero con el programa RAM.
* @param machine Referencia a la máquina RAM.
* @throws std::runtime_error Si ocurre un error al abrir el fichero o se encuentra una instrucción inválida.
*/
void LoadProgramFromFile(const std::string &filename, RamMachineSimulator &machine) {
  std::ifstream fin(filename);
  if (!fin.is_open()) {
    throw std::runtime_error("No se pudo abrir el fichero de programa: " + filename);
  }
  std::string line;
  size_t line_number = 0;
  while (std::getline(fin, line)) {
    line_number++;
    ParsedLine parsed;
    if (!ParseProgramLine(line, parsed)) {
      continue;
    }
    if (!parsed.label.empty()) {
      machine.AddLabel(parsed.label, machine.GetProgramInstructionsCount());
    }
    if (!parsed.instruction.empty()) {
      auto instr_ptr = CreateInstructionFromOperation(parsed.instruction, parsed.operand);
      if (!instr_ptr) {
        std::cerr << "Error: Instrucción inválida en línea " << line_number
                  << ": " << parsed.instruction << " " << parsed.operand << std::endl;
        throw std::runtime_error("Instrucción inválida");
      }
      machine.AddInstruction(std::move(instr_ptr));
    }
  }
  fin.close();
}

/**
* @brief Función principal.
* @param argc Número de argumentos de línea de comandos.
* @param argv Vector de argumentos. Se espera: <programa.ram> <cinta_entrada.txt> <cinta_salida.txt>.
* @return 0 si la ejecución fue exitosa, 1 en caso de error.
*/
int main(int argc, char* argv[]) {
  try {
    if (argc < 4) {
      std::cerr << "Uso: " << argv[0]
                << " <programa.ram> <cinta_entrada.txt> <cinta_salida.txt>\n";
      return 1;
    }
    std::string program_filename   = argv[1];
    std::string input_tape_filename = argv[2];
    std::string output_tape_filename = argv[3];

    RamMachineSimulator machine(100);
    LoadProgramFromFile(program_filename, machine);
    machine.LoadInputTapeFromFile(input_tape_filename);
    machine.ExecuteProgram();
    machine.SaveOutputTapeToFile(output_tape_filename);

    std::cout << "Ejecución finalizada. Instrucciones ejecutadas: "
              << machine.GetExecutedInstructionCount() << std::endl;
  } catch (const std::exception &ex) {
    std::cerr << "Excepción: " << ex.what() << std::endl;
    return 1;
  }
  return 0;
}

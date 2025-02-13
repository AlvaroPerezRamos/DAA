#include "asembler_validator.h"
#include "debugger.h"
#include "file_processor.h"
#include "instruction_checker.h"
#include "jump_validator.h"
#include "program_loader.h"

int main(int argc, char* argv[]) {
  if (argc != 3) {
    std::cerr << "Usage: " << argv[0] << " <input_file> <output_file>"
              << std::endl;
    return 1;
  }

  // Procesar el archivo
  FileProcessor::processFile(argv[1], argv[2]);

  // Cargar el programa
  std::vector<std::string> program;
  std::vector<std::pair<std::string, int>> labels;
  ProgramLoader::loadProgram(argv[2], program, labels);

  // Validar instrucciones
  for (const auto& instruction : program) {
    if (!InstructionChecker::isValidInstruction(instruction)) {
      std::cerr << "Error: Invalid instruction -> " << instruction << std::endl;
      return 1;
    }
  }

  // Validar etiquetas en saltos
  if (!JumpValidator::checkJumpLabels(program, labels)) {
    return 1;
  }

  // Guardar estado en un archivo de depuración
  Debugger::logProgramState("debug.txt", program, labels);

  AssemblerValidator validator;
  validator.addStrategy(std::make_unique<NoTwoLabelsStrategy>());
  validator.addStrategy(std::make_unique<NoTwoInstructionsStrategy>());

  if (!validator.validate(program)) {
    std::cerr << "Errores encontrados en el programa." << std::endl;
    return 1;
  }

  std::cout << "Programa validado correctamente." << std::endl;
  return 0;
}

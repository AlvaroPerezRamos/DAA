/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Diseño y Análisis de Algoritmos
 * Curso: 3º
 * Práctica 4. Experimentación con Programación Dinámica
 *
 * @authors
 *   Gerard Antony Caramazza Vilá <alu0101229775@ull.edu.es>
 *   Álvaro Pérez Ramos <alu0101574042@ull.edu.es>
 *
 * @date 18/03/2025
 *
 * @file main.cpp
 * @brief Punto de entrada de la aplicación TSP.
 *
 * @copyright © Copyright 2025. Todos los derechos reservados.
 */

#include "graph.h"
#include "BruteForceTSP.h"
#include "GreedyTSP.h"
#include "DynamicProgrammingTSP.h"
#include "InstanceGenerator.h"
#include <iostream>
#include <vector>
#include <string>
#include <chrono>

int main(int argc, char *argv[]) {
  // Verificar que se proporcionen los argumentos mínimos.
  if (argc < 2) {
    std::cerr << "Uso: " << argv[0] << " [ -g <num_cities> <output_file> | <ruta_fichero_instancia> ]" << std::endl;
    return 1;
  }

  std::string mode = argv[1];

  // Modo de generación de instancia
  if (mode == "-g" || mode == "--generate") {
    if (argc < 4) {
      std::cerr << "Uso: " << argv[0] << " -g <num_cities> <output_file>" << std::endl;
      return 1;
    }
    int num_cities = std::stoi(argv[2]);
    std::string output_file = argv[3];
    InstanceGenerator instance_generator;
    if (instance_generator.GenerateInstance(num_cities, output_file)) {
      std::cout << "Instancia generada correctamente en: " << output_file << std::endl;
    } else {
      std::cerr << "Error al generar la instancia." << std::endl;
      return 1;
    }
    return 0;
  }

  // Modo resolución TSP: se asume que el primer argumento es la ruta del fichero de instancia.
  std::string instance_file = argv[1];
  Graph tsp_graph;
  if (!tsp_graph.LoadFromFile(instance_file)) {
    std::cerr << "Error: No se pudo cargar la instancia TSP." << std::endl;
    return 1;
  }

  // Tiempo límite de ejecución: 300000 ms = 5 minutos.
  const long long time_limit_ms = 300000;

  // Instanciar los algoritmos
  BruteForceTSP brute_force_solver;
  GreedyTSP greedy_solver;
  DynamicProgrammingTSP dp_solver;

  // Ejecutar cada algoritmo
  auto brute_force_result = brute_force_solver.Solve(tsp_graph, time_limit_ms);
  auto greedy_result = greedy_solver.Solve(tsp_graph, time_limit_ms);
  auto dp_result = dp_solver.Solve(tsp_graph, time_limit_ms);

  // Mostrar resultados en formato de tabla
  std::cout << "Instancia: " << instance_file << std::endl;
  std::cout << "Algoritmo\tRuta\t\tDistancia\tTiempo (ms)" << std::endl;
  std::cout << "---------------------------------------------------------------" << std::endl;
  
  auto print_result = [&](const std::string &algo_name, const std::pair<std::vector<int>, long long> &result) {
    std::cout << algo_name << "\t";
    for (int city : result.first) {
      std::cout << tsp_graph.GetCityName(city) << " ";
    }
    double distance = 0.0;
    if (!result.first.empty()) {
      distance = brute_force_solver.CalculateRouteDistance(tsp_graph, result.first);
    }
    std::cout << "\t" << distance << "\t" << result.second << std::endl;
  };

  print_result("BruteForce", brute_force_result);
  print_result("Greedy", greedy_result);
  print_result("DynamicProg", dp_result);

  return 0;
}
 
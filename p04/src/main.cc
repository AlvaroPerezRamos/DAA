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

#include "BruteForceTSP.h"
#include "DynamicProgrammingTSP.h"
#include "graph.h"
#include "GreedyTSP.h"
#include "InstanceGenerator.h"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main(int argc, char *argv[]) {
  // Verificar que se proporcionen los argumentos mínimos.
  if (argc < 2) {
    std::cerr << "Uso: " << argv[0] << " [ -g <num_ciudades> <fichero_salida> | <ruta_fichero_instancia> ]" << std::endl;
    return 1;
  }

  std::string mode = argv[1];

  // Modo de generación de instancia
  if (mode == "-g" || mode == "--generate") {
    if (argc < 4) {
      std::cerr << "Uso: " << argv[0] << " -g <num_ciudades> <fichero_salida>" << std::endl;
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
  const int minutes = 5;
  const long long time_limit_ms = 60000 * minutes;  // 60000 * 5 = 300000

  // Instanciar los algoritmos
  BruteForceTSP brute_force_solver;
  GreedyTSP greedy_solver;
  DynamicProgrammingTSP dp_solver;

  // Ejecutar cada algoritmo
  auto brute_force_result = brute_force_solver.Solve(tsp_graph, time_limit_ms);
  auto greedy_result = greedy_solver.Solve(tsp_graph, time_limit_ms);
  auto dp_result = dp_solver.Solve(tsp_graph, time_limit_ms);

  // Mostrar resultados en formato de tabla
  std::cout << std::string(75, '-')
            << std::endl
            << std::setw(18) << std::left << "Algoritmo"
            << std::setw(30) << std::left << "Ruta"
            << std::setw(15) << std::left << "Distancia"
            << std::setw(15) << std::left << "Tiempo (ms)"
            << std::endl
            << std::string(75, '-')
            << std::endl;
  
  auto print_result = [&](const std::string &algorithm_name, const std::pair<std::vector<int>, long long> &result) {
    std::ostringstream route_stream;
    for (int city : result.first) {
      route_stream << tsp_graph.GetCityName(city) << " ";
    }
    std::string route_str = route_stream.str();
    double distance = 0.0;
    if (!result.first.empty()) {
      distance = brute_force_solver.CalculateRouteDistance(tsp_graph, result.first);  // Usamos este algoritmo idistintamente ya que todos los algoritmos heredan el mismo método
    }
    
    std::cout << std::setw(18) << std::left << algorithm_name
              << std::setw(30) << std::left << route_str
              << std::setw(15) << std::left << distance
              << std::setw(15) << std::left << (result.second >= time_limit_ms ? std::string("EXCESIVO") : std::to_string(result.second))
              << std::endl;
  };

  print_result("Fuerza Bruta", brute_force_result);
  print_result("Voraz", greedy_result);
  print_result("Prog. Dinamica", dp_result);

  return 0;
}
 
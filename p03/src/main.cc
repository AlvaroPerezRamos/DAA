#include <iostream>
#include <vector>
#include <algorithm>

// Plantilla base para problemas
template <typename Problema, typename Solucion>
class Framework {
 public:
  virtual bool Small(const Problema& p) const = 0;
  virtual Solucion SolveSmall(const Problema& p) const = 0;
  virtual std::vector<Problema> Divide(const Problema& p, int tamanio) const = 0;
  virtual Solucion Combine(const Solucion& s1, const Solucion& s2) const = 0;

  Solucion Solve(const Problema& p, int tamanio) {
    if (Small(p)) {
      return SolveSmall(p);
    } else {
      std::vector<Problema> subproblemas = Divide(p, tamanio);
      Solucion s1 = Solve(subproblemas[0], tamanio / 2);
      Solucion s2 = Solve(subproblemas[1], tamanio / 2);
      return Combine(s1, s2);
    }
  }
};

// Implementación para Merge Sort
class MergeSort : public Framework<std::vector<int>, std::vector<int>> {
 public:
  bool Small(const std::vector<int>& p) const override { return p.size() <= 1; }

  std::vector<int> SolveSmall(const std::vector<int>& p) const override {
    return p;
  }

  std::vector<std::vector<int>> Divide(const std::vector<int>& p, int tamanio) const override {
    int mid = p.size() / 2;
    std::vector<int> left(p.begin(), p.begin() + mid);
    std::vector<int> right(p.begin() + mid, p.end());
    return {left, right};
  }

  std::vector<int> Combine(const std::vector<int>& s1, const std::vector<int>& s2) const override {
    std::vector<int> result;
    std::merge(s1.begin(), s1.end(), s2.begin(), s2.end(), std::back_inserter(result));
    return result;
  }
};

// Implementación para Quick Sort
class QuickSort : public Framework<std::vector<int>, std::vector<int>> {
 public:
  bool Small(const std::vector<int>& p) const override { return p.size() <= 1; }

  std::vector<int> SolveSmall(const std::vector<int>& p) const override {
    return p;
  }

  std::vector<std::vector<int>> Divide(const std::vector<int>& p, int tamanio) const override {
    if (p.empty()) return {{}, {}};  // Caso borde

    int pivot = p[p.size() / 2];
    std::vector<int> left, right;

    for (size_t i = 0; i < p.size(); i++) {
      if (i != p.size() / 2) {  // Excluir el pivote original
        if (p[i] < pivot)
          left.push_back(p[i]);
        else
          right.push_back(p[i]);
      }
    }

    return {left, right};
  }

  std::vector<int> Combine(const std::vector<int>& s1, const std::vector<int>& s2) const override {
    std::vector<int> result = s1;
    result.push_back(s2[0]);  // Insertar el pivote
    result.insert(result.end(), s2.begin() + 1, s2.end());
    return result;
  }
};

// // Implementación para Torres de Hanoi
// class Hanoi : public Framework<int, void> {
//  public:
//   bool Small(const int& p) const override { return p == 1; }

//   void SolveSmall(const int& p) const override {
//     std::cout << "Mover disco de la torre 1 a la torre 3" << std::endl;
//   }

//   std::vector<int> Divide(const int& p, int tamanio) const override {
//     return {p - 1, p - 1};
//   }

//   void Solve(const int& p, int tamanio) {
//     if (Small(p)) {
//       SolveSmall(p);
//     } else {
//       std::vector<int> subproblemas = Divide(p, tamanio);
//       Solve(subproblemas[0], tamanio / 2);
//       std::cout << "Mover disco de la torre 1 a la torre 3" << std::endl;
//       Solve(subproblemas[1], tamanio / 2);
//     }
//   }
// };

// Implementación genérica para búsqueda binaria
class BinarySearch : public Framework<std::pair<std::vector<int>, int>, bool> {
 public:
  bool Small(const std::pair<std::vector<int>, int>& p) const override {
    return p.first.size() == 1;
  }

  bool SolveSmall(const std::pair<std::vector<int>, int>& p) const override {
    return p.first[0] == p.second;
  }

  std::vector<std::pair<std::vector<int>, int>> Divide(
      const std::pair<std::vector<int>, int>& p, int tamanio) const override {
    int mid = p.first.size() / 2;
    std::vector<int> left(p.first.begin(), p.first.begin() + mid);
    std::vector<int> right(p.first.begin() + mid, p.first.end());

    return {{left, p.second}, {right, p.second}};
  }

  bool Combine(const bool& s1, const bool& s2) const override {
    return s1 || s2;
  }
};

int main() {
  std::vector<int> arr = {3, 6, 8, 10, 1, 2, 1};

  std::cout << "Merge Sort: ";
  MergeSort mergeSort;
  std::vector<int> sortedArr = mergeSort.Solve(arr, arr.size());
  for (int x : sortedArr) std::cout << x << " ";
  std::cout << std::endl;

  std::cout << "Quick Sort: ";
  QuickSort quickSort;
  sortedArr = quickSort.Solve(arr, arr.size());
  for (int x : sortedArr) std::cout << x << " ";
  std::cout << std::endl;

  // std::cout << "Torres de Hanoi (3 discos): " << std::endl;
  // Hanoi hanoi;
  // hanoi.Solve(3, 3);

  std::cout << "Búsqueda binaria (buscar 8 en {1, 2, 3, 6, 8, 10}): ";
  BinarySearch binarySearch;
  std::vector<int> sortedVector = {1, 2, 3, 6, 8, 10};
  bool found = binarySearch.Solve({sortedVector, 8}, sortedVector.size());
  std::cout << (found ? "Encontrado" : "No encontrado") << std::endl;

  return 0;
}

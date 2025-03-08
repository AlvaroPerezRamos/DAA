#include <algorithm>
#include <iostream>
#include <vector>

// Plantilla base para problemas
template <typename Problema, typename Solucion>
class Framework {
 public:
  /**
   * @brief If the problem is small enough to be solved directly
   * @param p Problem to be solved
   * @return True if the problem is small enough, false otherwise
   */
  virtual bool Small(const Problema& p) const = 0;

  /**
   * @brief Solve the problem directly
   * @param p Problem to be solved
   * @return Solution to the problem
   */
  virtual Solucion SolveSmall(const Problema& p) const = 0;

  /**
   * @brief Divide the problem into subproblems
   * @param p Problem to be divided
   * @param tamanio Size of the problem
   * @return Vector with the subproblems
   */
  virtual std::vector<Problema> Divide(const Problema& p,
                                       int tamanio) const = 0;

  // Combine method with variadic template to accept any number of arguments
  template <typename... Args>
  /**
   * @brief Combine the solutions of the subproblems
   * @param args Solutions of the subproblems
   * @return Combined solution
   */
  Solucion Combine(const Args&... args) const {
    return CombineImpl(args...);
  }

  /**
   * @brief Combine the solutions of the subproblems
   * @param s1 Solution of the first subproblem
   * @param s2 Solution of the second subproblem
   * @return Combined solution
   */
  virtual Solucion CombineImpl(const Solucion& s1,
                               const Solucion& s2) const = 0;

  /**
   * @brief Solve the problem
   * @param p Problem to be solved
   * @param tamanio Size of the problem
   * @return Solution to the problem
   */
  virtual Solucion Solve(const Problema& p, int tamanio) {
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
template <typename T>
class MergeSort : public Framework<std::vector<T>, std::vector<T>> {
 public:
  /**
   * @brief Check if the problem is small enough to be solved directly
   * @param p Problem to be solved
   * @return True if the problem is small enough, false otherwise
   */
  bool Small(const std::vector<T>& p) const override { return p.size() <= 1; }

  /**
   * @brief Solve the problem directly
   * @param p Problem to be solved
   * @return Solution to the problem
   */
  std::vector<T> SolveSmall(const std::vector<T>& p) const override {
    return p;
  }

  /**
   * @brief Divide the problem into subproblems
   * @param p Problem to be divided
   * @param tamanio Size of the problem
   * @return Vector with the subproblems
   */
  std::vector<std::vector<T>> Divide(const std::vector<T>& p,
                                     int tamanio) const override {
    int mid = p.size() / 2;
    std::vector<T> left(p.begin(), p.begin() + mid);
    std::vector<T> right(p.begin() + mid, p.end());
    return {left, right};
  }

  /**
   * @brief Combine the solutions of the subproblems
   * @param s1 Solution of the first subproblem
   * @param s2 Solution of the second subproblem
   * @return Combined solution
   */
  std::vector<T> CombineImpl(const std::vector<T>& s1,
                             const std::vector<T>& s2) const override {
    std::vector<T> result;
    std::merge(s1.begin(), s1.end(), s2.begin(), s2.end(),
               std::back_inserter(result));
    return result;
  }
};

template <typename T>
class QuickSort : public Framework<std::vector<T>, std::vector<T>> {
 public:
  /**
   * @brief Check if the problem is small enough to be solved directly
   * @param p Problem to be solved
   * @return True if the problem is small enough, false otherwise
   */
  bool Small(const std::vector<T>& p) const override { return p.size() <= 1; }

  /**
   * @brief Solve the problem directly
   * @param p Problem to be solved
   * @return Solution to the problem
   */
  std::vector<T> SolveSmall(const std::vector<T>& p) const override {
    return p;
  }

  /**
   * @brief Divide the problem into subproblems
   * @param p Problem to be divided
   * @param tamanio Size of the problem
   * @return Vector with the subproblems
   */
  std::vector<std::vector<T>> Divide(const std::vector<T>& p,
                                     int tamanio) const override {
    if (p.empty()) return {{}, {}};

    int pivot = p[p.size() / 2];
    std::vector<T> left, right;

    for (size_t i = 0; i < p.size(); i++) {
      if (i != p.size() / 2) {
        if (p[i] < pivot)
          left.push_back(p[i]);
        else
          right.push_back(p[i]);
      }
    }

    return {left, right, {pivot}};
  }

  /**
   * @brief Combine the solutions of the subproblems
   * @param s1 Solution of the first subproblem
   * @param s2 Solution of the second subproblem
   * @return Combined solution
   */
  std::vector<T> CombineImpl(const std::vector<T>& s1,
                             const std::vector<T>& s2) const override {
    // This method is not used in QuickSort
    return {};
  }

  /**
   * @brief Combine the solutions of the subproblems
   * @param s1 solution of the first subproblem
   * @param s2 solution of the second subproblem
   * @param pivot pivot element
   * @return Combined solution
   */
  std::vector<T> Combine(const std::vector<T>& s1, const std::vector<T>& s2,
                         const std::vector<T>& pivot) const {
    std::vector<T> result = s1;
    result.insert(result.end(), pivot.begin(), pivot.end());
    result.insert(result.end(), s2.begin(), s2.end());
    return result;
  }

  /**
   * @brief Solve the problem
   * @param p Problem to be solved
   * @param tamanio Size of the problem
   * @return Solution to the problem
   */
  std::vector<T> Solve(const std::vector<T>& p, int tamanio) {
    if (Small(p)) {
      return SolveSmall(p);
    } else {
      std::vector<std::vector<T>> subproblemas = Divide(p, tamanio);
      std::vector<T> s1 = Solve(subproblemas[0], tamanio / 2);
      std::vector<T> s2 = Solve(subproblemas[1], tamanio / 2);
      return Combine(s1, s2, subproblemas[2]);
    }
  }
};

int main() {
  MergeSort<int> merge_sort;
  std::vector<int> v = {1, 3, 5, 2, 23, 33 , 6, 4, 7, 8, 10};
  std::vector<int> sorted = merge_sort.Solve(v, v.size());
  std::cout << "Sorted by Merge Sort: ";
  for (int i : sorted) {
    std::cout << i << " ";
  }
  std::cout << std::endl;

  QuickSort<int> quick_sort;
  std::vector<int> v2 = {1, 3, 5, 2, 23, 33, 6, 4, 7, 8, 10};
  std::vector<int> sorted2 = quick_sort.Solve(v2, v2.size());
  std::cout << "Sorted by Quick Sort: ";
  for (int i : sorted2) {
    std::cout << i << " ";
  }
  std::cout << std::endl;
  return 0;
}
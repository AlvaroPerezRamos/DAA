#ifndef ALGORITHM_H
#define ALGORITHM_H

#include <vector>

#include "binarySearch.h"
#include "hanoiTowers.h"

template <typename T>
class Algorithm {
 public:
  virtual ~Algorithm() = default;
  virtual std::vector<T> Execute(const std::vector<T>& data) = 0;
};

template <typename T>
class BinarySearchAlgorithm : public Algorithm<T> {
 private:
  BinarySearch<T> binarySearch;
  T target_;

 public:
  BinarySearchAlgorithm(T target) : binarySearch(target), target_(target) {}

  std::vector<T> Execute(const std::vector<T>& data) override {
    int index = binarySearch.Solve(data, data.size());
    if (index != -1) {
      return {data[index]};  // Return the found element
    }
    return {};  // Return an empty vector if not found
  }
};

template <typename T>
class HanoiTowersAlgorithm : public Algorithm<T> {
 private:
  HanoiTowers hanoi;

 public:
  HanoiTowersAlgorithm(char origen, char destino, char auxiliar)
      : hanoi(origen, destino, auxiliar) {}

  std::vector<T> Execute(const std::vector<T>& data) override {
    return hanoi.Solve(data[0], data[0]);
  }
};

#endif  // ALGORITHM_H
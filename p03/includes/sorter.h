#ifndef SORTER_H
#define SORTER_H

#include <vector>
#include "mergeSort.h"
#include "quickSort.h"

template <typename T>
class Sorter {
 public:
  virtual ~Sorter() = default;
  virtual std::vector<T> Sort(const std::vector<T>& data) = 0;
};

template <typename T>
class MergeSortSorter : public Sorter<T> {
 private:
  MergeSort<T> mergeSort;

 public:
  std::vector<T> Sort(const std::vector<T>& data) override {
    return mergeSort.Solve(data, data.size());
  }
};

template <typename T>
class QuickSortSorter : public Sorter<T> {
 private:
  QuickSort<T> quickSort;

 public:
  std::vector<T> Sort(const std::vector<T>& data) override {
    return quickSort.Solve(data, data.size());
  }
};

#endif  // SORTER_H
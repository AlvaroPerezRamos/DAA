#include <iostream>
#include <vector>

#include "../includes/sorter.h"

int main() {
  std::vector<int> data = {1, 3, 5, 2, 23, 33, 6, 4, 7, 8, 10};

  // Use MergeSort
  MergeSortSorter<int> mergeSorter;
  std::vector<int> sortedByMerge = mergeSorter.Sort(data);
  std::cout << "Sorted by Merge Sort: ";
  for (int i : sortedByMerge) {
    std::cout << i << " ";
  }
  std::cout << std::endl;

  // Use QuickSort
  QuickSortSorter<int> quickSorter;
  std::vector<int> sortedByQuick = quickSorter.Sort(data);
  std::cout << "Sorted by Quick Sort: ";
  for (int i : sortedByQuick) {
    std::cout << i << " ";
  }
  std::cout << std::endl;

  return 0;
}
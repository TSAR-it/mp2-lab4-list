#ifndef MERGE_SORTED_H
#define MERGE_SORTED_H

#include "tnode.h"

// Задача 13. Оба списка отсортированы по неубыванию и не имеют общих узлов.
// После слияния узлы принадлежат одной цепочке, начало которой возвращает функция.
template<class T>
TNode<T>* MergeSorted(TNode<T>* first, TNode<T>* second);

#include "../src/merge_sorted.cpp"

#endif

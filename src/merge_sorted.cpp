#ifndef MERGE_SORTED_CPP
#define MERGE_SORTED_CPP

#include "merge_sorted.h"

template<class T>
TNode<T>* MergeSorted(TNode<T>* first, TNode<T>* second)
{
  if (!first)
    return second;
  if (!second)
    return first;

  // Начинаем с меньшей головы. При равенстве берём узел первого списка.
  if (second->value < first->value)
  {
    TNode<T>* head = second;
    second = second->next;
    head->next = first;
    first = head;
  }

  TNode<T>* current = first;
  while (current->next && second)
  {
    if (second->value < current->next->value)
    {
      TNode<T>* node = second;
      second = second->next;
      node->next = current->next;
      current->next = node;
    }
    current = current->next;
  }

  // Остаток второго списка уже упорядочен.
  if (second)
    current->next = second;
  return first;
}

#endif

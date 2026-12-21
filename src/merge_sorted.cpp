#ifndef MERGE_SORTED_CPP
#define MERGE_SORTED_CPP

#include "merge_sorted.h"

template<class T>
TNode<T>* MergeSorted(TNode<T>* first, TNode<T>* second)
{
  TNode<T>* head = nullptr;
  TNode<T>* tail = nullptr;

  while (first || second)
  {
    // При равенстве сохраняем порядок и берём узел первого списка.
    TNode<T>* node;
    if (!first || (second && second->value < first->value))
    {
      node = second;
      second = second->next;
    }
    else
    {
      node = first;
      first = first->next;
    }

    node->prev = tail;
    if (tail)
      tail->next = node;
    else
      head = node;
    tail = node;
  }

  if (tail)
    tail->next = nullptr;
  return head;
}

#endif

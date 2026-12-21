#ifndef TLIST_CPP
#define TLIST_CPP

#include "tlist.h"
#include "merge_sorted.h"
#include <stdexcept>
#include <utility>

template<class T>
TList<T>::TList(const TList& other) : TList()
{
  for (const Node* node = other.head; node; node = node->next)
    PushBack(node->value);
}

template<class T>
void TList<T>::Swap(TList& other) noexcept
{
  std::swap(head, other.head);
  std::swap(tail, other.tail);
  std::swap(count, other.count);
}

template<class T>
TList<T>& TList<T>::operator=(const TList& other)
{
  if (this != &other)
  {
    TList copy(other);
    Swap(copy);
  }
  return *this;
}

template<class T>
TList<T>::~TList()
{
  Clear();
}

template<class T>
void TList<T>::Clear() noexcept
{
  while (head)
  {
    Node* old = head;
    head = head->next;
    delete old;
  }
  tail = nullptr;
  count = 0;
}

template<class T>
bool TList<T>::IsEmpty() const
{
  return head == nullptr;
}

template<class T>
int TList<T>::GetSize() const
{
  return count;
}

template<class T>
typename TList<T>::Node* TList<T>::NodeAt(int index) const
{
  if (index < 0 || index >= count)
    throw std::out_of_range("List index out of range");

  if (index == count - 1)
    return tail;

  Node* node = head;
  for (int i = 0; i < index; ++i)
    node = node->next;
  return node;
}

template<class T>
T& TList<T>::operator[](int index)
{
  return NodeAt(index)->value;
}

template<class T>
const T& TList<T>::operator[](int index) const
{
  return NodeAt(index)->value;
}

template<class T>
const T& TList<T>::Front() const
{
  return NodeAt(0)->value;
}

template<class T>
const T& TList<T>::Back() const
{
  return NodeAt(count - 1)->value;
}

template<class T>
int TList<T>::Find(const T& value) const
{
  int index = 0;
  for (const Node* node = head; node; node = node->next)
  {
    if (node->value == value)
      return index;
    ++index;
  }
  return -1;
}

template<class T>
void TList<T>::PushFront(const T& value)
{
  head = new Node{value, head};
  if (!tail)
    tail = head;
  ++count;
}

template<class T>
void TList<T>::PushBack(const T& value)
{
  Node* node = new Node{value, nullptr};
  if (tail)
    tail->next = node;
  else
    head = node;
  tail = node;
  ++count;
}

template<class T>
void TList<T>::Insert(int index, const T& value)
{
  if (index < 0 || index > count)
    throw std::out_of_range("Invalid insertion position");

  if (index == 0)
    PushFront(value);
  else if (index == count)
    PushBack(value);
  else
  {
    Node* previous = NodeAt(index - 1);
    previous->next = new Node{value, previous->next};
    ++count;
  }
}

template<class T>
void TList<T>::PopFront()
{
  if (!head)
    throw std::out_of_range("List is empty");

  Node* old = head;
  head = head->next;
  if (!head)
    tail = nullptr;
  delete old;
  --count;
}

template<class T>
void TList<T>::PopBack()
{
  Erase(count - 1);
}

template<class T>
void TList<T>::Erase(int index)
{
  if (index < 0 || index >= count)
    throw std::out_of_range("Invalid removal position");

  if (index == 0)
  {
    PopFront();
    return;
  }

  Node* previous = NodeAt(index - 1);
  Node* old = previous->next;
  previous->next = old->next;
  if (old == tail)
    tail = previous;
  delete old;
  --count;
}

template<class T>
void TList<T>::Merge(TList& other)
{
  if (this == &other || other.IsEmpty())
    return;

  head = MergeSorted(head, other.head);
  // Если старый хвост получил продолжение, последним стал хвост other.
  if (!tail || tail->next)
    tail = other.tail;
  count += other.count;

  other.head = other.tail = nullptr;
  other.count = 0;
}

template<class T>
std::ostream& operator<<(std::ostream& out, const TList<T>& list)
{
  for (auto node = list.head; node; node = node->next)
  {
    if (node != list.head)
      out << ' ';
    out << node->value;
  }
  return out;
}

#endif

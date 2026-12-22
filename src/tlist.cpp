#ifndef TLIST_CPP
#define TLIST_CPP

#include "tlist.h"
#include "merge_sorted.h"
#include <stdexcept>
#include <utility>

template<class T>
typename TList<T>::Iterator& TList<T>::Iterator::operator++()
{
  node = node->next;
  return *this;
}

template<class T>
typename TList<T>::Iterator TList<T>::Iterator::operator++(int)
{
  Iterator old = *this;
  ++(*this);
  return old;
}

template<class T>
typename TList<T>::Iterator& TList<T>::Iterator::operator--()
{
  // Позиция end() находится сразу за хвостом списка.
  node = node ? node->prev : owner->tail;
  return *this;
}

template<class T>
typename TList<T>::Iterator TList<T>::Iterator::operator--(int)
{
  Iterator old = *this;
  --(*this);
  return old;
}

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

  Node* node;
  if (index < count / 2)
  {
    node = head;
    for (int i = 0; i < index; ++i)
      node = node->next;
  }
  else
  {
    node = tail;
    for (int i = count - 1; i > index; --i)
      node = node->prev;
  }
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
typename TList<T>::Node* TList<T>::InsertBetween(Node* left, Node* right, const T& value)
{
  Node* node = new Node{value, right, left};
  if (left)
    left->next = node;
  else
    head = node;

  if (right)
    right->prev = node;
  else
    tail = node;
  ++count;
  return node;
}

template<class T>
void TList<T>::PushFront(const T& value)
{
  InsertBetween(nullptr, head, value);
}

template<class T>
void TList<T>::PushBack(const T& value)
{
  InsertBetween(tail, nullptr, value);
}

template<class T>
void TList<T>::Insert(int index, const T& value)
{
  if (index == count)
  {
    PushBack(value);
    return;
  }

  Node* right = NodeAt(index);
  InsertBetween(right->prev, right, value);
}

template<class T>
typename TList<T>::Iterator TList<T>::Insert(Iterator previous, const T& value)
{
  if (previous.owner != this)
    throw std::invalid_argument("Iterator belongs to another list");
  if (!previous.node)
    throw std::out_of_range("Cannot insert after end()");

  // Оба соседа уже известны, обход списка не нужен.
  Node* left = previous.node;
  return Iterator(this, InsertBetween(left, left->next, value));
}

template<class T>
void TList<T>::RemoveNode(Node* node)
{
  if (!node)
    throw std::out_of_range("List is empty");

  if (node->prev)
    node->prev->next = node->next;
  else
    head = node->next;

  if (node->next)
    node->next->prev = node->prev;
  else
    tail = node->prev;

  delete node;
  --count;
}

template<class T>
void TList<T>::PopFront()
{
  RemoveNode(head);
}

template<class T>
void TList<T>::PopBack()
{
  RemoveNode(tail);
}

template<class T>
void TList<T>::Erase(int index)
{
  RemoveNode(NodeAt(index));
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

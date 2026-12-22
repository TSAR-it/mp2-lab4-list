#ifndef TLIST_H
#define TLIST_H

#include "tnode.h"
#include <iterator>
#include <memory>
#include <ostream>

template<class T = int>
class TList
{
private:
  using Node = TNode<T>;

  Node* head = nullptr;
  Node* tail = nullptr;
  int count = 0;

  Node* NodeAt(int index) const;
  Node* InsertBetween(Node* left, Node* right, const T& value);
  void RemoveNode(Node* node);
  void Swap(TList& other) noexcept;

public:
  class Iterator
  {
    friend class TList;
    TList* owner = nullptr;
    Node* node = nullptr;

    Iterator(TList* list, Node* current) : owner(list), node(current) {}

  public:
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;

    Iterator() = default;
    T& operator*() const { return node->value; }
    T* operator->() const { return std::addressof(node->value); }
    Iterator& operator++();
    Iterator operator++(int);
    Iterator& operator--();
    Iterator operator--(int);
    bool operator==(const Iterator& other) const
    {
      return owner == other.owner && node == other.node;
    }
    bool operator!=(const Iterator& other) const { return !(*this == other); }
  };

  using iterator = Iterator;

  TList() = default;
  TList(const TList& other);
  TList& operator=(const TList& other);
  ~TList();

  Iterator begin() { return Iterator(this, head); }
  Iterator end() { return Iterator(this, nullptr); }

  bool IsEmpty() const;
  int GetSize() const;
  T& operator[](int index);
  const T& operator[](int index) const;
  const T& Front() const;
  const T& Back() const;
  int Find(const T& value) const;

  void PushFront(const T& value);
  void PushBack(const T& value);
  // По индексу вставляем на позицию index, по итератору — после previous.
  void Insert(int index, const T& value);
  Iterator Insert(Iterator previous, const T& value);
  void PopFront();
  void PopBack();
  void Erase(int index);
  void Merge(TList& other);
  void Clear() noexcept;

  template<class U>
  friend std::ostream& operator<<(std::ostream& out, const TList<U>& list);
};

#include "../src/tlist.cpp"

#endif

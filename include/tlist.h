#ifndef TLIST_H
#define TLIST_H

#include "tnode.h"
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
  void InsertBetween(Node* left, Node* right, const T& value);
  void RemoveNode(Node* node);
  void Swap(TList& other) noexcept;

public:
  TList() = default;
  TList(const TList& other);
  TList& operator=(const TList& other);
  ~TList();

  bool IsEmpty() const;
  int GetSize() const;
  T& operator[](int index);
  const T& operator[](int index) const;
  const T& Front() const;
  const T& Back() const;
  int Find(const T& value) const;

  void PushFront(const T& value);
  void PushBack(const T& value);
  void Insert(int index, const T& value);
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

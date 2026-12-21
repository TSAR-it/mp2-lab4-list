#ifndef TNODE_H
#define TNODE_H

template<class T = int>
struct TNode
{
  T value;
  TNode* next = nullptr;
  TNode* prev = nullptr;
};

#endif

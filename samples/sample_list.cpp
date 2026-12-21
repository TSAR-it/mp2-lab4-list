#include "tlist.h"

#include <iostream>
#include <sstream>
#include <string>

bool ReadList(TList<int>& list)
{
  std::string line;
  if (!std::getline(std::cin, line))
    return false;

  std::istringstream input(line);
  while (!(input >> std::ws).eof())
  {
    int value;
    if (!(input >> value) || (!list.IsEmpty() && value < list.Back()))
      return false;
    list.PushBack(value);
  }
  return true;
}

int main()
{
  TList<int> first, second;
  std::cout << "Введите два списка по одному в строке. Числа укажите по неубыванию через пробел.\n";
  if (!ReadList(first) || !ReadList(second))
  {
    std::cerr << "Ожидались целые числа в порядке неубывания.\n";
    return 1;
  }

  first.Merge(second);
  std::cout << "Результат: " << first << '\n';
}

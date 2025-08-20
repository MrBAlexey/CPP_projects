#pragma once

#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

namespace s21 {

template <typename T, std::size_t N>
class array {
 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using iterator = T *;
  using const_iterator = const T *;
  using size_type = std::size_t;

  array() = default;
  array(std::initializer_list<value_type> const &items);
  array(const array &a);
  array(array &&a);
  ~array() = default;

  array<T, N> &operator=(
      array &&a);  // оператор перемещеия, т.к. исползуется rvalue &&a
  // правило 5 (если определили один метод или конструктор, должны определить и
  // остальные:
  //  Конструктор копирования
  //  Оператор присваивания копированием
  //  Конструктор перемещения
  //  Оператор присваивания перемещением)
  array<T, N> &operator=(array &a);  // оператор копирования

  // element access
  reference at(size_type pos);
  const_reference at(size_type pos) const;

  reference operator[](size_type pos) { return at(pos); };
  const_reference operator[](size_type pos) const { return at(pos); };

  reference front() { return arr[0]; };
  const_reference front() const { return arr[0]; };

  reference back() { return arr[arr_size - 1]; };
  const_reference back() const { return arr[arr_size - 1]; };

  iterator data() { return arr; };
  const_iterator data() const { return arr; };

  iterator begin() { return arr; };
  const_iterator begin() const { return arr; };
  const_iterator cbegin() const { return arr; };

  iterator end() { return arr + arr_size; };
  const_iterator end() const { return arr + arr_size; };
  const_iterator cend() const { return arr + arr_size; };

  bool empty() { return arr_size == 0; };

  size_type size() { return arr_size; };
  size_type max_size() {
    return std::numeric_limits<size_type>::max() / sizeof(value_type);
    ;
  };

  void swap(array &other);
  void fill(const_reference value) { std::fill_n(arr, arr_size, value); };

 private:
  T arr[N] = {};
  size_type arr_size = N;
};
#include "../definitions/array.cpp"
}  // namespace s21
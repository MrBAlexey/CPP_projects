#pragma once

#include <algorithm>  //для std::copy
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

namespace s21 {

template <typename T>
class vector {
 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using iterator = T *;
  using const_iterator = const T *;
  using size_type = std::size_t;

  vector();
  explicit vector(size_type n);
  vector(std::initializer_list<value_type> const &items);
  vector(const vector &v);
  vector(vector &&v);
  ~vector();

  /*
  оператор перемещения, т.к. используется rvalue &&a
    правило 5 (если определили один метод или конструктор, должны определить и
    остальные:
     Конструктор копирования
     Оператор присваивания копированием
     Конструктор перемещения
     Оператор присваивания перемещением)
  */
  vector &operator=(vector &&v);
  vector &operator=(const vector &v);  // оператор копирования

  // element access
  reference at(size_type pos);
  const_reference at(size_type pos) const;

  reference operator[](size_type pos) { return at(pos); };
  const_reference operator[](size_type pos) const { return at(pos); };

  reference front() { return vector_data_ptr[0]; };
  const_reference front() const { return vector_data_ptr[0]; };

  reference back() { return vector_data_ptr[vector_size - 1]; };
  const_reference back() const { return vector_data_ptr[vector_size - 1]; };

  iterator data() { return vector_data_ptr; };
  const_iterator data() const { return vector_data_ptr; };

  iterator begin() { return vector_data_ptr; };
  const_iterator begin() const { return vector_data_ptr; };
  const_iterator cbegin() const { return vector_data_ptr; };

  iterator end() { return vector_data_ptr + vector_size; };
  const_iterator end() const { return vector_data_ptr + vector_size; };
  const_iterator cend() const { return vector_data_ptr + vector_size; };

  bool empty() { return vector_size == 0; };

  size_type size() { return vector_size; };
  size_type max_size() {
    return std::numeric_limits<size_type>::max() / sizeof(value_type);
  };

  // allocate storage of size elements and copies current
  // array elements to a newely allocated array
  void reserve(size_type size);

  // returns the number of elements that can be held in currently allocated
  // storage
  size_type capacity() { return vector_capacity; };

  // reduces memory usage by freeing unused memory
  void shrink_to_fit();

  // Modifiers

  // clears the contents
  void clear();

  // inserts elements into concrete pos and returns
  // the iterator that points to the new element
  iterator insert(iterator pos, const_reference value);

  template <typename... Args>
  iterator insert_many(const_iterator pos, Args &&...args);

  template <typename... Args>
  void insert_many_back(Args &&...args);

  // erases element at pos
  void erase(iterator pos);
  void push_back(const_reference value);
  void pop_back();
  void swap(vector &other);

 private:
  size_type vector_capacity;
  size_type vector_size;
  T *vector_data_ptr;
};
#include "../definitions/vector.cpp"
}  // namespace s21

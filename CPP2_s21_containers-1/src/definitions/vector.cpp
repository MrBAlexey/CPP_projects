#ifndef VECTOR_CPP
#define VECTOR_CPP

#include "../headers/s21_vector.hpp"
using namespace s21;

template <typename T>
vector<T>::vector()
    : vector_capacity(0), vector_size(0), vector_data_ptr(nullptr){};

template <typename T>
vector<T>::vector(size_type n)
    : vector_capacity(n),
      vector_size(n),
      vector_data_ptr(new T[vector_capacity]){};

template <typename T>
vector<T>::vector(std::initializer_list<value_type> const &items)
    : vector(items.size()) {
  std::copy(items.begin(), items.end(), vector_data_ptr);
}

template <typename T>
vector<T>::vector(const vector &v) : vector(v.vector_size) {
  if (v.vector_data_ptr) {
    std::copy(v.begin(), v.end(), vector_data_ptr);
  }
}

template <typename T>
vector<T>::vector(vector &&v)
    : vector_capacity(v.vector_capacity),
      vector_size(v.vector_size),
      vector_data_ptr(v.vector_data_ptr) {
  v.vector_data_ptr = nullptr;
  v.vector_size = 0;
  v.vector_capacity = 0;
}

template <typename T>
vector<T>::~vector() {
  clear();
}

template <typename T>
vector<T> &vector<T>::operator=(vector &&v) {
  if (this != &v) {
    clear();
    vector_size = v.vector_size;
    vector_capacity = v.vector_capacity;
    vector_data_ptr = std::move(v.vector_data_ptr);

    v.vector_data_ptr = nullptr;
    v.vector_size = 0;
    v.vector_capacity = 0;
  }
  return *this;
}

template <typename T>
vector<T> &vector<T>::operator=(const vector &v) {
  if (this != &v) {
    clear();

    vector_size = v.vector_size;
    vector_capacity = v.vector_capacity;
    vector_data_ptr = new T[v.vector_size];
    if (!vector_data_ptr) {
      throw std::bad_alloc();
    } else {
      std::copy(v.begin(), v.end(), vector_data_ptr);
    }
  }
  return *this;
}

template <typename T>
typename vector<T>::reference vector<T>::at(size_type pos) {
  if (pos >= vector_size) {
    throw std::out_of_range("Index out of range");
  }

  return vector_data_ptr[pos];
}

template <typename T>
typename vector<T>::const_reference vector<T>::at(size_type pos) const {
  if (pos >= vector_size) {
    throw std::out_of_range("Index out of range");
  }

  return vector_data_ptr[pos];
}

template <typename T>
void vector<T>::reserve(size_type size) {
  if (size <= vector_capacity) {
    throw std::length_error("New capacity smaller then current size");
  } else if (size > max_size()) {
    throw std::length_error("New capacity biger then maximum size");
  } else {
    value_type *new_data_ptr = new value_type[size];
    std::copy(vector_data_ptr, vector_data_ptr + vector_size, new_data_ptr);

    delete[] vector_data_ptr;
    vector_data_ptr = new_data_ptr;
    vector_capacity = size;
  }
}

template <typename T>
void vector<T>::shrink_to_fit() {
  if (vector_capacity > vector_size) {
    value_type *new_data_ptr = new value_type[vector_size];
    std::copy(vector_data_ptr, vector_data_ptr + vector_size, new_data_ptr);

    delete[] vector_data_ptr;
    vector_data_ptr = new_data_ptr;
    vector_capacity = vector_size;
  }
}

template <typename T>
void vector<T>::clear() {
  if (vector_data_ptr) delete[] vector_data_ptr;
  vector_data_ptr = 0;
  vector_capacity = 0;
}

template <typename T>
typename vector<T>::iterator vector<T>::insert(iterator pos,
                                               const_reference value) {
  if (pos < begin() || pos > end()) {
    throw std::out_of_range("Index position is out of range");
  }

  size_type new_item_pos = pos - vector_data_ptr;

  if (vector_size + 1 > vector_capacity) {
    reserve(vector_capacity ? vector_capacity * 2 : 1);
  }

  std::move_backward(vector_data_ptr + new_item_pos, end(), end() + 1);
  vector_data_ptr[new_item_pos] = value;
  ++vector_size;

  return vector_data_ptr + new_item_pos;
}

template <typename T>
template <typename... Args>
typename vector<T>::iterator vector<T>::insert_many(const_iterator pos,
                                                    Args &&...args) {
  vector<value_type> tmp{args...};
  iterator cur_pos = begin() + (pos - cbegin());
  for (size_t i = 0; i < tmp.size(); ++i) {
    cur_pos = insert(cur_pos, tmp[i]);
    ++cur_pos;
  }

  return cur_pos;
}

template <typename T>
template <typename... Args>
void vector<T>::insert_many_back(Args &&...args) {
  insert_many(cend(), args...);
}

template <typename T>
void vector<T>::erase(iterator pos) {
  for (iterator cur = pos; cur != end(); ++cur) *cur = *(cur + 1);
  --vector_size;
}

template <typename T>
void vector<T>::push_back(const_reference value) {
  if (vector_size == vector_capacity)
    reserve(vector_capacity ? vector_capacity * 2 : 1);
  *(vector_data_ptr + vector_size) = value;
  ++vector_size;
}

template <typename T>
void vector<T>::pop_back() {
  if (vector_size) --vector_size;
}

template <typename T>
void vector<T>::swap(vector &other) {
  std::swap(vector_data_ptr, other.vector_data_ptr);
  std::swap(vector_size, other.vector_size);
  std::swap(vector_capacity, other.vector_capacity);
}
#endif
#ifndef ARRAY_CPP
#define ARRAY_CPP

#include "../headers/s21_array.hpp"

using namespace s21;

// parameters constructor
template <typename T, std::size_t N>
array<T, N>::array(std::initializer_list<value_type> const &items) : array() {
  std::copy(items.begin(), items.end(), arr);
}

// copy constructor
template <typename T, std::size_t N>
array<T, N>::array(const array<T, N> &a) {
  std::copy(a.arr, a.arr + arr_size, arr);
}

// move constructor
template <typename T, std::size_t N>
array<T, N>::array(array<T, N> &&a) : array() {
  std::move(a.arr, a.arr + arr_size, arr);
  for (std::size_t i = 0; i < a.arr_size; i++) {
    a.arr[i] = T();  // обнуление первого массива
  }
}

template <typename T, std::size_t N>
array<T, N> &array<T, N>::operator=(array &&a) {
  if (this != &a) {
    arr_size = a.arr_size;
    std::move(a.arr, a.arr + a.arr_size, arr);
    for (std::size_t i = 0; i < a.arr_size; i++) {
      a.arr[i] = T();  // обнуление первого массива
    }
  }
  return *this;
}

template <typename T, std::size_t N>
array<T, N> &array<T, N>::operator=(array &a) {
  if (this != &a) {
    arr_size = a.arr_size;
    std::copy(a.arr, a.arr + a.arr_size, arr);
  }
  return *this;
}

template <typename T, std::size_t N>
typename array<T, N>::reference array<T, N>::at(size_type pos) {
  if (pos >= arr_size || arr_size == 0) {
    throw std::out_of_range("out_of_range");
  }
  return arr[pos];
}

template <typename T, std::size_t N>
typename array<T, N>::const_reference array<T, N>::at(size_type pos) const {
  if (pos >= arr_size || arr_size == 0) {
    throw std::out_of_range("out_of_range");
  }
  return arr[pos];
}

template <typename T, std::size_t N>
void array<T, N>::swap(array &other) {
  std::swap(arr, other.arr);
  std::swap(arr_size, other.arr_size);
};

#endif
#pragma once

// using namespace std;
#include "s21_list.hpp"

namespace s21 {

template <typename T>
class queue {
  list<T> que_object;

 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using size_type = std::size_t;

  queue() : que_object() {};
  queue(std::initializer_list<value_type> const &items) : que_object(items) {};
  queue(const queue &q) : que_object(q.que_object) {};
  queue(queue &&q) : que_object(std::move(q.que_object)) {};
  ~queue() { que_object.clear(); };

  queue &operator=(queue &&q) {
    que_object = q.que_object;
    return *this;
  };

  const_reference front() { return que_object.front(); };
  const_reference back() { return que_object.back(); };

  bool empty() { return que_object.empty(); };
  size_type size() { return que_object.size(); };

  void push(const_reference value) { que_object.push_back(value); };
  void pop() { que_object.pop_front(); };
  void swap(queue &other) { que_object.swap(other.que_object); };
};
}  // namespace s21
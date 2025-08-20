#pragma once

#include "s21_list.hpp"

namespace s21 {

template <typename T>
class stack {
 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using size_type = std::size_t;

  stack() : stk_object() { stk_object.reverse(); }  // base constructor
  // constructor parameters
  stack(std::initializer_list<value_type> const &items) : stk_object(items) {
    stk_object.reverse();
  }
  // constructor copy
  stack(const stack &s) : stk_object(s.stk_object) {}
  // constructor move
  stack(stack &&s) : stk_object(std::move(s.stk_object)) {}

  // destructor
  ~stack() { stk_object.clear(); }

  const_reference top() {
    return stk_object.front();
  }  // accesses the top element
  bool empty() {
    return stk_object.empty();
  }  // 	checks whether the container is empty
  size_type size() {
    return stk_object.size();
  }  // returns the number of elements

  void push(const_reference value) { stk_object.push_front(value); }
  void pop() { stk_object.pop_front(); }
  void swap(stack &other) { stk_object.swap(other.stk_object); }

 private:
  list<T> stk_object;
};
};  // namespace s21
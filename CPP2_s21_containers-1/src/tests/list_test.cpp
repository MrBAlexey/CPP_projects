#include "test_header.hpp"

using namespace s21;

TEST(list, Constructor_default) {
  s21::list<int> s21_list;
  std::list<int> std_list;
  EXPECT_EQ(s21_list.size(), std_list.size());
  EXPECT_EQ(s21_list.empty(), std_list.empty());
}

TEST(list, Constructor_with_parameters) {
  s21::list<double> s21_list(5);
  std::list<double> std_list(5);
  EXPECT_EQ(s21_list.size(), std_list.size());
  EXPECT_EQ(s21_list.empty(), std_list.empty());
}

TEST(list, Constructor_init_list) {
  s21::list<int> s21_list = {1, 2, 3, 4, 5};
  std::list<int> std_list = {1, 2, 3, 4, 5};
  EXPECT_EQ(s21_list.front(), std_list.front());
  EXPECT_EQ(s21_list.back(), std_list.back());
  EXPECT_EQ(s21_list.size(), std_list.size());
}

TEST(list, Constructor_copy) {
  s21::list<char> s21_list_1 = {'c', 'h', 'a', 'r'};
  std::list<char> std_list_1 = {'c', 'h', 'a', 'r'};
  s21::list<char> s21_list_2 = s21_list_1;
  std::list<char> std_list_2 = std_list_1;

  EXPECT_EQ(s21_list_1.size(), s21_list_2.size());
  EXPECT_EQ(std_list_1.size(), std_list_2.size());
  auto it1 = s21_list_1.begin();
  auto it2 = s21_list_2.begin();
  while (it1 != s21_list_1.end()) {
    EXPECT_EQ(*it1, *it2);
    ++it1, ++it2;
  }
}

TEST(list, Constructor_move) {
  s21::list<char> s21_list_1 = {'c', 'h', 'a', 'r'};
  std::list<char> std_list_1 = {'c', 'h', 'a', 'r'};

  s21::list<char> s21_list_2 = std::move(s21_list_1);
  std::list<char> std_list_2 = std::move(std_list_1);

  EXPECT_EQ(s21_list_2.size(), std_list_2.size());
  EXPECT_EQ(s21_list_1.size(), std_list_1.size());
  EXPECT_EQ(s21_list_1.empty(), std_list_1.empty());

  auto it1 = s21_list_2.begin();
  auto it2 = std_list_2.begin();
  while (it1 != s21_list_2.end()) {
    EXPECT_EQ(*it1, *it2);
    ++it1, ++it2;
  }
}

TEST(list, Iterators) {
  s21::list<int> s21_list = {5, 17, 22, 34};
  std::list<int> std_list = {5, 17, 22, 34};
  auto it1 = s21_list.begin();
  auto it2 = std_list.begin();
  while (it1 != s21_list.end()) {
    EXPECT_EQ(*it1, *it2);
    *it1++;
    *it2++;
  }
}

TEST(list, Capacity_empty) {
  s21::list<int> s21_list_1;
  s21::list<int> s21_list_2(5);
  EXPECT_TRUE(s21_list_1.empty());
  EXPECT_FALSE(s21_list_2.empty());
}

TEST(list, Capacity_size) {
  s21::list<int> s21_list_1;
  s21::list<int> s21_list_2(5);
  s21::list<int> s21_list_3 = {5, 22, 34};
  s21::list<int> s21_list_4 = {5, 17, 22, 34};
  EXPECT_EQ(s21_list_1.size(), std::size_t(0));
  EXPECT_EQ(s21_list_2.size(), std::size_t(5));
  EXPECT_EQ(s21_list_3.size(), std::size_t(3));
  EXPECT_EQ(s21_list_4.size(), std::size_t(4));
}

TEST(list, Modifier_clear) {
  s21::list<int> s21_list_1 = {5, 17, 22, 34};
  s21_list_1.clear();
  EXPECT_TRUE(s21_list_1.empty());
}

TEST(list, Modifier_insert) {
  s21::list<int> s21_list_1 = {5, 22, 34};
  s21::list<int> s21_list_2 = {5, 17, 22, 34};

  auto it = s21_list_1.begin();
  ++it;
  s21_list_1.insert(it, 17);
  auto it1 = s21_list_1.begin();
  auto it2 = s21_list_2.begin();
  while (it1 != s21_list_1.end()) {
    EXPECT_EQ(*it1, *it2);
    ++it1, ++it2;
  }
  EXPECT_EQ(s21_list_1.size(), s21_list_2.size());
}

TEST(list, Modifier_erase) {
  s21::list<int> s21_list_1 = {5, 22, 34};
  s21::list<int> s21_list_2 = {5, 17, 22, 34};

  auto it = s21_list_2.begin();
  ++it;
  s21_list_2.erase(it);
  auto it1 = s21_list_1.begin();
  auto it2 = s21_list_2.begin();
  while (it1 != s21_list_1.end()) {
    EXPECT_EQ(*it1, *it2);
    ++it1, ++it2;
  }
  EXPECT_EQ(s21_list_1.size(), s21_list_2.size());
}

TEST(list, Modifier_push_back) {
  s21::list<int> s21_list = {5, 17, 22};
  std::list<int> std_list = {5, 17, 22};
  s21_list.push_back(34);
  std_list.push_back(34);
  EXPECT_EQ(s21_list.back(), std_list.back());
  EXPECT_EQ(s21_list.size(), std_list.size());
  auto it1 = s21_list.begin();
  auto it2 = std_list.begin();
  while (it1 != s21_list.end()) {
    EXPECT_EQ(*it1, *it2);
    ++it1, ++it2;
  }
}

TEST(list, Modifier_push_front) {
  s21::list<int> s21_list = {5, 17, 22, 34};
  std::list<int> std_list = {5, 17, 22, 34};
  s21_list.push_front(0);
  std_list.push_front(0);
  EXPECT_EQ(s21_list.front(), std_list.front());
  EXPECT_EQ(s21_list.size(), std_list.size());
  auto it1 = s21_list.begin();
  auto it2 = std_list.begin();
  while (it1 != s21_list.end()) {
    EXPECT_EQ(*it1, *it2);
    ++it1, ++it2;
  }
}

TEST(list, Modifier_pop_front) {
  s21::list<int> s21_list = {0, 5, 17, 22, 34};
  std::list<int> std_list = {0, 5, 17, 22, 34};
  s21_list.pop_front();
  std_list.pop_front();
  EXPECT_EQ(s21_list.front(), std_list.front());
  EXPECT_EQ(s21_list.size(), std_list.size());
  auto it1 = s21_list.begin();
  auto it2 = std_list.begin();
  while (it1 != s21_list.end()) {
    EXPECT_EQ(*it1, *it2);
    ++it1, ++it2;
  }
}

TEST(list, Modifier_pop_back) {
  s21::list<int> s21_list = {5, 17, 22, 34};
  std::list<int> std_list = {5, 17, 22, 34};
  s21_list.pop_back();
  std_list.pop_back();
  EXPECT_EQ(s21_list.back(), std_list.back());
  EXPECT_EQ(s21_list.size(), std_list.size());
  auto it1 = s21_list.begin();
  auto it2 = std_list.begin();
  while (it1 != s21_list.end()) {
    EXPECT_EQ(*it1, *it2);
    ++it1, ++it2;
  }
}

TEST(list, Modifier_swap) {
  s21::list<char> s21_list_1 = {'f', 'i', 'r', 's', 't'};
  s21::list<char> s21_list_2 = {'s', 'e', 'c', 'o', 'n', 'd'};
  s21::list<char> s21_list_3 = {'f', 'i', 'r', 's', 't'};
  s21::list<char> s21_list_4 = {'s', 'e', 'c', 'o', 'n', 'd'};
  s21_list_1.swap(s21_list_2);
  auto it1 = s21_list_1.begin();
  auto it2 = s21_list_2.begin();
  auto it3 = s21_list_3.begin();
  auto it4 = s21_list_4.begin();
  while (it1 != s21_list_1.end()) {
    EXPECT_EQ(*it1, *it4);
    ++it1, ++it4;
  }
  while (it2 != s21_list_2.end()) {
    EXPECT_EQ(*it2, *it3);
    ++it2, ++it3;
  }
}

TEST(list, Modifier_merge) {
  s21::list<int> s21_list_1 = {5, 7, 2, 12, 67, 1};
  s21::list<int> s21_list_2 = {46, 3, -15, 0, -2, 81};
  std::list<int> std_list_1 = {5, 7, 2, 12, 67, 1};
  std::list<int> std_list_2 = {46, 3, -15, 0, -2, 81};
  s21_list_1.merge(s21_list_2);
  std_list_1.merge(std_list_2);
  auto it1 = s21_list_1.begin();
  auto it2 = std_list_1.begin();
  while (it1 != s21_list_1.end()) {
    EXPECT_EQ(*it1, *it2);
    ++it1, ++it2;
  }
  EXPECT_EQ(s21_list_1.size(), std_list_1.size());
}

TEST(list, Modifier_reverse) {
  s21::list<int> s21_list_1 = {1, 2, 3, 4, 5};
  s21::list<int> s21_list_2 = {5, 4, 3, 2, 1};
  s21_list_1.reverse();
  auto it1 = s21_list_1.begin();
  auto it2 = s21_list_2.begin();
  while (it1 != s21_list_1.end()) {
    EXPECT_EQ(*it1, *it2);
    ++it1, ++it2;
  }
  EXPECT_EQ(s21_list_1.size(), s21_list_2.size());
}

TEST(list, Modifier_unique) {
  s21::list<int> s21_list{5, 7, 1, 32, 44, 7, 67, 1, 32, 88};
  std::list<int> std_list{5, 7, 1, 32, 44, 7, 67, 1, 32, 88};
  s21_list.unique();
  std_list.unique();
  auto it1 = s21_list.begin();
  auto it2 = std_list.begin();
  while (it1 != s21_list.end()) {
    EXPECT_EQ(*it1, *it2);
    ++it1, ++it2;
  }
  EXPECT_EQ(s21_list.size(), std_list.size());
}

TEST(list, Modifier_sort) {
  s21::list<int> s21_list{5, 7, 1, 32, 44, 7, 67, 1, 32, 88};
  std::list<int> std_list{5, 7, 1, 32, 44, 7, 67, 1, 32, 88};
  s21_list.sort();
  std_list.sort();
  auto it1 = s21_list.begin();
  auto it2 = std_list.begin();
  while (it1 != s21_list.end()) {
    EXPECT_EQ(*it1, *it2);
    ++it1, ++it2;
  }
}

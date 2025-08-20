#include "test_header.hpp"

using namespace s21;
// using namespace std;

TEST(array_test, constructor_base) {
  s21::array<int, 5> arr_test;
  EXPECT_EQ(arr_test.size(), std::size_t(5));

  for (std::size_t i = 0; i < arr_test.size(); i++) EXPECT_EQ(arr_test[i], 0);
}

TEST(array_test, constructor_parameters) {
  s21::array<int, 5> arr_test = {1, 2, 3, 4, 5};
  EXPECT_EQ(arr_test.size(), std::size_t(5));

  for (int i = 0; i < 5; i++) EXPECT_EQ(arr_test[i], i + 1);
}

TEST(array_test, constructor_copy) {
  s21::array<int, 5> arr_test_1 = {1, 2, 3, 4, 5};
  s21::array<int, 5> arr_test_2(arr_test_1);

  EXPECT_EQ(arr_test_1.size(), arr_test_2.size());
  for (std::size_t i = 0; i < arr_test_1.size(); i++)
    EXPECT_EQ(arr_test_1[i], arr_test_2[i]);
}

TEST(array_test, constructor_move) {
  s21::array<int, 5> arr_test_1 = {1, 2, 3, 4, 5};
  s21::array<int, 5> arr_test_2(std::move(arr_test_1));

  EXPECT_EQ(arr_test_1.size(), arr_test_2.size());

  for (int i = 0; i < 5; i++) EXPECT_EQ(arr_test_2[i], i + 1);
}

TEST(array_test, move_assignment_operator) {
  s21::array<int, 5> arr_test_1 = {1, 2, 3, 4, 5};
  s21::array<int, 5> arr_test_2{};
  arr_test_2 = std::move(arr_test_1);

  EXPECT_EQ(arr_test_1.size(), arr_test_2.size());

  for (int i = 0; i < 5; i++)
    //   {
    EXPECT_EQ(arr_test_2[i], i + 1);
  // printf("%d %d \n", arr_test_1[i], arr_test_2[i]);
  // }
}

TEST(array_test, copy_assignment_operator) {
  s21::array<int, 5> arr_test_1 = {1, 2, 3, 4, 5};
  s21::array<int, 5> arr_test_2{};
  arr_test_2 = arr_test_1;

  EXPECT_EQ(arr_test_1.size(), arr_test_2.size());

  for (std::size_t i = 0; i < arr_test_2.size(); i++)
    EXPECT_EQ(arr_test_1[i], arr_test_2[i]);
}

TEST(array_test, access_per_index) {
  s21::array<int, 5> arr_test = {1, 2, 3, 4, 5};
  EXPECT_THROW(arr_test.at(5), std::out_of_range);

  for (int i = 0; i < 5; i++) EXPECT_EQ(arr_test.at(i), i + 1);
}

TEST(array_test, const_access_per_index) {
  const s21::array<int, 5> arr_test = {1, 2, 3, 4, 5};
  EXPECT_THROW(arr_test.at(5), std::out_of_range);

  for (int i = 0; i < 5; i++) {
    EXPECT_EQ(arr_test.at(i), i + 1);
  }
}

TEST(array_test, square_brackets_operator) {
  s21::array<int, 5> arr_test = {1, 2, 3, 4, 5};

  for (int i = 0; i < 5; i++) {
    EXPECT_EQ(arr_test[i], i + 1);
  }
}

TEST(array_test, const_square_brackets_operator) {
  const s21::array<int, 5> arr_test = {1, 2, 3, 4, 5};

  for (int i = 0; i < 5; i++) {
    EXPECT_EQ(arr_test[i], i + 1);
  }
}

TEST(array_test, front) {
  s21::array<int, 5> arr_test = {1, 2, 3, 4, 5};

  EXPECT_EQ(arr_test.front(), arr_test[0]);
}

TEST(array_test, const_front) {
  const s21::array<int, 5> arr_test = {1, 2, 3, 4, 5};

  EXPECT_EQ(arr_test.front(), arr_test[0]);
}

TEST(array_test, back) {
  s21::array<int, 5> arr_test = {1, 2, 3, 4, 5};

  EXPECT_EQ(arr_test.back(), arr_test[4]);
}

TEST(array_test, const_back) {
  const s21::array<int, 5> arr_test = {1, 2, 3, 4, 5};

  EXPECT_EQ(arr_test.back(), arr_test[4]);
}

TEST(array_test, iterator_data) {
  s21::array<int, 5> arr_test = {1, 2, 3, 4, 5};
  auto data = arr_test.data();
  for (int i = 0; i < 5; i++) {
    EXPECT_EQ(*data++, arr_test[i]);
  }
}

TEST(array_test, const_iterator_data) {
  const s21::array<int, 5> arr_test = {1, 2, 3, 4, 5};
  auto data = arr_test.data();
  for (int i = 0; i < 5; i++) {
    EXPECT_EQ(*data++, arr_test[i]);
  }
}

TEST(array_test, iterator_begin) {
  s21::array<int, 5> arr_test = {1, 2, 3, 4, 5};
  auto data = arr_test.begin();
  for (int i = 0; i < 5; i++) {
    EXPECT_EQ(*data++, arr_test[i]);
  }
}

TEST(array_test, const_iterator_begin) {
  const s21::array<int, 5> arr_test = {1, 2, 3, 4, 5};
  auto data = arr_test.begin();
  for (int i = 0; i < 5; i++) {
    EXPECT_EQ(*data++, arr_test[i]);
  }
}

TEST(array_test, const_iterator_cbegin) {
  const s21::array<int, 5> arr_test = {1, 2, 3, 4, 5};
  auto data = arr_test.cbegin();
  for (int i = 0; i < 5; i++) {
    EXPECT_EQ(*data++, arr_test[i]);
  }
}

TEST(array_test, iterator_end) {
  s21::array<int, 5> arr_test = {1, 2, 3, 4, 5};
  auto data = arr_test.end();

  for (int i = 4; i >= 0; i--) {
    EXPECT_EQ(*--data, arr_test[i]);
  }
}

TEST(array_test, const_iterator_end) {
  const s21::array<int, 5> arr_test = {1, 2, 3, 4, 5};
  auto data = arr_test.end();

  for (int i = 4; i >= 0; i--) {
    EXPECT_EQ(*--data, arr_test[i]);
  }
}

TEST(array_test, const_iterator_cend) {
  const s21::array<int, 5> arr_test = {1, 2, 3, 4, 5};
  auto data = arr_test.cend();

  for (int i = 4; i >= 0; i--) {
    EXPECT_EQ(*--data, arr_test[i]);
  }
}

TEST(array_test, empty) {
  s21::array<int, 5> arr_test = {1, 2, 3, 4, 5};

  EXPECT_FALSE(arr_test.empty());
}

TEST(array_test, size_max_size) {
  s21::array<char, 5> arr_test{};
  EXPECT_EQ(static_cast<int>(arr_test.size()), 5);

  EXPECT_EQ(static_cast<int>(arr_test.max_size()),
            static_cast<int>(std::numeric_limits<std::size_t>::max()));
}

TEST(array_test, swap) {
  s21::array<char, 3> arr = {'G', 'f', 'G'};
  s21::array<char, 3> arr1 = {'M', 'M', 'P'};
  s21::array<char, 3> expected_arr = {'M', 'M', 'P'};
  s21::array<char, 3> expected_arr1 = {'G', 'f', 'G'};

  arr.swap(arr1);
  for (int i = 0; i < 3; ++i) {
    EXPECT_EQ(arr[i], expected_arr[i]);
    EXPECT_EQ(arr1[i], expected_arr1[i]);
  }
}

TEST(array_test, fill) {
  s21::array<int, 5> arr{};

  arr.fill(211242);
  for (int i = 0; i < 5; ++i) {
    EXPECT_EQ(arr[i], 211242);
  }
}

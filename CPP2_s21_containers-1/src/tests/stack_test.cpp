#include "./test_header.hpp"

using namespace s21;

TEST(stack, base_constructor) {
  s21::stack<int> s21_stack;
  std::stack<int> std_stack;

  EXPECT_EQ(s21_stack.size(), std_stack.size());
  EXPECT_EQ(s21_stack.empty(), std_stack.empty());
}

TEST(stack, parameters_constructor) {
  s21::stack<int> s21_stack = {1, 4, 5, 9};
  std::stack<int> std_stack;
  std_stack.push(1);
  std_stack.push(4);
  std_stack.push(5);
  std_stack.push(9);

  EXPECT_EQ(s21_stack.size(), std_stack.size());

  for (int i = 0; i < 4; i++) {
    EXPECT_EQ(s21_stack.top(), std_stack.top());
    s21_stack.pop(), std_stack.pop();
  }
}

TEST(stack, copy_constructor) {
  s21::stack<int> s21_stack_1 = {1, 4, 5, 9};
  s21::stack<int> s21_stack_2 = s21_stack_1;

  EXPECT_EQ(s21_stack_1.size(), s21_stack_2.size());
  EXPECT_EQ(s21_stack_2.empty(), false);

  for (int i = 0; i < 4; i++) {
    EXPECT_EQ(s21_stack_1.top(), s21_stack_2.top());
    s21_stack_1.pop(), s21_stack_2.pop();
  }
}

TEST(stack, move_constructor) {
  s21::stack<char> stk_object_1 = {'h', 'f', 'o', 'v'};
  s21::stack<char> stk_object_2 = std::move(stk_object_1);
  s21::stack<char> stk_object_3 = {'h', 'f', 'o', 'v'};

  EXPECT_EQ(stk_object_2.size(), stk_object_3.size());
  EXPECT_EQ(stk_object_1.empty(), true);
  EXPECT_EQ(stk_object_1.size(), size_t(0));

  for (int i = 0; i < 4; i++) {
    EXPECT_EQ(stk_object_3.top(), stk_object_2.top());
    EXPECT_EQ(stk_object_3.size(), stk_object_2.size());
    stk_object_3.pop(), stk_object_2.pop();
  }
}

TEST(stack, top) {
  s21::stack<int> s21_stack = {1, 4, 5, 9};

  EXPECT_EQ(s21_stack.size(), size_t(4));
  EXPECT_EQ(s21_stack.top(), 9);
  EXPECT_EQ(s21_stack.empty(), false);
}

TEST(stack, empty) {
  s21::stack<int> s21_stack = {1, 4, 5, 9};

  for (int i = 0; i < 4; i++) {
    s21_stack.pop();
  }

  EXPECT_EQ(s21_stack.size(), size_t(0));
  EXPECT_EQ(s21_stack.empty(), true);
}

TEST(stack, push) {
  s21::stack<int> s21_stack;
  std::stack<int> std_stack;

  s21_stack.push(7);
  s21_stack.push(0);

  std_stack.push(7);
  std_stack.push(0);

  EXPECT_EQ(s21_stack.top(), std_stack.top());
  EXPECT_EQ(s21_stack.size(), std_stack.size());
  EXPECT_EQ(s21_stack.empty(), std_stack.empty());
}

TEST(stack, pop) {
  s21::stack<int> s21_stack{1, 2, 3};
  std::stack<int> std_stack;

  std_stack.push(1);
  std_stack.push(2);
  std_stack.push(3);

  s21_stack.pop();
  std_stack.pop();

  EXPECT_EQ(s21_stack.top(), std_stack.top());
  EXPECT_EQ(s21_stack.size(), std_stack.size());
  EXPECT_EQ(s21_stack.empty(), std_stack.empty());
}

TEST(stack, swap) {
  s21::stack<std::string> s21_stk_1{"ab-ra", "ka-da", "br-a"};
  s21::stack<std::string> s21_stk_2{"petrifi", "cus", "to-talus"};

  s21_stk_1.swap(s21_stk_2);

  s21::stack<std::string> s21_stk_3{"ab-ra", "ka-da", "br-a"};
  s21::stack<std::string> s21_stk_4{"petrifi", "cus", "to-talus"};

  s21_stk_3.swap(s21_stk_4);

  for (int i = 0; i < 3; i++) {
    EXPECT_EQ(s21_stk_1.top(), s21_stk_3.top());
    EXPECT_EQ(s21_stk_1.size(), s21_stk_3.size());

    EXPECT_EQ(s21_stk_2.top(), s21_stk_4.top());
    EXPECT_EQ(s21_stk_2.size(), s21_stk_4.size());

    s21_stk_1.pop(), s21_stk_3.pop(), s21_stk_2.pop(), s21_stk_4.pop();
  }
}

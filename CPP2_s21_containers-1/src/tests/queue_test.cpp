#include "./test_header.hpp"

using namespace s21;

TEST(queue, base_constructor) {
  s21::queue<int> s21_que;
  std::queue<int> std_queue;
  EXPECT_EQ(s21_que.size(), std_queue.size());
  EXPECT_EQ(s21_que.empty(), std_queue.empty());
}

TEST(queue, initializer_constructor) {
  s21::queue<int> s21_que = {2, 7, 9, 6};
  EXPECT_EQ(s21_que.size(), std::size_t(4));
  EXPECT_EQ(s21_que.front(), 2);
  EXPECT_EQ(s21_que.back(), 6);
  EXPECT_EQ(s21_que.empty(), false);
}

TEST(queue, copy_constructor) {
  s21::queue<char> que_object_1 = {'h', 'f', 'o', 'v'};
  s21::queue<char> que_object_2 = que_object_1;

  EXPECT_EQ(que_object_1.size(), que_object_2.size());

  for (auto i = 0; i < 4; i++) {
    EXPECT_EQ(que_object_1.front(), que_object_2.front());
    EXPECT_EQ(que_object_1.size(), que_object_2.size());
    que_object_1.pop(), que_object_2.pop();
  }
}

TEST(queue, move_constructor) {
  s21::queue<char> que_object_1 = {'h', 'f', 'o', 'v'};
  s21::queue<char> que_object_2 = std::move(que_object_1);
  s21::queue<char> que_object_3 = {'h', 'f', 'o', 'v'};

  EXPECT_EQ(que_object_2.size(), que_object_3.size());
  EXPECT_EQ(que_object_1.empty(), true);
  EXPECT_EQ(que_object_1.size(), std::size_t(0));
  for (int i = 0; i < 4; i++) {
    EXPECT_EQ(que_object_3.front(), que_object_2.front());
    EXPECT_EQ(que_object_3.size(), que_object_2.size());
    que_object_3.pop(), que_object_2.pop();
  }
}

TEST(queue, push) {
  s21::queue<int> s21_que;
  std::queue<int> std_que;

  s21_que.push(5);
  s21_que.push(0);

  std_que.push(5);
  std_que.push(0);

  EXPECT_EQ(s21_que.front(), std_que.front());
  EXPECT_EQ(s21_que.back(), std_que.back());
  EXPECT_EQ(s21_que.size(), std_que.size());
  EXPECT_EQ(s21_que.empty(), std_que.empty());
}

TEST(queue, pop) {
  s21::queue<int> s21_que{1, 2, 3};
  std::queue<int> std_que;
  std_que.push(1);
  std_que.push(2);
  std_que.push(3);

  s21_que.pop();
  std_que.pop();

  EXPECT_EQ(s21_que.front(), std_que.front());
  EXPECT_EQ(s21_que.back(), std_que.back());
  EXPECT_EQ(s21_que.size(), std_que.size());
  EXPECT_EQ(s21_que.empty(), std_que.empty());
}

TEST(queue, swap) {
  s21::queue<std::string> s21_que_1{"ab-ra", "ka-da", "br-a"};
  s21::queue<std::string> s21_que_2{"petrifi", "cus", "to-talus"};
  s21_que_1.swap(s21_que_2);

  s21::queue<std::string> std_que_3{"ab-ra", "ka-da", "br-a"};
  s21::queue<std::string> std_que_4{"petrifi", "cus", "to-talus"};
  std_que_3.swap(std_que_4);

  for (int i = 0; i < 3; i++) {
    EXPECT_EQ(s21_que_1.front(), std_que_3.front());
    EXPECT_EQ(s21_que_1.size(), std_que_3.size());

    EXPECT_EQ(s21_que_2.front(), std_que_4.front());
    EXPECT_EQ(s21_que_2.size(), std_que_4.size());

    s21_que_1.pop(), std_que_3.pop(), s21_que_2.pop(), std_que_4.pop();
  }
}

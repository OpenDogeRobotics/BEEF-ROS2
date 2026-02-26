#include <gtest/gtest.h>

TEST(chapter09_testing_debugging, simple_math) {
  ASSERT_EQ(2 + 2, 4);
}

int main(int argc, char **argv) {
  testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
} 
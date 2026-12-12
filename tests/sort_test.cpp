#include "sort.hpp"

#include <gtest/gtest.h>
#include <algorithm>
#include <functional>
#include <memory>
#include <string>
#include <vector>

TEST(Sort, EmptyAndSingle) {
    ::sort<int>(nullptr, nullptr, std::less<int>());
    int a[] = {7};
    ::sort(a, a, std::less<int>());
    EXPECT_EQ(a[0], 7);
    ::sort(a, a + 1, std::less<int>());
    EXPECT_EQ(a[0], 7);
}

TEST(Sort, PartOfArray) {
    int a[] = {9, 3, -1, 0};
    ::sort(a + 1, a + 3, std::less<int>());
    EXPECT_EQ(a[0], 9);
    EXPECT_EQ(a[1], -1);
    EXPECT_EQ(a[2], 3);
    EXPECT_EQ(a[3], 0);
}

TEST(Sort, RepeatedValues) {
    for (int size : {63, 64, 65, 100, 10000}) {
        std::vector<int> a(size);
        for (int i = 0; i < size; ++i) {
            a[i] = i * 17 % 31 - 15;
        }
        auto expected = a;
        std::sort(expected.begin(), expected.end());
        ::sort(a.data(), a.data() + size, [](int x, int y) { return x < y; });
        EXPECT_EQ(a, expected);
    }
}

TEST(Sort, EqualValues) {
    std::vector<int> a(1000, 5);
    ::sort(a.data(), a.data() + a.size(), std::less<int>());
    EXPECT_EQ(a, std::vector<int>(1000, 5));
}

TEST(Sort, SortedAndReversed) {
    int a[100];
    for (int i = 0; i < 100; ++i) {
        a[i] = i;
    }
    ::sort(a, a + 100, std::less<int>());
    for (int i = 0; i < 100; ++i) {
        EXPECT_EQ(a[i], i);
    }
    ::sort(a, a + 100, std::greater<int>());
    for (int i = 0; i < 100; ++i) {
        EXPECT_EQ(a[i], 99 - i);
    }
}

TEST(Sort, StringsByLength) {
    std::vector<std::string> a = {"cat", "", "a", "code", "it"};
    ::sort(a.data(), a.data() + a.size(), [](const std::string& x, const std::string& y) {
        return x.size() < y.size();
    });
    EXPECT_EQ(a, (std::vector<std::string>{"", "a", "it", "cat", "code"}));
}

TEST(Sort, MoveOnly) {
    std::unique_ptr<int> a[100];
    for (int i = 0; i < 100; ++i) {
        a[i] = std::make_unique<int>(99 - i);
    }
    ::sort(a, a + 100, [](const auto& x, const auto& y) { return *x < *y; });
    for (int i = 0; i < 100; ++i) {
        ASSERT_NE(a[i], nullptr);
        EXPECT_EQ(*a[i], i);
    }
}

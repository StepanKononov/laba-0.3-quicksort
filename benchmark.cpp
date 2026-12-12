#include "sort.hpp"

#include <algorithm>
#include <chrono>
#include <functional>
#include <iostream>
#include <map>
#include <random>
#include <vector>

int main() {
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> number(0, 1000000);
    std::vector<int> data(200000);
    std::vector<int> limits = {2, 8, 16, 24, 32, 40, 48, 56, 64, 80, 96, 128, 160};
    std::map<int, std::vector<double>> times;
    std::less<int> less;

    for (int run = 0; run <= 41; ++run) {
        for (int& x : data) {
            x = number(generator);
        }
        auto expected = data;
        std::sort(expected.begin(), expected.end());
        std::shuffle(limits.begin(), limits.end(), generator);

        for (int limit : limits) {
            auto a = data;
            auto start = std::chrono::steady_clock::now();
            quickSort(a.data(), a.data() + a.size(), less, limit);
            auto finish = std::chrono::steady_clock::now();

            if (a != expected) {
                std::cerr << "Ошибка сортировки\n";
                return 1;
            }
            if (run > 0) {
                std::chrono::duration<double, std::milli> elapsed = finish - start;
                times[limit].push_back(elapsed.count());
            }
        }
    }

    std::cout << "limit median_ms q1_ms q3_ms\n";
    for (auto& [limit, t] : times) {
        std::sort(t.begin(), t.end());
        auto q = t.size() / 4;
        std::cout << limit << ' ' << t[2 * q] << ' ' << t[q] << ' ' << t[3 * q] << '\n';
    }
}

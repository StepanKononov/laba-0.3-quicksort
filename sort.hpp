#pragma once

#include <memory>
#include <utility>

template <typename T, typename Compare>
void insertionSort(T* first, T* last, Compare& comp) {
    if (first == last) {
        return;
    }
    for (T* i = first + 1; i < last; ++i) {
        T value = std::move(*i);
        T* j = i;
        while (j > first && comp(value, *(j - 1))) {
            *j = std::move(*(j - 1));
            --j;
        }
        *j = std::move(value);
    }
}

template <typename T, typename Compare>
T* partitionRange(T* first, T* last, Compare& comp) {
    T* middle = first + (last - first) / 2;
    T* pivot = last - 1;
    if (comp(*middle, *first)) {
        std::swap(*middle, *first);
    }
    if (comp(*pivot, *first)) {
        std::swap(*pivot, *first);
    }
    if (comp(*middle, *pivot)) {
        std::swap(*middle, *pivot);
    }

    T* left = first + 1;
    T* right = pivot - 1;
    while (true) {
        while (comp(*left, *pivot)) {
            ++left;
        }
        while (comp(*pivot, *right)) {
            --right;
        }
        if (left >= right) {
            break;
        }
        std::swap(*left, *right);
        ++left;
        --right;
    }
    std::swap(*left, *pivot);
    return left;
}

template <typename T, typename Compare>
void quickSort(T* first, T* last, Compare& comp, int limit) {
    while (last - first > limit) {
        T* pivot = partitionRange(first, last, comp);
        if (pivot - first < last - (pivot + 1)) {
            quickSort(first, pivot, comp, limit);
            first = pivot + 1;
        } else {
            quickSort(pivot + 1, last, comp, limit);
            last = pivot;
        }
    }
    insertionSort(first, last, comp);
}

template <typename T, typename Compare>
void sort(T* first, T* last, Compare comp) {
    if (first != last) {
        quickSort(first, last, comp, 64);
    }
}

template <typename T>
class Array;

template <typename T, typename Compare>
void sort(Array<T>& a, Compare comp) {
    if (a.size() > 1) {
        T* first = std::addressof(a[0]);
        ::sort(first, first + a.size(), comp);
    }
}

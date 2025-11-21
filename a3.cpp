#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <cmath>
#include <functional>


void InsertionSort(std::vector<int>& arr, int l, int r) {
    if (l >= r) {
        return;
    }
    for (int i = l + 1; i <= r; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= l && arr[j] > key) {
            arr[j + 1] = arr[j];
            j -= 1;
        }
        arr[j + 1] = key;
    }
}

void heapify(std::vector<int>& arr, int l, int r, int i) {
    int root = i;
    int left = 2 * (i - l) + 1 + l;
    int right = 2 * (i - l) + 2 + l;

    if (left <= r && arr[left] > arr[root]) {
        root = left;
    }
    if (right <= r && arr[right] > arr[root]) {
        root = right;
    }

    if (root != i) {
        std::swap(arr[i], arr[root]);
        heapify(arr, l, r, root);
    }
}

void buildMaxHeap(std::vector<int>& arr, int l, int r) {
    for (int i = (l + r) / 2; i >= l; --i) {
        heapify(arr, l, r, i);
    }
}

void HeapSort(std::vector<int>& arr, int l, int r) {
    if (l >= r) {
        return;
    }
    buildMaxHeap(arr, l, r);
    for (int i = r; i > l; --i) {
        std::swap(arr[l], arr[i]);
        heapify(arr, l, i - 1, l);
    }
}

std::mt19937 rng(123456);
int pivot(std::vector<int>& arr, int l, int r) {
    std::uniform_int_distribution<int> dist(l, r);
    int indx = dist(rng);
    std::swap(arr[indx], arr[r]);
    int pivot = arr[r];

    int i = l - 1;
    for (int j = l; j < r; ++j) {
        if (arr[j] <= pivot) {
            ++i;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[r]);
    return i + 1;
}

void IntroSort(std::vector<int>& arr, int l, int r, int rec_limit, int naiveSize) {
    while (l < r) {
        int n = r - l + 1;
        if (n < naiveSize) {
            InsertionSort(arr, l, r);
            return;
        }

        if (rec_limit == 0) {
            HeapSort(arr, l, r);
            return;
        }

        --rec_limit;
        int p = pivot(arr, l, r);

        if (p - 1 - l < r - (p + 1)) {
            IntroSort(arr, l, p - 1, rec_limit, naiveSize);
            l = p + 1;
        } else {
            IntroSort(arr, p + 1, r, rec_limit, naiveSize);
            r = p - 1;
        }
    }
}

void QuickSort(std::vector<int>& arr, int l, int r) {
    if (l >= r) {
        return;
    }
    int p = pivot(arr, l, r);
    QuickSort(arr, l, p - 1);
    QuickSort(arr, p + 1, r);
}


class ArrayGenerator {
public:
    ArrayGenerator(size_t maxN, int minVal, int maxVal, unsigned seed) : maxN(maxN) {
    std::mt19937 gen(seed);
    std::uniform_int_distribution<int> dist(minVal, maxVal);

    baseRandom.resize(maxN);
    for (size_t i = 0; i < maxN; ++i) {
        baseRandom[i] = dist(gen);
    }

    baseReversed = baseRandom;
    std::sort(baseReversed.begin(), baseReversed.end(), std::greater<int>());

    baseAlmostSorted = baseRandom;
    std::sort(baseAlmostSorted.begin(), baseAlmostSorted.end());

    size_t swaps = maxN / 50;
    if (swaps == 0 && maxN > 1) {
        swaps = 1;
    }

    std::uniform_int_distribution<size_t> indx_dist(0, maxN - 1);
    for (size_t s = 0; s < swaps; ++s) {
        size_t i = indx_dist(gen);
        size_t j = indx_dist(gen);
        std::swap(baseAlmostSorted[i], baseAlmostSorted[j]);
    }
}

    std::vector<int> generateRandom(size_t n) const {
        if (n > maxN) {
            n = maxN;
        }
        return std::vector<int>(baseRandom.begin(), baseRandom.begin() + n);
    }

    std::vector<int> generateReversed(size_t n) const {
        if (n > maxN) {
            n = maxN;
        }
        return std::vector<int>(baseReversed.begin(), baseReversed.begin() + n);
    }

    std::vector<int> generateAlmostSorted(size_t n) const {
        if (n > maxN) {
            n = maxN;
        }
        return std::vector<int>(baseAlmostSorted.begin(), baseAlmostSorted.begin() + n);
    }

private:
    size_t maxN;
    std::vector<int> baseRandom;
    std::vector<int> baseReversed;
    std::vector<int> baseAlmostSorted;
};

class SortTester {
public:
    explicit SortTester(int repeats) : repeats(repeats) {}

    long long measureAverage(const std::vector<int>& arr, const std::function<void(std::vector<int>&)>& sortFunc) const {
        long long sum = 0;
        for (int i = 0; i < repeats; ++i) {
            std::vector<int> copy = arr; 
            auto start = std::chrono::high_resolution_clock::now();
            sortFunc(copy);
            auto elapsed = std::chrono::high_resolution_clock::now() - start;
            sum += std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count();
        }
        return sum / repeats;
    }

private:
    int repeats;
};


int main() {
    const size_t MAX_N = 100000;
    ArrayGenerator gen(MAX_N, 0, 6000, 52);
    SortTester test(5);
    
    for (size_t n = 500; n <= MAX_N; n += 100) {
        int rec_limit = 2 * (int)log2(n);
        int naiveSize = 16;

        auto arrRand = gen.generateRandom(n);
        long long avgTime = test.measureAverage(arrRand, [=](std::vector<int>& arr) {
                IntroSort(arr, 0, n - 1, rec_limit, naiveSize);
            }
        );
        std::cout << "introsort random " << n << " " << avgTime << "\n";

        avgTime = test.measureAverage(arrRand, [=](std::vector<int>& arr) {
                QuickSort(arr, 0, n - 1);
            }
        );
        std::cout << "quicksort random " << n << " " << avgTime << "\n";



        auto arrRev = gen.generateReversed(n);
        avgTime = test.measureAverage(arrRev, [=](std::vector<int>& arr) {
                IntroSort(arr, 0, n - 1, rec_limit, naiveSize);
            }
        );
        std::cout << "introsort reversed " << n << " " << avgTime << "\n";

        avgTime = test.measureAverage(arrRev, [=](std::vector<int>& arr) {
                QuickSort(arr, 0, n - 1);
            }
        );
        std::cout << "quicksort reversed " << n << " " << avgTime << "\n";



        auto arrAlmSorted = gen.generateAlmostSorted(n);
        avgTime = test.measureAverage(arrAlmSorted, [=](std::vector<int>& arr) {
                IntroSort(arr, 0, n - 1, rec_limit, naiveSize);
            }
        );
        std::cout << "introsort almost-sorted " << n << " " << avgTime << "\n";

        avgTime = test.measureAverage(arrAlmSorted, [=](std::vector<int>& arr) {
                QuickSort(arr, 0, n - 1);
            }
        );
        std::cout << "quicksort almost-sorted " << n << " " << avgTime << "\n";


    }
}


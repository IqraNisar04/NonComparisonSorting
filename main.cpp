#include <iostream>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <cmath>
#include <string>

using namespace std;
using namespace std::chrono;

// --- Utility Functions for Array Management ---
int findMax(int arr[], int n) {
    if (n == 0) return 0;
    int maxVal = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > maxVal) maxVal = arr[i];
    }
    return maxVal;
}

int findMin(int arr[], int n) {
    if (n == 0) return 0;
    int minVal = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] < minVal) minVal = arr[i];
    }
    return minVal;
}

void copyArray(int source[], int dest[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = source[i];
    }
}

// --- 1. Counting Sort (Non-Stable)
void countingSortNonStable(int arr[], int n) {
    if (n <= 1) return;

    int maxVal = findMax(arr, n);
    int k = maxVal + 1;

    int* count = new int[k]{0};

    for (int i = 0; i < n; i++) {
        count[arr[i]]++;
    }

    int index = 0;
    for (int i = 0; i < k; i++) {
        while (count[i] > 0) {
            arr[index] = i;
            index++;
            count[i]--;
        }
    }

    delete[] count;
}

// --- 2. Counting Sort (Stable)
void countingSortStable(int arr[], int n) {
    if (n <= 1) return;

    int maxVal = findMax(arr, n);
    int k = maxVal + 1;

    int* count = new int[k]{0};
    for (int i = 0; i < n; i++) {
        count[arr[i]]++;
    }

    // Convert count[] to prefix sum (gives final position)
    for (int i = 1; i < k; i++) {
        count[i] += count[i - 1];
    }

    int* output = new int[n];

    // Fill output (right to left for stability)
    for (int i = n - 1; i >= 0; i--) {
        int num = arr[i];
        int pos = count[num] - 1;
        output[pos] = num;
        count[num]--;
    }

    copyArray(output, arr, n);

    delete[] count;
    delete[] output;
}

// --- 3. LSD Radix Sort (Helper Function for ONE digit)
void countingSortByDigit(int arr[], int n, int place) {
    int count_size = 10;
    int* count = new int[count_size]{0};
    int* output = new int[n];

    for (int i = 0; i < n; i++) {
        int digit = (arr[i] / place) % 10;
        count[digit]++;
    }

    for (int i = 1; i < count_size; i++) {
        count[i] += count[i - 1];
    }

    for (int i = n - 1; i >= 0; i--) {
        int digit = (arr[i] / place) % 10;
        int pos = count[digit] - 1;
        output[pos] = arr[i];
        count[digit]--;
    }

    copyArray(output, arr, n);

    delete[] count;
    delete[] output;
}

// Main LSD Radix Sort
void radixSortLSD(int arr[], int n) {
    if (n <= 1) return;

    int maxVal = findMax(arr, n);

    // Apply counting sort for each digit place (1, 10, 100, etc.)
    for (int place = 1; maxVal / place > 0; place *= 10) {
        countingSortByDigit(arr, n, place);
    }
}

// --- 4. Bucket Sort (Using dynamic arrays for buckets)
// Struct to simulate a dynamic list/vector
struct Bucket {
    int* data;
    int size;
    int capacity;
};

void initBucket(Bucket& b, int cap) {
    b.capacity = cap;
    b.size = 0;
    b.data = new int[cap];
}

void insertToBucket(Bucket& b, int value) {
    if (b.size < b.capacity) {
        b.data[b.size++] = value;
    } 
    // Simplified: Does not handle overflow (b.size == b.capacity)
}

void bucketSort(int arr[], int n) {
    if (n <= 1) return;

    int maxVal = findMax(arr, n);
    
    // Create buckets (dynamic array of Bucket structs)
    Bucket* buckets = new Bucket[n];
    for (int i = 0; i < n; i++) {
        initBucket(buckets[i], n); 
    }

    // Put elements in buckets
    for (int i = 0; i < n; i++) {
        int bucketIndex = (arr[i] * n) / (maxVal + 1);
        insertToBucket(buckets[bucketIndex], arr[i]);
    }

    // Sort each bucket (using simple Bubble Sort)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < buckets[i].size - 1; j++) {
            for (int k = 0; k < buckets[i].size - j - 1; k++) {
                if (buckets[i].data[k] > buckets[i].data[k + 1]) {
                    swap(buckets[i].data[k], buckets[i].data[k + 1]);
                }
            }
        }
    }

    // Join buckets and clean up memory
    int index = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < buckets[i].size; j++) {
            arr[index++] = buckets[i].data[j];
        }
        delete[] buckets[i].data;
    }
    delete[] buckets;
}


// --- 5. Pigeonhole Sort
void pigeonholeSort(int arr[], int n) {
    if (n <= 1) return;

    int minVal = findMin(arr, n);
    int maxVal = findMax(arr, n);
    int range = maxVal - minVal + 1;

    int* holes = new int[range]{0};

    for (int i = 0; i < n; i++) {
        holes[arr[i] - minVal]++;
    }

    int index = 0;
    for (int i = 0; i < range; i++) {
        while (holes[i] > 0) {
            arr[index++] = i + minVal;
            holes[i]--;
        }
    }

    delete[] holes;
}


// --- Main Experimentation Framework ---

int* generateRandomArray(int size, int max_val) {
    int* arr = new int[size];
    for (int i = 0; i < size; ++i) {
        arr[i] = rand() % (max_val + 1);
    }
    return arr;
}

long long measureTime(int arr[], int n, void (*sortFunc)(int[], int)) {
    auto start = high_resolution_clock::now();
    sortFunc(arr, n);
    auto stop = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(stop - start);
    return duration.count();
}

void runExperiment(const string& sortName, void (*sortFunc)(int[], int), int n, int k) {
    int* originalData = generateRandomArray(n, k);
    
    // Create a copy to sort
    int* dataCopy = new int[n];
    copyArray(originalData, dataCopy, n);
    
    long long time = measureTime(dataCopy, n, sortFunc);
    
    // Check if sorted
    bool is_sorted = (is_sorted_until(dataCopy, dataCopy + n) == dataCopy + n);
    
    cout << sortName 
              << ": Time: " << time << " ms"
              << (is_sorted ? "" : " (ERROR: Not Sorted!)")
              << endl;

    delete[] originalData;
    delete[] dataCopy;
}


int main() {
    srand(time(0));
    
    int n = 1000;
    int k = 999;
    
    cout << "--- CS250 Assignment 3 Experiments (Using Arrays) ---\n";
    cout << "Array Size (n): " << n << ", Max Value (k): " << k << "\n";
    cout << "Test Case: Random Input\n";
    
    runExperiment("1. Counting Sort (Non-Stable)", countingSortNonStable, n, k);
    runExperiment("2. Counting Sort (Stable)", countingSortStable, n, k);
    runExperiment("3. LSD Radix Sort", radixSortLSD, n, k);
    runExperiment("4. Bucket Sort", bucketSort, n, k);
    runExperiment("5. Pigeonhole Sort", pigeonholeSort, n, k);
    
    cout << "\n*NOTE: For a complete analysis, you must add tests for 'Sorted Input' and 'Duplicate-heavy Input'.\n";

    return 0;
}
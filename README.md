# NonComparisonSorting
Implementation and analysis of non-comparison sorting algorithms (Counting Sort, Radix Sort, etc.)

#  Non-Comparison Sorting Algorithms (C++ Arrays)

This repository contains the C++ implementation and experimental framework for CS250: Data Structures and Algorithms - Assignment 3. The focus is on non-comparison sorting techniques, and all implementations rely strictly on **dynamic arrays** (`new int[]`) instead of `std::vector`.

## 1. Group Information
* **Student 1 Name:** [Your Name]
* **Student 2 Name:** [Partner's Name]

## 2. Implemented Algorithms
The project implements the four required algorithms plus two additional chosen algorithms:

1.  [cite_start]**Counting Sort** (Non-Stable) [cite: 5, 10]
2.  [cite_start]**Counting Sort** (Stable) [cite: 5, 50]
3.  [cite_start]**LSD Radix Sort** [cite: 6, 98] (Relies on Stable Counting Sort helper)
4.  [cite_start]**Bucket Sort** [cite: 7, 160]
5.  [cite_start]**Pigeonhole Sort** [cite: 7, 211]

## 3. How to Compile and Run

The project is contained within a single source file, `main.cpp`, which includes all algorithm logic and the experiment runner.

### A. Requirements
* A C++ compiler (like g++ or clang++) that supports C++11 or above.
* Standard C++ Library.

### B. Compilation Instructions
1.  **Open your terminal** or command prompt.
2.  Navigate to the directory where you saved `main.cpp`.
3.  Compile the source file into an executable named `sorting`:
    ```bash
    g++ main.cpp -o sorting
    ```

### C. Execution Instructions
1.  Run the compiled executable:
    ```bash
    ./sorting
    ```
2.  The program will execute the defined experiments (currently running tests on **Random Input** of size $n=1000$ and max value $k=999$) and print the measured time (in milliseconds) for each algorithm.

## 4. File Structure
* `main.cpp`: Contains the complete source code for all five sorting functions and the time measurement framework.
* `README.md`: This file.
* `report.pdf`: The final report containing explanations, detailed analysis, and comparison results (to be uploaded separately).

---
*Note: To perform the full analysis, you must modify the `main()` function in `main.cpp` to include test cases for Sorted Input and Duplicate-heavy Input.*

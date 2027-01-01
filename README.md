# Data Structures and Algorithms

A collection of C++ programming exercises, implementations, and practical assignments completed as part of the **Data Structures and Algorithms (DSA) Lab**.

This repository covers fundamental and advanced data structures, searching and sorting techniques, recursion, and graph algorithms through practical problem-solving exercises.

## Topics Covered

### 1. Programming Fundamentals and Arrays
- Student grading system.
- Finding minimum and maximum values using functions.
- Histogram generation.
- Two-dimensional array operations.
- Pointers and structures.
- Basic data manipulation.

### 2. Recursion and Searching
- Recursive sum and power calculations.
- Fibonacci sequence using recursion.
- Linear search.
- Binary search.
- Comparison counting and algorithm analysis.

### 3. Linked Lists
- Singly linked list operations.
- Counting nodes.
- Swapping nodes through pointer manipulation.
- Recursive linked-list traversal.
- Circular doubly linked lists.
- Stack-based garage simulation.

### 4. Sorting Algorithms
- Bubble Sort.
- Selection Sort.
- Insertion Sort.
- Optimized Bubble Sort.
- Quick Sort using Hoare partitioning.
- Quick Sort using Lomuto partitioning.
- Merge Sort.
- Sorting algorithm comparison analysis.

### 5. Queues and Deques
- Circular queue implementation.
- Printer job simulation.
- Priority queue for patient management.
- Deque operations.
- Palindrome checking using a deque.
- Implementing stack and queue behavior using a deque.

### 6. Stack Operations
- Implementing two stacks in one array.
- Tower of Hanoi using recursion.
- Stack-based operations.
- Decimal-to-binary conversion.
- Min Stack implementation.

### 7. Trees and Binary Search Trees
- Binary Search Tree implementation.
- Tree searching and traversal.
- Level-order traversal.
- Tree-based application scenarios.
- Binary Search Tree and AVL tree comparison.

### 8. Heaps and Priority Queues
- Max-Heap implementation.
- Min-Heap implementation.
- Heap insertion and deletion.
- Heap Sort.
- Hospital emergency queue simulation.
- Heap construction and performance comparison.

### 9. Graph Algorithms
- Finding the center of a star graph.
- Finding the town judge.
- Number of provinces.
- Checking whether a graph is bipartite.
- Course Schedule problem.
- Breadth-First Search (BFS).
- Depth-First Search (DFS).

## Repository Structure

```text
DATA-STRUCTURE-AND-ALGORITHMS/
│
├── AI_100_Lab1.cpp
├── AI_100_Lab2.cpp
├── AI_100_Lab3.cpp
├── AI_100_Lab4.cpp
├── AI_100_Lab5.cpp
├── AI_100_Lab6.cpp
├── AI_100_Lab7.cpp
├── AI_100_Lab8.cpp
├── AI_100_Lab10.cpp
├── AI_100_Lab11.cpp
├── AI_100_Lab12.cpp
│
├── .cpp_oel.zip
│
└── README.md
```

Each lab file contains multiple tasks related to its respective topic. Lab 9 is not included as a standalone source file in the current repository.

## Technologies Used

- **Language:** C++
- **Compiler:** GCC / G++
- **Development Environment:** Visual Studio Code
- **Core Concepts:** Pointers, Arrays, Structures, Classes, Recursion, Dynamic Memory, and Object-Oriented Programming.

## Getting Started

### Prerequisites

Install a C++ compiler such as GCC or MinGW and ensure it is available in your system PATH.

### Clone the Repository

```bash
git clone https://github.com/your-username/DATA-STRUCTURE-AND-ALGORITHMS.git
```

Navigate into the project directory:

```bash
cd DATA-STRUCTURE-AND-ALGORITHMS
```

### Compile and Run

For example, to compile and execute Lab 3:

```bash
g++ AI_100_Lab3.cpp -o lab3
```

**Windows:**

```bash
lab3.exe
```

**Linux / macOS:**

```bash
./lab3
```

Replace `AI_100_Lab3.cpp` with the desired source file to run another lab.

## Running Individual Tasks

Most lab files contain multiple independent tasks. A selected task is activated through its function call inside `main()`.

To execute another task:

1. Open the required `.cpp` file.
2. Locate the `main()` function.
3. Comment out the currently active task.
4. Uncomment the function call for the task you want to execute.
5. Compile and run the program again.

For example:

```cpp
int main() {
    task1();
    // task2();
    // task3();

    return 0;
}
```

## Learning Objectives

The primary objectives of these laboratory exercises are:

- Understand how different data structures work.
- Implement algorithms using C++.
- Develop problem-solving and logical thinking skills.
- Understand searching and sorting complexity.
- Practice pointers and dynamic memory management.
- Compare algorithm performance.
- Apply data structures to practical problem-solving scenarios.

## Academic Information

**Course:** Data Structures and Algorithms Lab  
**Program:** BS Artificial Intelligence  
**Institution:** Pak-Austria Fachhochschule, Institute of Applied Sciences and Technology (PAF-IAST)

## Purpose

This repository serves as an academic collection of DSA laboratory exercises, documenting practical implementations and strengthening the understanding of fundamental computer science concepts through C++ programming.


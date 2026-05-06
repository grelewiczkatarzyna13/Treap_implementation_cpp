# Treap Data Structure in C++ 

This repository contains a C++ implementation of a **Treap** (a randomized binary search tree). It was developed as a university project for the *Algorithms and Data Structures* course.

A Treap combines the properties of a Binary Search Tree (BST) and a Heap. By assigning a random priority to each node, it guarantees that the tree remains relatively balanced, resulting in expected $O(\log n)$ time complexity for basic operations.

## Features
- **Insert:** Adding new elements while maintaining BST and Heap properties.
- **Delete:** Removing elements efficiently.
- **Search:** Finding specific keys.
- **Split & Merge:** Advanced operations to divide or join treaps.

## Technologies & Concepts
- **Language:** C++ 
- **Concepts:** Object-Oriented Programming (OOP), Randomized Algorithms, Pointers, and Memory Management.

## How to run

To compile and run this program, use the following commands in your terminal:

1. Compile the source code:
   ```bash
   g++ main.cpp -o treap.exe
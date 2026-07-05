# Library Management System (Pure C++)

A high-performance, console-based Library Management System written in standard C++. This project demonstrates core Object-Oriented Programming (OOP) architectures and raw data handling mechanics by avoiding modern STL containers (like vectors or maps) and external formatting libraries (`iomanip`). 

Instead, it relies entirely on primitive array buffers, custom manual whitespace formatting, and strict binary file streaming for persistent storage.

## Features

* **CRUD Operations:** Create, search, and catalog book logs with unique identifiers.
* **Persistent Storage:** Reads and writes entire objects directly to a binary database (`library_data.dat`) using raw `fstream` byte transfers.
* **Custom Formatting:** Implements an algorithmic layout engine to dynamically calculate string padding for aligned database viewing without `<iomanip>`.
* **State Management:** Simulates borrowing logistics by processing real-time book issues and returns with dynamic validation.
* **Zero Overhead:** Built purely on fixed arrays, ensuring high speed and zero dynamic allocation memory leaks.

## System Architecture

The application is engineered around two highly cohesive classes:
* **`Book`**: Capsule handling structural attributes (ID, Title, Author, Status) and algorithmic character cell printing.
* **`Library`**: Controller tracking data structures, validating structural duplicates, handling terminal multi-word IO string streams, and committing data to disk.

## Getting Started

### Prerequisites
* A standard C++ compiler (GCC/G++, Clang, or MSVC) supporting **C++11** or higher.

### Compilation
Compile the standalone source file via terminal or command prompt:
```bash
g++ -O3 main.cpp -o library_system
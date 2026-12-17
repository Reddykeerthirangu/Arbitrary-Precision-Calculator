# Arbitrary-Precision-Calculator

## 📌 Overview

The **Arbitrary Precision Calculator (APC)** is a command-line calculator developed using the C programming language. It performs arithmetic operations on very large integers that exceed the storage limits of standard C data types such as `int` and `long long`.

The project uses a **Doubly Linked List** to store and process each digit of a number, allowing calculations on integers of arbitrary length.

## ✨ Features

- Supports large integer calculations.
- Uses a Doubly Linked List to store individual digits.
- Performs basic arithmetic operations:
  - Addition (`+`)
  - Subtraction (`-`)
  - Multiplication (`x`)
  - Division (`/`)
- Handles positive and negative numbers.
- Supports numbers larger than standard integer data types.
- Dynamic memory allocation for linked list nodes.

## 🛠️ Technologies Used

- **Programming Language:** C
- **Data Structure:** Doubly Linked List
- **Memory Management:** Dynamic Memory Allocation
- **Compiler:** GCC

## 📂 Project Structure

```text
APC/
│
├── main.c
├── validation.c
├── digit_to_list.c
├── insert_first.c
├── insert_last.c
├── addition.c
├── subtraction.c
├── multiplication.c
├── division.c
├── list_compare.c
├── print_list.c
├── delete_list.c
│
├── operations.h
└── README.md
```



## ⚙️ How It Works

1. The input numbers are validated.
2. Each digit is converted into a node in a Doubly Linked List.
3. Arithmetic operations are performed using linked list traversal.
4. The result is stored in another Doubly Linked List.
5. The final result is displayed on the console.
6. Dynamically allocated memory is released after execution.

## 🚀 Compilation


Compile the project:

using makefile
command: make

Run the executable:

```bash
./apc
```

## 💻 Usage

Provide two large integers and an arithmetic operator as command-line arguments.

**Syntax:**

```bash
./apc number1 operator number2
```

**Examples:**

Addition:
```bash
./apc 12345678901234567890 + 98765432109876543210
```

Subtraction:
```bash
./apc 98765432109876543210 - 12345678901234567890
```

Multiplication:
```bash
./apc 12345678901234567890 x 123456789
```

Division:
```bash
./apc 10000000000000000000 / 5
```

## 📚 Concepts Learned

- Doubly Linked Lists
- Dynamic Memory Allocation
- Pointers and Pointer Manipulation
- Command-Line Arguments (`argc` and `argv`)
- Modular Programming in C
- Arithmetic Algorithms
- Memory Management

## 🎯 Objective

The main objective of this project is to understand how large-number arithmetic can be implemented without depending on built-in integer data types, while strengthening problem-solving skills and understanding of linked list data structures.

## 👨‍💻 Author

**RANGU REDDY KEERTHI**


⭐ If you find this project useful, consider giving this repository a star!

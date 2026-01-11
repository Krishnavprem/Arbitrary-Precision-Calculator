# Arbitrary-Precision-Calculator
An Arbitrary Precision Calculator implemented in C that performs addition, subtraction, multiplication, and division on integers of unlimited size using a doubly linked list representation.

📌 **Overview**

This project overcomes the limitations of built-in data types (int, long, etc.) by representing numbers as linked lists of digits, allowing arithmetic operations on very large integers.

Each digit is stored in a node of a doubly linked list, enabling efficient traversal from both ends.
All arithmetic operations are implemented by replicating manual mathematical procedures (carry, borrow, comparison, sign handling) at the digit level.

✨ **Features**

Supports arbitrarily large integers

Operations implemented:

➕ Addition

➖ Subtraction

✖️ Multiplication

➗ Division

Handles positive and negative numbers

Digit-by-digit computation using linked lists

No use of built-in big integer libraries

Modular and well-structured C code

🛠️ **Technical Details**

Language: C

Data Structure: Doubly Linked List

Core Concepts Used:

Dynamic memory allocation

Linked list manipulation

Manual arithmetic logic (carry / borrow)

String-to-number conversion

Comparison of large numbers

Modular programming

Each operand is converted from a string into a linked list, where:

Each node stores a single digit

Head represents the most significant digit

Tail represents the least significant digit

📂 **Project Structure**
APC/
├── main.c         # Argument parsing and operation control
├── helper.c       # Utility functions (compare, sign, zero handling)
├── operations.c  # Arithmetic operations implementation
├── main.h        # Structure definitions & function prototypes
└── a.out         # Compiled executable

▶️ **Build & Run**
Compile
gcc *.c -o apc

Run
./apc <operand1> <operator> <operand2>

Examples
./apc 123456789123456789 + 987654321987654321
./apc -999999999999 * 123456789
./apc 1000000000000 / 25

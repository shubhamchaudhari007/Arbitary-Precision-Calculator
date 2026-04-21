# 🔢 APC – Arbitrary Precision Calculator (C Project)

## 🚀 Overview

The Arbitrary Precision Calculator (APC) is a command-line application developed in **C** that performs arithmetic operations on **very large numbers** beyond the limits of standard data types.

The program uses a **Doubly Linked List** to store each digit of a number, enabling precise calculations for numbers of any length.

---

## 🎯 Features

### 🔍 Arithmetic Operations

* Addition of large numbers  
* Subtraction with borrow handling  
* Multiplication using digit-by-digit method  
* Division using long division logic  
* Modulus operation (Calculator-style behavior)  

### ⚙️ Functional Capabilities

* Handles positive and negative numbers  
* Supports mixed sign operations  
* Removes leading zeros automatically  
* Accepts input via command-line arguments  
* Works for numbers of arbitrary size  

---

## 🧠 Concepts Used

* Doubly Linked List  
* Dynamic Memory Allocation  
* Manual Arithmetic Simulation  
* String to Integer Conversion  
* Command-Line Argument Processing  
* Modular Programming  

---

## ⚙️ Technologies Used

* Language: C  
* Platform: Linux  
* Compiler: GCC  

---

## 🏗️ Project Structure

```
APC/
│── main.c
│── Info.h
│── addition.c
│── subtraction.c
│── multiplication.c
│── division.c
│── modulus.c
│── list.c
```

---

## ▶️ How to Run

### Compile

```bash
gcc *.c -o apc
```

### Execute

```bash
./apc <operand1> <operator> <operand2>
```

---

## 💻 Sample Usage

```bash
./apc 999999999999999 + 1
./apc -30 % -7
./apc 123456789 * 987654321
```

---

## 📊 Modulus Behavior (Calculator Style)

| Expression | Output |
|-----------|--------|
| 30 % 7    | 2 |
| 30 % -7   | -5 |
| -30 % 7   | -2 |
| -30 % -7  | 5 |

---

## ⚠️ Limitations

* Division is slower for very large numbers  
* No floating-point support  
* CLI-based application  

---

## 🔮 Future Enhancements

* Add exponentiation  
* Add floating-point support  
* Optimize division algorithm  
* Build GUI version  

---

## 🧩 Challenges Faced

* Handling large numbers manually  
* Managing memory using linked lists  
* Implementing correct modulus logic  
* Handling negative number cases  

---

## 📚 Learning Outcomes

* Understanding of Data Structures  
* Linked list implementation  
* Memory management in C  
* Large number arithmetic logic  

---

## 📌 Author

Shubham Chaudhari

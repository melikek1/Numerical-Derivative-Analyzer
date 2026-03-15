# Numerical Derivative & Error Analysis Engine

## Overview
This project is a mathematical analysis tool written in **C**. It computes the numerical derivatives of various mathematical functions using three distinct approximation methods (Forward, Backward, and Central Difference) and evaluates their accuracy against the exact analytical derivative. 

The core objective of this engine is to demonstrate numerical methods, algorithm efficiency, and error margin sorting without relying on external mathematical analysis libraries.

## Key Engineering Concepts & Architecture

* **Advanced Function Pointers:** Utilized `typedef double (*func_ptr)(double);` to dynamically pass mathematical functions and their exact derivatives as arguments. This modular approach allows for highly scalable mathematical modeling.
* **Algorithmic Error Evaluation:** Implemented a custom `struct` (`MethodResult`) to pair each numerical method with its calculated approximation and absolute error.
* **Custom Sorting Algorithm:** Engineered a dedicated `selection_sort` algorithm from scratch to evaluate and rank the numerical methods strictly based on their absolute calculation errors, determining the most accurate approach for a given step size ('h').
* **Robust Input Validation:** Integrated strict control flows (guard clauses) to ensure mathematical stability, preventing system errors from invalid or zero step-size inputs.

## Supported Mathematical Models
The engine currently evaluates the following functions:

$$1. \quad f(x) = x^2$$
$$2. \quad f(x) = \sin(x)$$
$$3. \quad f(x) = e^x$$
$$4. \quad f(x) = \frac{1}{1 + x^2}$$

## How It Works
1. The user selects a mathematical function from the terminal menu.
2. The user inputs the target 'x' value and the step size ('h').
3. The engine calculates the exact derivative and compares it against the Forward, Backward, and Central difference approximations.
4. The results are sorted dynamically based on the lowest error margin and printed to the console.


# Interpreter for C- 

**Name:** Mohamed Khalil Brik  
**Student ID:** 900225905  
**Date:** May 5, 2026  

## Project Overview

This repository contains a fully functional, recursive-descent interpreter for the **C- programming language**, developed for the CSCE 4101 Compiler Design course. 

The interpreter is capable of dynamically evaluating expressions, managing variable states via a robust symbol table, and seamlessly executing loops and conditional blocks without generating an Abstract Syntax Tree (AST). It also implements comprehensive static semantic error checking.

As a bonus, this project includes a premium, interactive web-based frontend built with Next.js, which allows users to write C- code and execute it directly from their browser.

## Repository Contents

*   `interpreter.cpp`: The core C++ source code for the interpreter.
*   `interpreter.exe`: The compiled Windows executable.
*   `test.c-`: A successful test script demonstrating assignments, loops, and I/O.
*   `test_err.c-`: A test script designed to trigger all handled static semantic errors.
*   `report.pdf` & `report.tex`: The detailed project report (including the attribute grammar, symbol table design, and screenshots) along with its LaTeX source.
*   `frontend.png`: Screenshot of the web interface (used in the LaTeX report).
*   `c-interpreter-web/`: The complete Next.js web application frontend.

## How to Run the Interpreter

### 1. Command Line Execution

You can run the interpreter directly from the terminal. Use the provided executable, passing the target C- script as an argument:

```bash
# Run the successful test case
.\interpreter.exe test.c-

# Run the semantic errors test case
.\interpreter.exe test_err.c-
```

*(Optional) If you need to recompile the source code, run:*
```bash
g++ interpreter.cpp -o interpreter.exe
```

### 2. Interactive Web Frontend (Bonus)

To use the interactive web UI:

1. Ensure you have **Node.js** and **npm** installed on your machine.
2. Navigate into the web app directory:
   ```bash
   cd c-interpreter-web
   ```
3. Install the required dependencies:
   ```bash
   npm install
   ```
4. Start the development server:
   ```bash
   npm run dev
   ```
5. Open your web browser and navigate to [http://localhost:3000](http://localhost:3000). You can now write C- code in the editor and click "Run Code" to see the output instantly!

## Semantic Error Checking

The interpreter statically checks for and handles the following semantic errors, specifying the exact line number of the violation:
1. **Undeclared Variables:** Variables must be declared before use.
2. **Duplicate Declarations:** Variables cannot be declared more than once in the same scope.
3. **Type Mismatches:** Operations and assignments strictly require matching types (`int` or `float`).
4. **Division by Zero:** Safely caught during runtime evaluation.
5. **Array Index Bounds:** Array indices must be integers and within the declared bounds.

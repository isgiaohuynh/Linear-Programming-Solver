# 📈 Linear Programming Solver (Quy Hoạch Tuyến Tính) 🧮

## 📖 Overview

This project was developed for the **Linear Programming** (Quy Hoạch Tuyến Tính) course.The goal of the program is to provide a comprehensive tool that can solve various types of linear programming problems by automatically selecting the most appropriate mathematical method based on the input data.

To validate the program's accuracy, we utilized algorithms and test cases from the textbook *Giáo trình Quy hoạch tuyến tính* by GS.TSKH Phan Quốc Khánh and TS.Trần Huệ Nương.

## ⚙️ Methodology

The program follows a structured approach to process and solve linear optimization problems:

### 1. Data Collection & Input
* **Flexible Input:** Users can enter an arbitrary number of variables and constraints.
* **Standard Form Conversion:** The program automatically converts the user's input into the standard form required for mathematical processing.
* **Language & Environment:** Developed using **C++** within the **Visual Studio 2022** environment.

### 2. Problem Classification
The program identifies the specific characteristics of the input to choose the optimal solving method:
* **Simplex Method:** Automatically selected when all $b_i > 0$.
* **Bland's Rule:** Utilized when $b_i = 0$ to prevent cycling.
* **Two-Phase Method:** Triggered when there exists any $b_i < 0$.

### 3. Data Processing & Solving
* **Matrix Storage:** Uses a matrix to store coefficients for the objective function and constraints.
* **Iterative Process:** Performs dictionary rotations (pivoting) to move from an initial dictionary to the optimal one.
* **Output Customization:** Users can choose to print detailed iteration steps (dictionaries) or just the final result.
* **Results:** The program outputs the number of iterations, the optimal solution vector ($x$), and the optimal value ($z$).

---

## 👥 Project Team
* **Chiêm Huỳnh Giao** : Idea development, algorithm programming (Simplex, Bland, Two-Phase), and debugging.
* **Nguyễn Ngọc Bảo Hân** : Idea development, UI design, programming support, and debugging.

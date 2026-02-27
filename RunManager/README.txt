# Hammurabi City Simulation (C++)

A console-based economic simulation written in modern C++.  
This project models a 10-year city management scenario where the player governs land, grain, and population under uncertain conditions.

---

## 📌 Project Overview

The goal of the simulation is to successfully manage a city over a 10-year period.

Each year, the player must:
- Buy or sell land
- Allocate grain to feed the population
- Decide how much land to cultivate

The system processes:
- Random harvest yield
- Rat infestations consuming stored grain
- Plague outbreaks reducing population
- Immigration based on performance

The game ends after 10 years or if the population reaches zero.

---

## 🧠 Technical Highlights

- Object-Oriented Programming (OOP)
- Encapsulation using a dedicated `City` class
- Simulation modelling and state management
- Random number generation (`rand`, `srand`, `time`)
- Input validation
- File handling with `<fstream>`
- Structured control flow (loops and conditionals)

---

## 🏗 Architecture

The simulation logic is encapsulated within the `City` class, responsible for:

- Managing population and resources
- Processing yearly economic decisions
- Handling stochastic events
- Evaluating player performance
- Writing final results to a file

This structure avoids global variables and improves maintainability.

---

## 🔄 Simulation Flow

1. Display city status
2. Generate random land price
3. Player inputs decisions
4. Process harvest and random events
5. Update population and resources
6. Repeat until termination condition is met

---

## 📊 Performance Evaluation

After completion, the player is evaluated based on:

- Total starvation across all years
- Land per capita ratio
- Overall city stability

This introduces measurable governance accountability within the simulation.

---

## 💾 File Output

At the end of execution, the program writes a final report to:

Hammurabi_Report.txt

This demonstrates persistent data storage using C++ file streams.

---

## ▶️ How to Run

Compile using a C++17 compatible compiler:

```bash
g++ main.cpp City.cpp -o Hammurabi

👨‍💻 Author

Pavel Champion
BSc Computer Science
University of South Wales


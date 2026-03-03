# 🚇 City Metro Navigation System

A high-performance, console-based C++ routing engine that simulates the backend of a metro navigation application. It models a city's transit network as a weighted graph and calculates optimal travel routes based on user preferences.

## ✨ Features
* **Shortest Path Routing:** Implements Dijkstra's Algorithm to calculate the fastest route by geographic distance.
* **Minimum Interchanges:** Uses a custom penalty-based Dijkstra approach to find routes that minimize line transfers, even if the physical distance is slightly longer.
* **Dynamic Fare Calculation:** Automatically computes ticket prices based on the total distance of the calculated route.
* **Real-World Data Integration:** Dynamically loads stations, distances, and line colors from a `.csv` dataset.
* **Smart UI:** Features an interactive CLI menu with ANSI color-coded terminal outputs mapping to real-world metro lines.

## 🛠️ Tech Stack & Concepts
* **Language:** C++17
* **Data Structures:** Adjacency Lists (Hash Maps + Vectors), Min-Heaps (Priority Queues), Tuples.
* **Algorithms:** Graph Theory, Dijkstra's Algorithm, Path Backtracking.
* **File I/O:** CSV parsing using `std::ifstream` and `std::stringstream`.

## 📂 Project Structure
* `main.cpp`: The driver code containing the interactive CLI menu and fare logic.
* `MetroGraph.h`: Header file declaring the Graph structure and Edge properties.
* `MetroGraph.cpp`: Core engine containing the graph traversal algorithms and CSV loader.
* `delhi_metro.csv`: Dataset containing the metro network (Source, Destination, Distance, Line Color).

## 🚀 How to Run

1. Clone the repository:
   ```bash
   git clone [https://github.com/yourusername/City-Metro-Navigation.git](https://github.com/yourusername/City-Metro-Navigation.git)
   cd City-Metro-Navigation

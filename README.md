# Airline Ticket Price Optimizer# Airline Ticket Price Optimizer - DAA Project



Design and Analysis of Algorithms (DAA) Project## Project Overview



## OverviewAn intelligent airline ticket price optimization system that demonstrates three fundamental algorithmic paradigms from Design and Analysis of Algorithms (DAA):



An intelligent airline ticket price optimization system implementing three fundamental algorithmic paradigms:1. **Divide & Conquer** - Price Trend Analysis

- **Divide & Conquer** - Price Trend Analysis2. **Dynamic Programming** - Multi-City Route Optimization (TSP)

- **Dynamic Programming** - Multi-City Route Optimization (TSP)3. **Greedy Algorithm** - Cheapest Flight Selection

- **Greedy Algorithm** - Cheapest Flight Selection

## Features

## Features

### 🎯 Core Functionalities

- Price trend analysis with visualization

- Multi-city route optimization- **Price Trend Analysis**: Analyzes historical flight prices using divide & conquer to identify the cheapest booking date

- Greedy flight selection- **Cheapest Flight Finder**: Uses greedy algorithm to select the most economical flight for a specific date

- Interactive web interface- **Multi-City Optimizer**: Solves the Travelling Salesman Problem (TSP) using dynamic programming to find optimal routes

- Console-based C++ application- **Visual Analytics**: Interactive charts and graphs for price trends and complexity analysis



## Quick Start## Technologies Used



### Web Interface### Backend

Open `index.html` in your browser

- **C++17**: Core algorithms implementation

### C++ Console Application- Standard Template Library (STL)

```bash

g++ -std=c++17 assignment.cpp -o optimizer### Frontend

./optimizer

```- **HTML5**: Structure and semantic markup

- **CSS3**: Modern styling with gradients, animations, and responsive design

## Technologies- **JavaScript (ES6+)**: Client-side logic and interactivity

- **Chart.js**: Data visualization library

- C++17

- HTML5, CSS3, JavaScript## Installation & Setup

- Chart.js

### Prerequisites

## Algorithms

- C++ compiler with C++17 support (g++, MinGW, MSVC)

| Algorithm | Time Complexity | Space Complexity |- Modern web browser (Chrome, Firefox, Edge, Safari)

|-----------|----------------|------------------|

| Divide & Conquer | O(n log n) | O(log n) |### Running the Application

| Dynamic Programming | O(2^n × n²) | O(2^n × n) |

| Greedy | O(n log n) | O(1) |#### Option 1: Console Interface (C++ Only)



## License```bash

# Compile

Academic Project - MIT Licenseg++ -std=c++17 assignment.cpp -o optimizer.exe


# Run
./optimizer.exe
```

#### Option 2: Web Interface (Recommended)

1. Simply open `index.html` in your web browser
2. The interface will load with pre-generated flight data
3. No server required - runs entirely in the browser!

```bash
# On Windows
start index.html

# On Mac
open index.html

# On Linux
xdg-open index.html
```

## How to Use

### 1. Price Trend Analysis (Divide & Conquer)

- Select source and destination cities
- Click "Analyze Price Trend"
- View the cheapest price, best date, and visual trend chart
- **Time Complexity**: O(n log n)
- **Space Complexity**: O(log n)

### 2. Greedy Cheapest Flight Selection

- Select source and destination cities
- Choose a travel date (Nov 1-14, 2025)
- Click "Find Cheapest Flight"
- Get instant results with flight details
- **Time Complexity**: O(n log n)
- **Space Complexity**: O(1)

### 3. Multi-City Route Optimizer (Dynamic Programming)

- Choose number of cities to visit (2-8)
- Select cities from dropdowns
- Click "Optimize Multi-City Route"
- View optimized route with total cost
- **Time Complexity**: O(2^n × n²)
- **Space Complexity**: O(2^n × n)

### 4. Complexity Analysis

- View detailed comparison table
- See algorithm growth rate visualizations
- Understand use cases for each algorithm

## Dataset Structure

The system works with flight data in the following format:

```csv
id,src,dst,date,price,duration,airline
F101,Ahmedabad,Delhi,2025-11-10,5400,90,Indigo
F102,Ahmedabad,Mumbai,2025-11-10,3200,70,Air India
F103,Mumbai,Delhi,2025-11-11,2800,120,SpiceJet
```

### Available Cities

- Ahmedabad
- Mumbai
- Delhi
- Bengaluru
- Chennai
- Kolkata

### Airlines

- Indigo
- AirAsia
- AirIndia
- SpiceJet
- Vistara
- GoAir

## Algorithm Details

### 1. Divide & Conquer - Price Trend Analysis

**Purpose**: Find the minimum price point in historical flight data

**Approach**:

- Recursively divide price array into halves
- Find minimum in each half
- Combine results to identify overall cheapest booking point

**Code Example**:

```cpp
TrendResult findMinDivideConquer(const vector<int> &arr, int l, int r) {
    if (l==r) return {arr[l], l, l, r};
    int m = (l+r)/2;
    auto left = findMinDivideConquer(arr, l, m);
    auto right = findMinDivideConquer(arr, m+1, r);
    return (left.minPrice <= right.minPrice) ? left : right;
}
```

### 2. Dynamic Programming - Multi-City Optimization

**Purpose**: Find cheapest route to visit multiple cities (TSP variant)

**Approach**:

- Uses bitmask DP where DP[mask][city] = min cost
- Explores all possible city visit combinations
- Reconstructs optimal path

**State Transition**:

```
DP[mask | (1 << v)][v] = min(DP[mask | (1 << v)][v],
                              DP[mask][u] + cost[u][v])
```

### 3. Greedy Algorithm - Cheapest Flight Selection

**Purpose**: Quick selection of cheapest flight for a specific leg

**Approach**:

- Sort available flights by price
- Select minimum cost option
- Makes locally optimal choice

## File Structure

```
DAA/
├── assignment.cpp          # C++ backend with all algorithms
├── index.html             # Web interface structure
├── styles.css             # Styling and animations
├── script.js              # Frontend logic and algorithms
├── README.md              # This file
└── flights_sample.csv     # Auto-generated flight data
```

## Complexity Analysis Summary

| Algorithm           | Technique                 | Time Complexity | Space Complexity | Use Case                |
| ------------------- | ------------------------- | --------------- | ---------------- | ----------------------- |
| Divide & Conquer    | Recursive trend detection | O(n log n)      | O(log n)         | Price trend analysis    |
| Dynamic Programming | Bitmask TSP               | O(2^n × n²)     | O(2^n × n)       | Multi-city optimization |
| Greedy Algorithm    | Cheapest selection        | O(n log n)      | O(1)             | Single flight booking   |

## Performance Considerations

- **Divide & Conquer**: Efficient for large datasets (thousands of price points)
- **Dynamic Programming**: Limited to 2-8 cities due to exponential complexity
- **Greedy**: Instant results for any dataset size

## Future Enhancements

1. **Backend Integration**: Connect web interface to C++ backend via REST API
2. **Real-time Data**: Integrate with live flight APIs
3. **Machine Learning**: Predict future price trends
4. **More Algorithms**: Add branch & bound, A\* pathfinding
5. **User Authentication**: Save searches and preferences
6. **Mobile App**: Native iOS/Android applications

## Project Demonstration Tips

### For Presentation:

1. Start with console version to show C++ implementation
2. Switch to web interface for visual appeal
3. Demonstrate each algorithm with different inputs
4. Show complexity analysis to explain trade-offs
5. Compare results across algorithms

### Sample Test Cases:

- **Trend Analysis**: Ahmedabad → Mumbai
- **Greedy**: Delhi → Bengaluru on 2025-11-05
- **Multi-City**: Ahmedabad → Mumbai → Delhi → Bengaluru

## Troubleshooting

### Compilation Issues

```bash
# If bits/stdc++.h not found, use individual headers (already done)
# If WinMain error occurs, ensure using console subsystem
g++ -std=c++17 assignment.cpp -o optimizer.exe
```

### Web Interface Issues

- Clear browser cache if chart doesn't render
- Check browser console for JavaScript errors
- Ensure Chart.js CDN is accessible

## Credits

**Project Type**: Design and Analysis of Algorithms (DAA)  
**Algorithms**: Divide & Conquer, Dynamic Programming, Greedy  
**Date**: October 2025

## License

This is an academic project for educational purposes.

---

**Note**: This project demonstrates theoretical concepts and uses simulated data. For production use, integrate with real flight booking APIs and add proper error handling, security, and scalability features.
#   A i r l i n e - T i c k e t - P r i c e - O p t i m i z e r  
 
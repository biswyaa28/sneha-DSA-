# Campus Hostel Allocation (C++ + ncurses)

Terminal UI application for hostel room allocation with weighted scoring, fairness rotation, no‑show prediction, waitlist management, and swap-chain handling.

## Build & Run

```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o hostel -lncurses
./hostel
```

## UI Controls

- **↑/↓**: Navigate menu
- **Enter**: Select
- **q / Esc**: Close report/list viewer

## Core Features Implemented

- **Student records**: AVL BST for CGPA-balanced storage
- **Room inventory**: Linked list per room type
- **Room allocation**: Greedy weighted scoring (CGPA × seniority) + special-needs priority
- **Fairness check**: Queue-based rotation to avoid repeated rejections
- **No-show prediction**: DP model using distance, family background, and prior pattern
- **Swaps**: Compatibility graph + DFS swap-chain detection + undo stack
- **Waitlist**: Priority queue by wait time, then fairness score
- **Sorting**: Allocation score → room preference → seniority
- **Custom features**: Roommate pairing + analytics report

## Quick Demo

1. **Load sample data** from the menu.
2. Run **allocation cycle**.
3. Open **report** or **students by CGPA**.

## File Map

- **main.cpp** — all data structures, algorithms, and ncurses UI
- **preparation.md** — role-wise ownership of components

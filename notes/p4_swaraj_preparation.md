# P4 Preparation Notes — Swaraj

## Your role
You handled **swap-chain detection**, **reports**, and the **final UI integration**.

## What you did in `main.cpp`
- `SwapGraph` for compatibility graph handling.
- DFS-based cycle detection in `findFirstCycle()`.
- `detectSwapChains()` to show swap cycles.
- `executeSwapChain()` to apply valid swap chains.
- `report()` for hostel analytics.
- `NcursesUI` and `main()` for the interactive terminal interface.
- Executed swap chains are now removed from the graph, so the same cycle is not applied repeatedly.
- ncurses dialogs now guard against tiny terminals and missing window creation, which prevents UI crashes.

## How to present it
Explain that your module is the **control and display layer**:
- Graph + DFS finds swap chains.
- Validation prevents illegal swap execution.
- Reports show useful hostel statistics.
- ncurses UI makes the program more presentable than a plain console app.
- After a successful swap, the requests are consumed so the demo stays consistent.
- UI helpers fall back safely when the terminal is too small.

## Viva points to prepare
1. How does DFS detect a cycle in the swap graph?
2. Why is a compatibility graph needed?
3. What does `executeSwapChain()` validate before swapping?
4. What information does the report show?
5. Why use ncurses instead of normal `cout` menus?

## Short answers
- **DFS cycle detection**: finds back edges in the directed graph.
- **Compatibility graph**: models swap requests as directed edges.
- **Report**: allocation count, waitlist size, fairness size, utilization, and no-show average.
- **ncurses**: gives a better menu-driven terminal UI.
- **Cycle consumption**: executed swap edges are removed to prevent repeat application.
- **Safe dialogs**: small-terminal fallback avoids `newwin()` crashes.

## Good demo line
“My part connects the system together: it detects swap cycles, generates reports, and presents everything through a proper terminal UI.”

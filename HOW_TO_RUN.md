# How to Run
This project is a **C++ terminal UI app**. If you just cloned the repo, follow these steps:

## 1) Open the project folder
```bash
cd "/Users/biswyaa/Documents/sneha(dsa miniproject)"
```
If you cloned it somewhere else, replace the path with your repo path.

## 2) Compile the program
Use this command:

```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o hostel -lncurses
```

### If compilation fails

- Make sure a C++ compiler is installed.
- On macOS, install Xcode Command Line Tools if needed:

```bash
xcode-select --install
```

- If `ncurses` is missing, install the developer package for your system.

## 3) Run the program

```bash
./hostel
```

## 4) Use the UI

- **↑ / ↓**: move through the menu
- **Enter**: select an option
- **q / Esc**: close report or viewer screens

## 5) Easy demo flow

If you want a quick presentation:

1. Load sample data
2. Run allocation cycle
3. Show report
4. List students by CGPA

## Notes

- This is not a browser app or desktop app; it runs in the terminal.
- The interface uses **ncurses**, so the terminal window should be reasonably large.

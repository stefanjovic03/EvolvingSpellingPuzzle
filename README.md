# Evolving Spelling Puzzle

## 📌 Overview
Evolving Spelling Puzzle is a console based word guessing game written in C, inspired by the popular game Wordle.
The player must guess a hidden five letter word within six attempts. After each guess, the program provides feedback
about correct letters, their positions, and letters that are not part of the solution.

The focus of this project is careful input handling, string processing without using <string.h>, and precise
terminal output according to a strict specification.

## ⚙️ Features
- 🔤 Five letter solution word
- 🔁 Up to six guesses per game
- 🧠 Case insensitive input handling
- 🧹 Automatic removal of all whitespace from input
- 🎨 Optional ANSI color output
- ❌ Robust input validation with clear error messages
- 📜 Full history of previous guesses displayed after each turn

## 🛠️ Technologies
- 💻 Programming language: C
- 📚 Concepts used:
  - Pointers
  - Arrays
  - Strings (manual handling, no <string.h>)
  - Command line arguments
  - Constants
  - Input validation
  - ANSI escape sequences

## ▶️ How to Build and Run
Compile the program:
```bash
gcc a2.c -o puzzle
```

Run the program:
```bash
./puzzle <solution> [color_enabled]
```

Example:
```bash
./puzzle apple 1
```

## 🎓 What I Learned
- Implementing non trivial string logic without standard helper libraries
- Processing user input character by character using getchar()
- Handling edge cases such as invalid input and EOF correctly
- Producing deterministic console output for automated testing
- Using ANSI escape codes for optional colored terminal output

## 📝 Notes
This project was originally developed as part of a university programming course.
This repository contains a cleaned portfolio version focused on correctness,
robust input handling, and compliance with a strict specification.

## 👤 Author

Stefan Jović  
Computer Science student at TU Graz

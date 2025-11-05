# Custom Linux Shell (C++)
A fully functional **Linux shell implementation in C++**.

## Objective
Build a simple shell in C++ that can:
1. Execute Linux commands  
2. Manage processes (foreground and background)  
3. Handle job control (fg, bg, jobs, kill)  
4. Support input/output redirection and command piping

## Features
* Execute system commands (`ls`, `pwd`, `echo`, etc.)  
* Built-in commands: (`cd`, `exit`, `jobs`, `fg`, `bg`, `kill`)  
* Foreground and background process management (`&`)  
* Input/output redirection (`>`, `<`, `>>`)  
* Command piping (`|`)  
* Job control with signal handling (`Ctrl+C`, `Ctrl+Z`)  
* Clean shutdown (`exit`)

## Implementation Details
**Language:** C++17  
**System Calls Used:** `fork`, `execvp`, `pipe`, `dup2`, `waitpid`, `kill`, `signal`  
**Signal Handling:** `SIGINT`, `SIGTSTP`, `SIGCHLD`
**Modules:**
1. `shell.cpp` / `shell.hpp` — command parsing and execution  
2. `jobs.cpp` / `jobs.hpp` — job management and tracking  
3. `signals.cpp` / `signals.hpp` — signal handling (Ctrl+C/Z)  
4. `utils.cpp` / `utils.hpp` — helper functions (tokenization, redirection)  

## How to run (In the bash)
# Compile
g++ -std=c++17 main.cpp shell.cpp jobs.cpp signals.cpp utils.cpp -o myshell

# Run the shell
./myshell

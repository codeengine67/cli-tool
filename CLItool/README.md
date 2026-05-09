Sysctl-Lite

A lightweight Linux system monitoring and control CLI tool (C++)

Overview

Sysctl-Lite is a modular command-line system utility written in C++ that monitors core system resources in real time and provides basic system control features.
It reads system information directly from /proc and standard Linux system calls, making it lightweight, fast, and dependency-free.

The tool provides:

- Live system monitoring dashboard
- CPU, memory, disk, and uptime statistics
- Process listing and termination
- Periodic logging to file
- Colorized terminal output (optional)

Designed as a system-level programming project focusing on Linux internals, file parsing, and terminal control.

---

Features

System Monitoring

- CPU usage (real-time sampling)
- Memory usage (from "/proc/meminfo")
- Disk usage (via "statvfs")
- System uptime

Live Dashboard

./sys watch [interval]

- Adjustable refresh interval (supports fractional seconds)
- ANSI terminal UI with colors
- Smooth real-time updates

---

Individual Commands

Command| Description
"cpu"| Show CPU usage
"mem"| Show memory usage
"disk"| Show disk usage
"uptime"| Show system uptime
"all"| Display all stats once

---

Process Management

./sys ps

Lists running processes (PID and name)

./sys kill <pid>

Sends SIGTERM to a process

---

Logging

./sys log <interval>

- Saves system stats periodically to:

sysctl-lite.log

- Plain-text output (colors automatically disabled)
- Useful for performance tracking or debugging

---

Project Structure

CLItool/
│
├── include/
│   ├── cpu.h
│   ├── memory.h
│   ├── disk.h
│   ├── uptime.h
│   ├── monitor.h
│   ├── process.h
│   ├── logger.h
│   └── colors.h
│
├── src/
│   ├── main.cpp
│   ├── cpu.cpp
│   ├── memory.cpp
│   ├── disk.cpp
│   ├── uptime.cpp
│   ├── monitor.cpp
│   ├── process.cpp
│   └── logger.cpp
│
└── sysctl-lite.log

---

Build

Requirements:

- Linux
- g++ (C++11 or later)

Compile:

g++ src/*.cpp -Iinclude -o sys

Run:

./sys <command>

---

Example Usage

./sys cpu
./sys mem
./sys disk
./sys watch 0.5
./sys ps
./sys kill 1234
./sys log 5

---

Technical Highlights

- Direct parsing of Linux /proc filesystem
- Real-time CPU usage calculation using time deltas
- Terminal control using ANSI escape sequences
- Modular architecture (separate source/header design)
- Stream redirection for file logging
- Runtime color enable/disable
- POSIX system calls ("statvfs", "kill", "sleep", etc.)

---

Learning Objectives

This project demonstrates:

- Linux system programming concepts
- File-based kernel interfaces
- Process management
- CLI design and argument parsing
- Terminal UI development
- Modular C++ project structure

---

Future Improvements 

- Top processes by CPU/memory
- Load average and network stats
- ncurses-based UI
- Configuration file support
- Packaging (deb)

---

License

MIT License 

---

Author

Parijat Dey
Linux • Systems Programming • C++
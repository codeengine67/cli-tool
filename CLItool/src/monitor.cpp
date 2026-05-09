#include <iostream>
#include <unistd.h>     // usleep
#include <iomanip>
#include <ctime>
#include "monitor.h"
#include "cpu.h"
#include "memory.h"
#include "disk.h"
#include "uptime.h"
#include "colors.h"

// Fast terminal clear using ANSI escape codes
void clear_screen() {
    std::cout << "\033[2J\033[H";
}

// Print header with current time
void print_header() {
    std::time_t now = std::time(nullptr);

    std::cout << "=========================================\n";
    std::cout << "        SYSCTL-LITE LIVE MONITOR\n";
    std::cout << "  " << std::ctime(&now);
    std::cout << "=========================================\n\n";
}

void watch_system(double interval) {
    if (interval <= 0)
        interval = 1.0;

    while (true) {
        clear_screen();
        print_header();

        std::cout << BOLD << CYAN << "--- CPU ---" << RESET << "\n";
        show_cpu();

        std::cout << "\n--- Memory ---\n";
        show_memory();

        std::cout << "\n--- Disk ---\n";
        show_disk();

        std::cout << "\n--- Uptime ---\n";
        show_uptime();

        std::cout << "\nRefresh: " << interval << " sec";
        std::cout << "\nPress Ctrl+C to exit\n";

        // Sleep in microseconds (supports fractional seconds)
        usleep(interval * 1000000);
    }
}
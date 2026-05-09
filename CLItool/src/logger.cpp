#include <iostream>
#include <fstream>
#include <ctime>
#include <unistd.h>
#include "logger.h"
#include "cpu.h"
#include "memory.h"
#include "disk.h"
#include "colors.h"

// Simple helper for timestamp
std::string current_time() {
    std::time_t now = std::time(nullptr);
    return std::string(std::ctime(&now));
}

void start_logging(int interval) {
    if (interval <= 0)
        interval = 1;

    std::ofstream log("sysctl-lite.log", std::ios::app);

    if (!log) {
        std::cout << "Failed to open log file\n";
        return;
    }

    std::cout << "Logging started (interval " << interval << " sec)\n";
    std::cout << "Press Ctrl+C to stop\n";

    while (true) {
        log << "====================================\n";
        log << current_time();

        // Disable colors for logging
        bool old_color_state = use_colors;
        use_colors = false;

        // Save original cout buffer
        std::streambuf* old_buf = std::cout.rdbuf();

        // Redirect cout to file
        std::cout.rdbuf(log.rdbuf());

        show_cpu();
        show_memory();
        show_disk();

        // Restore cout
        std::cout.rdbuf(old_buf);

        // Restore color setting
        use_colors = old_color_state;

        log << "\n";
        log.flush();

        sleep(interval);
    }
}
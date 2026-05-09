#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "memory.h"
#include "colors.h"

void show_memory() {
    std::ifstream file("/proc/meminfo");

    if (!file) {
        std::cout << "Error: Unable to open /proc/meminfo\n";
        return;
    }

    std::string line;
    long mem_total_kb = 0;
    long mem_available_kb = 0;

    // Read file line by line
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string key;
        long value;
        std::string unit;

        iss >> key >> value >> unit;

        if (key == "MemTotal:") {
            mem_total_kb = value;
        }
        else if (key == "MemAvailable:") {
            mem_available_kb = value;
        }

        // Stop early if both found
        if (mem_total_kb && mem_available_kb)
            break;
    }

    if (mem_total_kb == 0) {
        std::cout << "Error: Could not read memory information\n";
        return;
    }

    long mem_used_kb = mem_total_kb - mem_available_kb;
    double usage_percent = (mem_used_kb * 100.0) / mem_total_kb;

    // Convert to GB
    double total_gb = mem_total_kb / (1024.0 * 1024.0);
    double used_gb = mem_used_kb / (1024.0 * 1024.0);

    const char* color;

    if (usage_percent < 50)
        color = GREEN;
    else if (usage_percent < 80)
        color = YELLOW;
    else
        color = RED;

    std::cout << "Memory Usage: "
              << color << usage_percent << "%" << RESET << "\n";
    std::cout << "Used: " << used_gb << " GB\n";
    std::cout << "Total: " << total_gb << " GB\n";
}
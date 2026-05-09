#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "cpu.h"
#include "colors.h"

struct CPUStats {
    long user = 0, nice = 0, system = 0, idle = 0;
    long iowait = 0, irq = 0, softirq = 0, steal = 0;
};

CPUStats previous_stats;
bool first_run = true;

CPUStats read_cpu_stats() {
    std::ifstream file("/proc/stat");
    std::string line;
    CPUStats stats;

    if (file.is_open()) {
        std::getline(file, line);
        std::istringstream iss(line);

        std::string cpu;
        iss >> cpu
            >> stats.user
            >> stats.nice
            >> stats.system
            >> stats.idle
            >> stats.iowait
            >> stats.irq
            >> stats.softirq
            >> stats.steal;
    }

    return stats;
}

long total_time(const CPUStats& s) {
    return s.user + s.nice + s.system + s.idle +
           s.iowait + s.irq + s.softirq + s.steal;
}

long idle_time(const CPUStats& s) {
    return s.idle + s.iowait;
}

void show_cpu() {
    CPUStats current = read_cpu_stats();


    long total_diff = total_time(current) - total_time(previous_stats);
    long idle_diff  = idle_time(current)  - idle_time(previous_stats);

    double usage = 0.0;
    if (total_diff > 0) {
        usage = (1.0 - (double)idle_diff / total_diff) * 100.0;
    }

    const char* color;

    if (usage < 50)
        color = GREEN;
    else if (usage < 80)
        color = YELLOW;
    else
        color = RED;

    std::cout << "CPU Usage: "
              << color << usage << "%" << RESET << "\n";

    previous_stats = current;
}
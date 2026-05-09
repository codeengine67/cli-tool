#include <iostream>
#include <sys/statvfs.h>
#include <iomanip>
#include "disk.h"
#include "colors.h"

// Function to print a usage bar
void print_bar(double percent) {
    int width = 30;
    int filled = (percent / 100.0) * width;

    std::cout << "[";
    for (int i = 0; i < width; i++) {
        if (i < filled)
            std::cout << "#";
        else
            std::cout << "-";
    }
    std::cout << "]";
}

void show_disk() {
    struct statvfs stat;

    // Check root filesystem
    if (statvfs("/", &stat) != 0) {
        std::cout << "Error: Unable to read disk information\n";
        return;
    }

    // Calculate sizes
    unsigned long long total = stat.f_blocks * stat.f_frsize;
    unsigned long long free = stat.f_bfree * stat.f_frsize;
    unsigned long long used = total - free;

    double percent = (used * 100.0) / total;
    const char* color;

    if (percent < 60)
        color = GREEN;
    else if (percent < 85)
        color = YELLOW;
    else
        color = RED;
    // Convert to GB
    double total_gb = total / (1024.0 * 1024.0 * 1024.0);
    double used_gb = used / (1024.0 * 1024.0 * 1024.0);
    double free_gb = free / (1024.0 * 1024.0 * 1024.0);

    // Output
    std::cout << "Disk Usage ( / )\n";
    std::cout << "------------------------\n";

    print_bar(percent);

    std::cout << " "
            << color << std::fixed << std::setprecision(1)
            << percent << "%" << RESET << "\n\n";
    std::cout << "Used : " << used_gb << " GB\n";
    std::cout << "Free : " << free_gb << " GB\n";
    std::cout << "Total: " << total_gb << " GB\n";
}
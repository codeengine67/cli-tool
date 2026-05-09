#include <iostream>
#include <fstream>
#include "uptime.h"

void show_uptime() {
    std::ifstream file("/proc/uptime");

    double seconds;
    file >> seconds;

    int hours = seconds / 3600;
    int minutes = ((int)seconds % 3600) / 60;

    std::cout << "Uptime: "
              << hours << "h "
              << minutes << "m\n";
}
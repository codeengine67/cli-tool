#include <iostream>
#include <dirent.h>
#include <fstream>
#include <string>
#include <signal.h>
#include <cctype>
#include "process.h"

// Check if directory name is numeric (PID)
bool is_number(const std::string& s) {
    for (char c : s) {
        if (!std::isdigit(c))
            return false;
    }
    return true;
}

void list_processes() {
    DIR* proc = opendir("/proc");

    if (!proc) {
        std::cout << "Failed to open /proc\n";
        return;
    }

    struct dirent* entry;

    std::cout << "PID\tNAME\n";
    std::cout << "-------------------------\n";

    while ((entry = readdir(proc)) != nullptr) {
        std::string pid = entry->d_name;

        if (!is_number(pid))
            continue;

        std::string path = "/proc/" + pid + "/comm";
        std::ifstream file(path);

        std::string name;
        if (file.is_open()) {
            std::getline(file, name);
            std::cout << pid << "\t" << name << "\n";
        }
    }

    closedir(proc);
}

void kill_process(int pid) {
    if (kill(pid, SIGTERM) == 0) {
        std::cout << "Process " << pid << " terminated\n";
    } else {
        std::cout << "Failed to terminate process " << pid << "\n";
    }
}
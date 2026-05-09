#include <iostream>
#include <string>

// Module headers
#include "cpu.h"
#include "memory.h"
#include "disk.h"
#include "uptime.h"
#include "process.h"
#include "monitor.h"
#include "logger.h"
#include "colors.h"

bool use_colors = true;

void print_usage() {
    std::cout << "Usage: sysctl-lite <command> [options]\n\n";

    std::cout << "Commands:\n";
    std::cout << "  cpu           Show CPU usage\n";
    std::cout << "  mem           Show memory usage\n";
    std::cout << "  disk          Show disk usage\n";
    std::cout << "  uptime        Show system uptime\n";
    std::cout << "  all           Show all system stats\n";
    std::cout << "  watch [sec]   Live monitoring (default 1 sec)\n";
    std::cout << "  ps            List running processes\n";
    std::cout << "  kill <pid>    Terminate a process\n";
    std::cout << "  log <sec>     Log stats every N seconds\n";
}

int main(int argc, char* argv[]) {

    // No command provided
    if (argc < 2) {
        print_usage();
        return 1;
    }

    std::string command = argv[1];

    // ---------- System Info ----------
    if (command == "cpu") {
        show_cpu();
    }
    else if (command == "mem") {
        show_memory();
    }
    else if (command == "disk") {
        show_disk();
    }
    else if (command == "uptime") {
        show_uptime();
    }
    else if (command == "all") {
        show_cpu();
        show_memory();
        show_disk();
        show_uptime();
    }

    // ---------- Watch Mode ----------
    else if (command == "watch") {
        double interval = 1.0;

        if (argc >= 3) {
            interval = std::stoi(argv[2]);
        }

        watch_system(interval);
    }

    // ---------- Process List ----------
    else if (command == "ps") {
        list_processes();
    }

    // ---------- Kill Process ----------
    else if (command == "kill") {
        if (argc < 3) {
            std::cout << "Please provide PID\n";
            return 1;
        }

        int pid = std::stoi(argv[2]);
        kill_process(pid);
    }

    // ---------- Logging ----------
    else if (command == "log") {
        if (argc < 3) {
            std::cout << "Please provide interval in seconds\n";
            return 1;
        }

        int interval = std::stoi(argv[2]);
        start_logging(interval);
    }

    // ---------- Unknown Command ----------
    else {
        std::cout << "Unknown command\n\n";
        print_usage();
        return 1;
    }

    return 0;
}
#ifndef COLORS_H
#define COLORS_H

extern bool use_colors;

#define RESET   (use_colors ? "\033[0m"  : "")
#define GREEN   (use_colors ? "\033[32m" : "")
#define YELLOW  (use_colors ? "\033[33m" : "")
#define RED     (use_colors ? "\033[31m" : "")
#define CYAN    (use_colors ? "\033[36m" : "")
#define BOLD    (use_colors ? "\033[1m"  : "")

#endif
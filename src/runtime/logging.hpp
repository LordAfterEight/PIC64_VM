#pragma once
#include <iostream>

inline void trace(const std::string& msg) {
    std::cout << "\x1b[38;2;200;100;255mTRACE\x1b[0m    " << msg;
}
inline void info(const std::string& msg) {
    std::cout << "\x1b[38;2;100;255;100mINFO\x1b[0m     " << msg;
}
inline void debug(const std::string& msg) {
    std::cout << "\x1b[38;2;255;255;0mDEBUG\x1b[0m    " << msg;
}
inline void error(const std::string& msg) {
    std::cout << "\x1b[38;2;255;100;100mERROR\x1b[0m    " << msg;
}

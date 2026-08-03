#include <iostream>
#include <cstdint>
#include <format>
#include "core/cpu/cpu.hpp"
#include "runtime/bus.hpp"
#include "runtime/logging.hpp"
#include "devices/serialport.hpp"
#include "runtime/vm.hpp"


int main() {
    VM vm = VM(0x80000000, false);
    vm.start();
    error("Stopped\n");
    return 0;
}

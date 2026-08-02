#pragma once

#include <cstdint>
#include <vector>
#include <format>

#include "logging.hpp"

class MemoryRegion {
    public:
        uint64_t base;
        uint64_t size;

        virtual ~MemoryRegion() = default;

        virtual uint8_t load_u8(uint64_t addr) = 0;
        virtual uint16_t load_u16(uint64_t addr) {
            return static_cast<uint16_t>(load_u8(addr))
                | (static_cast<uint16_t>(load_u8(addr + 1)) << 8);
        }
        virtual uint32_t load_u32(uint64_t addr) {
            return static_cast<uint32_t>(load_u8(addr))
                | (static_cast<uint32_t>(load_u8(addr + 1)) << 8)
                | (static_cast<uint32_t>(load_u8(addr + 2)) << 16)
                | (static_cast<uint32_t>(load_u8(addr + 3)) << 24);
        }
        virtual uint64_t load_u64(uint64_t addr) {
            return static_cast<uint64_t>(load_u8(addr))
                | (static_cast<uint64_t>(load_u8(addr + 1)) << 8)
                | (static_cast<uint64_t>(load_u8(addr + 2)) << 16)
                | (static_cast<uint64_t>(load_u8(addr + 3)) << 24)
                | (static_cast<uint64_t>(load_u8(addr + 4)) << 32)
                | (static_cast<uint64_t>(load_u8(addr + 5)) << 40)
                | (static_cast<uint64_t>(load_u8(addr + 6)) << 48)
                | (static_cast<uint64_t>(load_u8(addr + 7)) << 56);
        }

        virtual void store_u8(uint64_t addr, uint8_t val) = 0;
        virtual void store_u16(uint64_t addr, uint16_t val) {
            store_u8(addr, static_cast<uint8_t>(val));
            store_u8(addr + 1, static_cast<uint8_t>(val >> 8));
        }
        virtual void store_u32(uint64_t addr, uint32_t val) {
            store_u8(addr, static_cast<uint8_t>(val));
            store_u8(addr + 1, static_cast<uint8_t>(val >> 8));
            store_u8(addr + 2, static_cast<uint8_t>(val >> 16));
            store_u8(addr + 3, static_cast<uint8_t>(val >> 24));
        }
        virtual void store_u64(uint64_t addr, uint64_t val) {
            store_u8(addr, static_cast<uint8_t>(val));
            store_u8(addr + 1, static_cast<uint8_t>(val >> 8));
            store_u8(addr + 2, static_cast<uint8_t>(val >> 16));
            store_u8(addr + 3, static_cast<uint8_t>(val >> 24));
            store_u8(addr + 4, static_cast<uint8_t>(val >> 32));
            store_u8(addr + 5, static_cast<uint8_t>(val >> 40));
            store_u8(addr + 6, static_cast<uint8_t>(val >> 48));
            store_u8(addr + 7, static_cast<uint8_t>(val >> 56));
        }
};

class Bus {
    std::vector<uint8_t> memory;
    std::vector<MemoryRegion*> mapped_devices;

    public:
        Bus(size_t memsize) : memory(memsize) {
            info(std::format("Allocated {} MiB of RAM ({} B)\n", memsize / 1024 / 1024, memsize));
        }
        uint8_t load_u8(uint64_t addr) {
            for (auto* device : mapped_devices) {
                if (addr >= device->base and addr < device->base + device->size) {
                    return device->load_u8(addr - device->base);
                }
            }
            return memory.at(addr);
        }
        uint16_t load_u16(uint64_t addr) {
            for (auto* device : mapped_devices) {
                if (addr >= device->base and addr < device->base + device->size) {
                    return device->load_u16(addr - device->base);
                }
            }
            return static_cast<uint16_t>(memory.at(addr))
                | (static_cast<uint16_t>(memory.at(addr + 1)) << 8);
        }
        uint32_t load_u32(uint64_t addr) {
            for (auto* device : mapped_devices) {
                if (addr >= device->base and addr < device->base + device->size) {
                    return device->load_u32(addr - device->base);
                }
            }
            return static_cast<uint32_t>(memory.at(addr))
                | (static_cast<uint32_t>(memory.at(addr + 1)) << 8)
                | (static_cast<uint32_t>(memory.at(addr + 2)) << 16)
                | (static_cast<uint32_t>(memory.at(addr + 3)) << 24);
        }
        uint64_t load_u64(uint64_t addr) {
            for (auto* device : mapped_devices) {
                if (addr >= device->base and addr < device->base + device->size) {
                    return device->load_u64(addr - device->base);
                }
            }
            return static_cast<uint64_t>(memory.at(addr))
                | (static_cast<uint64_t>(memory.at(addr + 1)) << 8)
                | (static_cast<uint64_t>(memory.at(addr + 2)) << 16)
                | (static_cast<uint64_t>(memory.at(addr + 3)) << 24)
                | (static_cast<uint64_t>(memory.at(addr + 4)) << 32)
                | (static_cast<uint64_t>(memory.at(addr + 5)) << 40)
                | (static_cast<uint64_t>(memory.at(addr + 6)) << 48)
                | (static_cast<uint64_t>(memory.at(addr + 7)) << 56);
        }

        void store_u8(uint64_t addr, uint8_t val) {
            for (auto* device : mapped_devices) {
                if (addr >= device->base and addr < device->base + device->size) {
                    device->store_u8(addr - device->base, val);
                    return;
                }
            }
            memory.at(addr) = val;
        }
        void store_u16(uint64_t addr, uint16_t val) {
            for (auto* device : mapped_devices) {
                if (addr >= device->base and addr < device->base + device->size) {
                    device->store_u16(addr - device->base, val);
                    return;
                }
            }
            memory.at(addr) = static_cast<uint8_t>(val);
            memory.at(addr + 1) = static_cast<uint8_t>(val >> 8);
        }
        void store_u32(uint64_t addr, uint32_t val) {
            for (auto* device : mapped_devices) {
                if (addr >= device->base and addr < device->base + device->size) {
                    device->store_u32(addr - device->base, val);
                    return;
                }
            }
            memory.at(addr) = static_cast<uint8_t>(val);
            memory.at(addr + 1) = static_cast<uint8_t>(val >> 8);
            memory.at(addr + 2) = static_cast<uint8_t>(val >> 16);
            memory.at(addr + 3) = static_cast<uint8_t>(val >> 24);
        }
        void store_u64(uint64_t addr, uint64_t val) {
            for (auto* device : mapped_devices) {
                if (addr >= device->base and addr < device->base + device->size) {
                    device->store_u64(addr - device->base, val);
                    return;
                }
            }
            memory.at(addr) = static_cast<uint8_t>(val);
            memory.at(addr + 1) = static_cast<uint8_t>(val >> 8);
            memory.at(addr + 2) = static_cast<uint8_t>(val >> 16);
            memory.at(addr + 3) = static_cast<uint8_t>(val >> 24);
            memory.at(addr + 4) = static_cast<uint8_t>(val >> 32);
            memory.at(addr + 5) = static_cast<uint8_t>(val >> 40);
            memory.at(addr + 6) = static_cast<uint8_t>(val >> 48);
            memory.at(addr + 7) = static_cast<uint8_t>(val >> 56);
        }
        void map_device(MemoryRegion* device) {
            mapped_devices.push_back(device);
        }
};

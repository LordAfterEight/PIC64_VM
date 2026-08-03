#include <vector>
#include <format>
#include <cstdint>

/// @brief A memory-mapped serial port.
class SerialPort: public MemoryRegion {
    private:
        std::vector<char> buffer;
    public:
        /// @brief Constructs a serial port memory region.
        /// @param address The region's base address.
        /// @param size The region size in bytes.
        SerialPort(uint32_t address, uint32_t size) {
            this->base = address;
            this->size = size;
        }

        /// @brief Loads a byte from the serial port.
        /// @param addr The offset within the serial port region.
        /// @return The loaded byte.
        uint8_t load_u8(uint64_t addr) override {
            return 0;
        }

        /// @brief Stores a byte in the serial port.
        /// @param addr The offset within the serial port region.
        /// @param val The byte to store.
        void store_u8(uint64_t addr, uint8_t val) override {
            if (addr == 0) {
                trace("COM1", std::format("Received Data: {}\n", val));
                buffer.push_back(val);
            }
            if (addr == 1 and val == 1) {
                info(std::format("[COM1] Internal Data: {}", std::string(buffer.begin(), buffer.end())));
            }
        }
};
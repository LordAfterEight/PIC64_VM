#pragma once

#include <string>
#include <format>
#include <concepts>
#include "../../runtime/logging.hpp"

/// @brief A named general-purpose register that holds an arbitrary value.
/// @tparam T The type of value held by the register.
template<typename T>
class Register {    
    private:
        T value{};
        std::string name = "Default Register Name";

    public:
        /// @brief Constructs a register with its default name and value.
        Register() {}

        /// @brief Constructs a register with a name and default value.
        /// @param name The register name.
        Register(std::string name) {
            this->name = name;
        }

        /// @brief Sets the register value.
        /// @param val The new value.
        void set_value(T val) {
            value = val;
            trace(this->name, std::format("Set value to: {}\n", val));
        }

        /// @brief Sets the register name.
        /// @param name The new name.
        void set_name(std::string name) {
            std::string prev_name = this->name;
            this->name = name;
            trace(this->name, std::format("Set name from: {}\n", prev_name));
        }

        /// @brief Gets the register value.
        /// @return The current value.
        T get_value() const {
            return value;
        }

        /// @brief Shifts the register value right.
        /// @param x The number of bit positions to shift.
        void shr(uint8_t x) requires std::integral<T> {
            this->value >>= x;
        }

        /// @brief Shifts the register value left.
        /// @param x The number of bit positions to shift.
        void shl(uint8_t x) requires std::integral<T> {
            this->value <<= x;
        }
};
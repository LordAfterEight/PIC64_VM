#include <string>
#include <format>
#include "../../runtime/logging.hpp"

/// A named general purpose register that holds an arbitrary value
template<typename T>
class Register {
    public:
        std::string name = "Default Register Name";
    private:
        T value{};

    public:
        void set_value(T val) {
            value = val;
            trace(std::format("Register '{}': set value to: {}", this->name, val));
        }
        T get_value() const {
            return value;
        }
};

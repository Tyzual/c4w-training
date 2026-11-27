#include <array>
#include <cstdint>

namespace core {
class matrix {
private:
  std::array<std::array<uint8_t, 10>, 20> ground_;
};
} // namespace core
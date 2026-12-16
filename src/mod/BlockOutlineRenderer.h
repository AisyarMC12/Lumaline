#pragma once

#include <atomic>
#include <cstdint>
#include <string_view>

namespace lumaline {

struct ModConfig;

class BlockOutlineRenderer {
public:
    static bool start();
    static void stop();
    static void updateConfig(const ModConfig &config);
    static bool isHooked() noexcept;
    static std::uint64_t renderCount() noexcept;
};

} // namespace lumaline

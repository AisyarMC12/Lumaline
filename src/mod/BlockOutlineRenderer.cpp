#include "mod/BlockOutlineRenderer.h"

#include <cstdint>

#include <pl/memory/Hook.hpp>
#include <pl/memory/Signature.hpp>

#include "mod/Config.h"

namespace lumaline {
namespace {

// RenderLevel signature verified for libminecraftpe.so 1.26.60.4 arm64-v8a
// in QYCottage/BedrockTools. This pass is currently a hook smoke-test only:
// geometry submission is deliberately not attempted until the native draw
// material/vertex contract is implemented and validated.
constexpr std::string_view kRenderLevelPattern =
    "? ? ? D1 ? ? ? FD ? ? ? 6D ? ? ? 6D ? ? ? 6D ? ? ? A9 ? ? ? F9 "
    "? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? A9 ? ? ? 91 57 D0 3B D5 F3 03 00 AA";
constexpr std::string_view kMinecraftLibrary = "libminecraftpe.so";

using RenderLevelFn = void (*)(void *, void *, void *);

RenderLevelFn sOriginalRenderLevel = nullptr;
pl::memory::HookHandle sRenderHook;
std::atomic<bool> sEnabled{true};
std::atomic<float> sThickness{1.0F};
std::atomic<float> sBrightness{1.0F};
std::atomic<std::uint32_t> sColor{0xE8F2FF};
std::atomic<std::uint64_t> sRenderCount{0};

void renderLevelDetour(void *levelRenderer, void *screenContext, void *view) {
    if (sOriginalRenderLevel)
        sOriginalRenderLevel(levelRenderer, screenContext, view);

    // Count completed world render passes. This verifies that the hook is
    // attached to the world renderer without changing Bedrock's render state.
    if (sEnabled.load(std::memory_order_relaxed))
        sRenderCount.fetch_add(1, std::memory_order_relaxed);
}

} // namespace

bool BlockOutlineRenderer::start() {
    if (sRenderHook.installed())
        return true;

    const auto address = pl::memory::resolveSignature(kRenderLevelPattern, kMinecraftLibrary);
    if (!address)
        return false;

    sRenderHook = pl::memory::HookHandle(
        reinterpret_cast<void *>(address),
        reinterpret_cast<void *>(&renderLevelDetour),
        reinterpret_cast<void **>(&sOriginalRenderLevel));

    return sRenderHook.installed();
}

void BlockOutlineRenderer::stop() {
    sRenderHook.reset();
    sOriginalRenderLevel = nullptr;
}

void BlockOutlineRenderer::updateConfig(const ModConfig &config) {
    sEnabled.store(config.enabled, std::memory_order_relaxed);
    sThickness.store(config.thickness, std::memory_order_relaxed);
    sBrightness.store(config.brightness, std::memory_order_relaxed);

    std::uint32_t rgb = 0xE8F2FF;
    if (config.color.size() == 7 && config.color.front() == '#') {
        try {
            rgb = static_cast<std::uint32_t>(std::stoul(config.color.substr(1), nullptr, 16));
        } catch (...) {
            rgb = 0xE8F2FF;
        }
    }
    sColor.store(rgb, std::memory_order_relaxed);
}

bool BlockOutlineRenderer::isHooked() noexcept {
    return sRenderHook.installed();
}

std::uint64_t BlockOutlineRenderer::renderCount() noexcept {
    return sRenderCount.load(std::memory_order_relaxed);
}

} // namespace lumaline

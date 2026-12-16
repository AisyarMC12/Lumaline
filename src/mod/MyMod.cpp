#include "mod/MyMod.h"
#include "mod/BlockOutlineRenderer.h"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <string>

#include <pl/Mod.hpp>
#include <pl/ModMenu.hpp>

namespace lumaline {
namespace {

constexpr std::string_view kModuleId = "lumaline.block_outlines";

bool isHexColor(std::string_view value) {
    if (value.size() != 7 || value.front() != '#')
        return false;
    return std::all_of(value.begin() + 1, value.end(), [](unsigned char ch) {
        return std::isxdigit(ch) != 0;
    });
}

float parseClampedFloat(std::string_view value, float fallback, float minimum, float maximum) {
    std::string text(value);
    char *end = nullptr;
    const float parsed = std::strtof(text.c_str(), &end);
    if (end == text.c_str() || *end != '\0')
        return fallback;
    return std::clamp(parsed, minimum, maximum);
}

} // namespace

LumaLineMod &LumaLineMod::instance() {
    static LumaLineMod instance;
    return instance;
}

LumaLineMod::LumaLineMod() : mSelf(*ll::mod::NativeMod::current()) {}

bool LumaLineMod::load() {
    auto &self = getSelf();
    self.getLogger().debug("Loading LumaLine...");

    std::error_code ec;
    std::filesystem::create_directories(self.getDataDir(), ec);
    if (ec) {
        self.getLogger().error("Failed to create data directory {}: {}", self.getDataDir().string(),
                               ec.message());
        return false;
    }

    std::filesystem::create_directories(self.getConfigDir(), ec);
    if (ec) {
        self.getLogger().error("Failed to create config directory {}: {}",
                               self.getConfigDir().string(), ec.message());
        return false;
    }

    mConfigFile.emplace();
    if (!mConfigFile->load()) {
        self.getLogger().warn("Failed to load LumaLine config");
        return false;
    }
    mConfig = mConfigFile->value();

    if (!isHexColor(mConfig.color))
        mConfig.color = "#E8F2FF";
    mConfig.thickness = std::clamp(mConfig.thickness, 0.5F, 3.0F);
    mConfig.brightness = std::clamp(mConfig.brightness, 0.25F, 2.0F);
    mConfigFile->value() = mConfig;
    mConfigFile->save();
    BlockOutlineRenderer::updateConfig(mConfig);

    self.getLogger().info("Loaded {} from {}", self.getName(), self.getModDir().string());
    return true;
}

bool LumaLineMod::enable() {
    auto &self = getSelf();
    self.getLogger().debug("Enabling LumaLine...");

    const bool registered = pl::modmenu::ModuleBuilder(
                                std::string(kModuleId), "LumaLine")
        .modId(self.getId())
        .description("Thin outlines around visible blocks.")
        .defaultEnabled(mConfig.enabled)
        .onToggle([this](std::string_view, bool enabled) {
            mConfig.enabled = enabled;
            BlockOutlineRenderer::updateConfig(mConfig);
            BlockOutlineRenderer::updateConfig(mConfig);
            if (mConfigFile) {
                mConfigFile->value() = mConfig;
                if (!mConfigFile->save())
                    getSelf().getLogger().warn("Failed to save LumaLine enabled state");
            }
        })
        .config("thickness", "Thickness", pl::modmenu::ConfigType::SliderFloat,
                std::to_string(mConfig.thickness), "0.5", "3.0")
        .config("brightness", "Brightness", pl::modmenu::ConfigType::SliderFloat,
                std::to_string(mConfig.brightness), "0.25", "2.0")
        .config("color", "Outline Color", pl::modmenu::ConfigType::Color,
                mConfig.color)
        .onConfigChanged([this](std::string_view, std::string_view key, std::string_view value) {
            if (key == "thickness") {
                mConfig.thickness = parseClampedFloat(value, mConfig.thickness, 0.5F, 3.0F);
            } else if (key == "brightness") {
                mConfig.brightness = parseClampedFloat(value, mConfig.brightness, 0.25F, 2.0F);
            } else if (key == "color" && isHexColor(value)) {
                mConfig.color = std::string(value);
            } else {
                return;
            }

            if (mConfigFile) {
                mConfigFile->value() = mConfig;
                if (!mConfigFile->save())
                    getSelf().getLogger().warn("Failed to save LumaLine settings");
            }
        })
        .registerModule();

    if (!registered) {
        self.getLogger().error("Failed to register LumaLine Mod Menu module");
        return false;
    }

    BlockOutlineRenderer::updateConfig(mConfig);
    if (mConfig.enabled && !BlockOutlineRenderer::start()) {
        self.getLogger().warn("LumaLine render hook unavailable; this game build is not verified for the 1.26.60.4 hook");
    } else if (BlockOutlineRenderer::isHooked()) {
        self.getLogger().info("LumaLine world render hook attached (smoke-test mode)");
    }
    return true;
}

bool LumaLineMod::disable() {
    pl::modmenu::unregisterModule(kModuleId);
    BlockOutlineRenderer::stop();
    getSelf().getLogger().debug("Disabled LumaLine and removed renderer hook");
    return true;
}

bool LumaLineMod::unload() {
    pl::modmenu::unregisterModule(kModuleId);
    BlockOutlineRenderer::stop();
    getSelf().getLogger().debug("Unloading LumaLine...");
    mConfigFile.reset();
    return true;
}

} // namespace lumaline

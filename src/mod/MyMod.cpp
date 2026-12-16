#include "mod/MyMod.h"

#include <filesystem>

#include <pl/Mod.hpp>

namespace lumaline {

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

    self.getLogger().info("Loaded {} from {}", self.getName(), self.getModDir().string());
    return true;
}

bool LumaLineMod::enable() {
    auto &self = getSelf();
    self.getLogger().debug("Enabling LumaLine...");
    if (!mConfig.enabled) {
        self.getLogger().info("LumaLine outlines are disabled by config");
        return true;
    }

    self.getLogger().info("LumaLine initialized; renderer integration is not active yet");
    return true;
}

bool LumaLineMod::disable() {
    getSelf().getLogger().debug("Disabling LumaLine...");
    // Renderer hooks will be removed here when the render pass is implemented.
    return true;
}

bool LumaLineMod::unload() {
    getSelf().getLogger().debug("Unloading LumaLine...");
    mConfigFile.reset();
    return true;
}

} // namespace lumaline

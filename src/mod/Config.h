#pragma once

#include <string_view>

#include <pl/Config.hpp>

namespace lumaline {

struct ModConfig {
    int version = 1;
    bool enabled = true;
    float lineWidth = 1.0F;
    float opacity = 0.55F;
    bool drawThroughBlocks = false;
};

nlohmann::json makeDefaultConfigJson();
nlohmann::json makeConfigSchemaJson();

} // namespace lumaline

template <> struct pl::config::Schema<lumaline::ModConfig> {
    static constexpr std::string_view title = "LumaLine Settings";
    static constexpr std::string_view description = "Subtle block outline settings.";

    static constexpr FieldSchema field(std::string_view name) {
        if (name == "version")
            return {.title = "Version", .readOnly = true};
        if (name == "enabled")
            return {.title = "Enabled", .description = "Enable or disable block outlines."};
        if (name == "lineWidth")
            return {.title = "Line width", .description = "Outline thickness in pixels."};
        if (name == "opacity")
            return {.title = "Opacity", .description = "Outline opacity from 0.0 to 1.0."};
        if (name == "drawThroughBlocks")
            return {.title = "Draw through blocks", .description = "Show outlines through opaque blocks."};
        return {};
    }
};

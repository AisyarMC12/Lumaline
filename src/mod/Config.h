#pragma once

#include <string>
#include <string_view>

#include <pl/Config.hpp>

namespace lumaline {

struct ModConfig {
    int version = 1;
    bool enabled = true;
    float thickness = 1.0F;
    float brightness = 1.0F;
    std::string color = "#E8F2FF";
};

nlohmann::json makeDefaultConfigJson();
nlohmann::json makeConfigSchemaJson();

} // namespace lumaline

template <> struct pl::config::Schema<lumaline::ModConfig> {
    static constexpr std::string_view title = "LumaLine Settings";
    static constexpr std::string_view description = "Block outline appearance.";

    static constexpr FieldSchema field(std::string_view name) {
        if (name == "version")
            return {.title = "Version", .readOnly = true};
        if (name == "enabled")
            return {.title = "Enabled", .description = "Enable or disable LumaLine."};
        if (name == "thickness")
            return {.title = "Thickness", .description = "Outline thickness.", .minimum = 0.5, .maximum = 3.0};
        if (name == "brightness")
            return {.title = "Brightness", .description = "Outline brightness.", .minimum = 0.25, .maximum = 2.0};
        if (name == "color")
            return {.title = "Color", .description = "Outline color in hexadecimal RGB format."};
        return {};
    }
};

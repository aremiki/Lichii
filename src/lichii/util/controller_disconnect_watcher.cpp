// SPDX-FileCopyrightText: Copyright 2026 Lichii Project
// SPDX-License-Identifier: GPL-3.0-or-later

#include <algorithm>
#include <utility>

#include "common/param_package.h"
#include "common/settings_input.h"
#include "lichii/util/controller_disconnect_watcher.h"

namespace {

std::string DeviceKey(const Common::ParamPackage& params) {
    return params.Get("engine", "") + "|" + params.Get("guid", "") + "|" +
           std::to_string(params.Get("port", 0)) + "|" + std::to_string(params.Get("pad", 0));
}

bool IsMappedTo(const Common::ParamPackage& params, const std::string& device_key) {
    return DeviceKey(params) == device_key ||
           (params.Has("alt") &&
            IsMappedTo(Common::ParamPackage{params.Get("alt", "")}, device_key));
}

// Motion is left out: a motion server isn't the controller in the player's hands.
bool Uses(const Settings::PlayerInput& player, const std::string& device_key) {
    const auto is_mapped = [&](const std::string& input) {
        return IsMappedTo(Common::ParamPackage{input}, device_key);
    };
    return player.connected && (std::ranges::any_of(player.buttons, is_mapped) ||
                                std::ranges::any_of(player.analogs, is_mapped));
}

} // namespace

bool ControllerDisconnectWatcher::Update(const std::vector<Common::ParamPackage>& devices,
                                         std::span<const Settings::PlayerInput> players) {
    std::vector<std::string> connected;
    for (const auto& device : devices) {
        connected.push_back(DeviceKey(device));
    }
    const bool lost = std::ranges::any_of(controllers_in_use, [&](const std::string& key) {
        return std::ranges::find(connected, key) == connected.end();
    });

    std::erase_if(connected, [&](const std::string& key) {
        return std::ranges::none_of(players,
                                    [&](const auto& player) { return Uses(player, key); });
    });
    controllers_in_use = std::move(connected);
    return lost;
}

void ControllerDisconnectWatcher::Reset() {
    controllers_in_use.clear();
}

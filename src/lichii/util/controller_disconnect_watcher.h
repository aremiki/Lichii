// SPDX-FileCopyrightText: Copyright 2026 Lichii Project
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <span>
#include <string>
#include <vector>

namespace Common {
class ParamPackage;
}

namespace Settings {
struct PlayerInput;
}

/// Tells when a controller that a connected player uses goes away.
class ControllerDisconnectWatcher {
public:
    /// Takes the devices that are connected now. Returns true if a player's controller was among
    /// those of the previous call and no longer is.
    bool Update(const std::vector<Common::ParamPackage>& devices,
                std::span<const Settings::PlayerInput> players);

    /// Forgets the previous call.
    void Reset();

private:
    std::vector<std::string> controllers_in_use;
};

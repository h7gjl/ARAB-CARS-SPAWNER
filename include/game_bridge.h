#pragma once

namespace arab_cars {
// Deliberately unimplemented interface placeholder.
// No game-memory access, injection, anti-cheat bypass, or online spawning is provided.
class GameBridge {
public:
    virtual ~GameBridge() = default;
    virtual bool is_available() const = 0;
};
}

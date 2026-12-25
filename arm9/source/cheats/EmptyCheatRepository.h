#pragma once
#include "ICheatRepository.h"

/// @brief Class implementing an empty cheat repository.
class EmptyCheatRepository : public ICheatRepository
{
public:
    bool HasCheatDatabase() const override { return false; }

    std::unique_ptr<GameCheats> GetCheatsForGame(const FastFileRef& romFile) const override
    {
        return nullptr;
    }

    void UpdateEnabledCheatsForGame(const std::unique_ptr<GameCheats>& cheats) const override
    {
        // Do nothing
    }
};

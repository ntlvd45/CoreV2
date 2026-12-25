#pragma once

#include <stdint.h>

// Decisions for the Core backport only. The manager has already ruled out native Phoebe.
struct FCoreChapterOneBotDecisions
{
    static constexpr bool Enabled(uint32_t Changelist, bool bBattleRoyale, bool bCreative, bool bClassic)
    {
        // First BR build (1.7.2) through Season X (10.40). Missing CLs keep the default behaviour.
        return Changelist >= 3700114 && Changelist <= 9380822 && bBattleRoyale && !bCreative && !bClassic;
    }

    static constexpr float LootCost(float Distance, float HeightDelta)
    {
        // Allow steps and the height of the pawn. Changing floors usually means a detour.
        const float Height = HeightDelta < 0.0f ? -HeightDelta : HeightDelta;
        return Distance + (Height > 150.0f ? (Height - 150.0f) * 1.5f : 0.0f);
    }

    static constexpr float StormDelay(float StuckSeconds, int32_t Attempts, float SpareTime)
    {
        // Three movement checks and one failed escape distinguish a real delay from a short stop.
        if (Attempts < 1 || StuckSeconds < 4.5f)
        {
            return 0.0f;
        }
        return StuckSeconds < SpareTime ? StuckSeconds : SpareTime;
    }
};

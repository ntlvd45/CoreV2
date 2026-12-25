// Standalone test. Build with a C++20 compiler, independently of the three DLLs.
#include "../FortniteGame/Source/FortniteGame/Public/Athena/AI/CoreChapterOneBotDecisions.h"
#include <cassert>
#include <cstdio>

using Rules = FCoreChapterOneBotDecisions;

int main()
{
    static_assert(!Rules::Enabled(0, true, false, false));
    static_assert(!Rules::Enabled(3541083, true, false, false)); // 1.2 has no Battle Royale.
    static_assert(Rules::Enabled(3700114, true, false, false));
    static_assert(Rules::Enabled(5793395, true, false, false));
    static_assert(Rules::Enabled(7609292, true, false, false));
    static_assert(Rules::Enabled(7658179, true, false, false));
    static_assert(Rules::Enabled(9380822, true, false, false));
    static_assert(!Rules::Enabled(9380823, true, false, false));
    static_assert(!Rules::Enabled(9562734, true, false, false));
    static_assert(!Rules::Enabled(9603448, true, false, false));
    static_assert(!Rules::Enabled(7609292, false, false, false));
    static_assert(!Rules::Enabled(7609292, true, true, false));
    static_assert(!Rules::Enabled(7609292, true, false, true));
    static_assert(Rules::LootCost(400, 90) == 400);
    static_assert(Rules::LootCost(400, 360) > Rules::LootCost(550, 20));
    static_assert(Rules::LootCost(400, 360) == Rules::LootCost(400, -360));
    static_assert(Rules::LootCost(400, 360) < Rules::LootCost(2000, 0));
    static_assert(Rules::StormDelay(12, 0, 15) == 0);
    static_assert(Rules::StormDelay(3, 1, 15) == 0);
    static_assert(Rules::StormDelay(6, 1, 15) == 6);
    static_assert(Rules::StormDelay(30, 2, 15) == 15);
    std::puts("Chapter 1: build boundaries, loot selection and storm delay passed.");
}

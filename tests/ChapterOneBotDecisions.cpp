// Standalone test. Build with a C++20 compiler, independently of the three DLLs.
#include "../FortniteGame/Source/FortniteGame/Public/Athena/AI/CoreChapterOneBotDecisions.h"
#include <cassert>
#include <cstdio>

using Rules = FCoreChapterOneBotDecisions;

static void TestPositioning()
{
    using Aim = FCoreChapterOneAim;
    static_assert(Aim::Level(10, 5) == 7 && Aim::Level(2, 5) == 2 && Aim::Level(5, 5) == 5);
    static_assert(Aim::Level(10, 10) == 9 && Aim::Level(7, 1) == 3);
    static_assert(Aim::Reaction(0.01f) == 0.19f && Aim::Reaction(0.4f) == 0.4f);
    static_assert(Aim::MinErrorScale(0) > Aim::MinErrorScale(3000));
    using Card = FCoreChapterOneCard;
    static_assert(Card::CanPickUp(89, 90, 180, false, true));
    static_assert(!Card::CanPickUp(90, 90, 180, false, true));
    static_assert(!Card::CanPickUp(1, 90, 181, false, true));
    static_assert(!Card::CanPickUp(1, 90, 100, true, true));
    static_assert(!Card::CanPickUp(1, 90, 100, false, false));
    static_assert(Card::CanReturn(true, true, false, true));
    static_assert(!Card::CanReturn(false, true, false, true));
    static_assert(!Card::CanReturn(true, false, false, true));
    static_assert(!Card::CanReturn(true, true, true, true));
    static_assert(!Card::CanReturn(true, true, false, false));
    static_assert(Rules::TeleportVisible(5000, -5000));
    static_assert(!Rules::TeleportVisible(5001, -5001));
    static_assert(Rules::TeleportVisible(18000, 5000));
    static_assert(!Rules::TeleportVisible(18001, 18001));
    static_assert(!Rules::TeleportVisible(12000, 2500));
    static_assert(!Rules::TeleportRange(899) && Rules::TeleportRange(900));
    static_assert(Rules::TeleportRange(3500) && !Rules::TeleportRange(3501));
    using Defense = FCoreChapterOneDefense;
    using Shape = Defense::EShape;
    static_assert(Defense::Choose(70, 1200, 0, false, false, 1, 0.6f, 0.2f) == Shape::Wall);
    static_assert(Defense::Choose(70, 1200, 0, false, false, 2, 0.6f, 0.2f) == Shape::Corner);
    static_assert(Defense::Choose(70, 1200, 0, false, false, 3, 0.6f, 0.2f) == Shape::OpenBox);
    static_assert(Defense::Choose(70, 1200, 0, false, false, 3, 0.6f, 0.8f) == Shape::Corner);
    static_assert(Defense::Choose(140, 1800, 0, true, false, 4, 0.7f, 0.4f) == Shape::OpenBox);
    static_assert(Defense::Choose(140, 1800, 0, false, true, 4, 0.7f, 0.4f) == Shape::OpenBox);
    static_assert(Defense::Choose(140, 1800, 0, false, false, 4, 0.7f, 0.4f) == Shape::Ramp);
    static_assert(Defense::Choose(140, 1800, 300, false, false, 4, 0.7f, 0.4f) == Shape::GuardedRamp);
    static_assert(Defense::RightFirst(1, 0, 0, 1, 1) && Defense::RightFirst(0, 1, -1, 0, 1));
    static_assert(!Defense::RightFirst(-1, 0, 0, 1, 0) && !Defense::RightFirst(0, -1, -1, 0, 0));
    static_assert(Defense::RampReady(60, 40, 0, true));
    static_assert(!Defense::RampReady(61, 0, 0, true));
    static_assert(!Defense::RampReady(0, 41, 0, true));
    static_assert(!Defense::RampReady(0, 0, -50, true));
    static_assert(!Defense::RampReady(0, 0, 0, false));
    using Tactics = FCoreChapterOneTactics;
    using Action = Tactics::EMove;
    static_assert(Tactics::Choose(2200, 120, 1800, 1800, 2, true, true, true, false, false, true, 0) == Action::Close);
    static_assert(Tactics::Choose(2200, 120, 1800, 1800, 2, true, true, true, false, true, true, 0) == Action::Support);
    static_assert(Tactics::Choose(2200, 120, 1800, 1800, 2, true, false, true, false, false, true, 0) == Action::Fight);
    static_assert(Tactics::Choose(2200, 60, 1200, 2500, 2, false, true, true, true, true, true, 0) == Action::OpenDistance);
    static_assert(Tactics::Choose(2200, 120, 1800, 1800, 3, false, true, false, false, false, true, 2) == Action::ChangeAngle);
    static_assert(Tactics::Choose(2200, 120, 1800, 1800, 3, false, true, false, false, false, false, 2) == Action::Fight);
    static_assert(Tactics::Choose(500, 120, 1800, 1800, 1, true, true, true, false, false, true, 2) == Action::Fight);
    static_assert(Tactics::Choose(2200, 120, 1800, 1800, 2, true, true, true, false, false, true, 0, Action::Close) == Action::ChangeAngle);
    static_assert(Tactics::Choose(2200, 120, 1800, 1800, 2, true, true, true, false, true, true, 0, Action::Close) == Action::Support);
    static_assert(Tactics::Choose(2200, 120, 1800, 1800, 2, true, true, true, false, false, false, 0, Action::Close) == Action::Fight);
    using Move = FCoreChapterOnePosition;
    static_assert(Move::TurnPitch(0, 60, 0.5f, true) == 24);
    static_assert(Move::TurnPitch(0, -60, 0.1f, true) == -24);
    static_assert(Move::TurnPitch(5, 0, 0.1f, false) == 0);
    static_assert(Move::TurnPitch(-75, -100, 0.1f, true) == -80);
    static_assert(Move::TurnPitch(75, 100, 0.1f, true) == 80);
    static_assert(Move::TurnPitch(0, 70, -1, true) == 0);
    static_assert(Move::NeedsCover(1300, 60, 2000, 1, 0, 1));
    static_assert(Move::NeedsCover(1300, 150, 2000, 10, 1.5f, 1));
    static_assert(!Move::NeedsCover(1300, 150, 2000, 10, 1, 1));
    static_assert(!Move::NeedsCover(1300, 60, 2000, 2, 0, 1));
    static_assert(!Move::NeedsCover(1300, 60, 500, 1, 0, 1));
    static_assert(!Move::NeedsCover(1300, 60, 2000, 1, 0, 0.1f));
    static_assert(!Move::NeedsCover(600, 60, 2000, 1, 0, 1));
    static_assert(Move::CanFlank(1300, 100, 1600, 0, 1, 2));
    static_assert(!Move::CanFlank(600, 150, 1600, 0, 1, 2));
    static_assert(!Move::CanFlank(1300, 99, 1600, 0, 1, 2));
    static_assert(!Move::CanFlank(1300, 150, 900, 0, 1, 2));
    static_assert(!Move::CanFlank(1300, 150, 2100, 384, 1, 2));
    static_assert(!Move::CanFlank(1300, 150, 2100, 0, 0.7f, 2));
    static_assert(Move::CanFlank(2200, 150, 2100, 0, 0.7f, 2));
    static_assert(!Move::CanFlank(2200, 150, 2100, 0, 2, 1));
    static_assert(Move::FlankSide(300, 750, 0) == -1);
    static_assert(Move::FlankSide(-300, 750, 1) == 1);
    static_assert(Move::FlankSide(-750, 750, 1) == 0);
    static_assert(Move::FlankSide(0, 750, 1) != Move::FlankSide(0, 750, 2));
    static_assert(Move::Walkable(35, 40) && !Move::Walkable(-42, 40));
    static_assert(!Move::Walkable(0, 0));
    static_assert(Move::KeepMoving(3, 5, 2.5f, 100));
    static_assert(!Move::KeepMoving(3, 5, 2, 100));
    static_assert(!Move::KeepMoving(5, 5, 4.9f, 100));
    static_assert(!Move::KeepMoving(3, 5, 2.9f, 90));
}

static void TestSquadSupport()
{
    using Squad = FCoreChapterOneSquad;
    static_assert(Squad::FreshReport(10, 10.1f));
    static_assert(!Squad::FreshReport(10, 12));
    static_assert(!Squad::FreshReport(10, 9));
    static_assert(Squad::CoverAdvance(true, 10, true, 1, 2));
    static_assert(Squad::CoverAdvance(false, 0.5f, false, 1, 2));
    static_assert(!Squad::CoverAdvance(false, 0.7f, false, 1, 2));
    static_assert(!Squad::CoverAdvance(false, -1, false, 1, 2));
    for (int32_t Shooter = 0; Shooter < 4; ++Shooter)
    {
        for (int32_t Runner = Shooter + 1; Runner < 4; ++Runner)
        {
            assert(!Squad::CoverAdvance(false, 0.1f, true, Shooter, Runner));
            assert(Squad::CoverAdvance(false, 0.1f, true, Runner, Shooter));
        }
    }
    static_assert(Squad::Supporting(800, 0.7f));
    static_assert(!Squad::Supporting(4000, 0.1f));
    static_assert(!Squad::Supporting(600, 1.6f));
    static_assert(!Squad::Supporting(600, -1));
    static_assert(Squad::FocusDistance(3000, 2300) == 2400);
    static_assert(Squad::FocusDistance(3000, 600) == 3000);
    static_assert(Squad::FocusDistance(1300, 2300) == 1200);
    static_assert(Squad::FocusDistance(900, 2300) == 900);
}

static void TestCoverHealing()
{
    using Healing = FCoreChapterOneHealing;
    static_assert(Healing::CanRecover(1300, 60, 1.5f, 0.5f, 1800));
    static_assert(!Healing::CanRecover(600, 60, 1.5f, 0.5f, 1800));
    static_assert(!Healing::CanRecover(1300, 60, 1.2f, 0.5f, 1800));
    static_assert(!Healing::CanRecover(1300, 60, 1.5f, 0.1f, 1800));
    static_assert(!Healing::CanRecover(1300, 60, 1.5f, 5, 1800));
    static_assert(!Healing::CanRecover(1300, 60, 1.5f, 0.5f, 750));
    static_assert(!Healing::CanRecover(1300, 100, 1.5f, 0.5f, 1800));
    static_assert(!Healing::CanRecover(1300, 60, 4, 0.5f, 1800));
    static_assert(Healing::FitsCover(2, 2.5f));
    static_assert(!Healing::FitsCover(2, 2));
    static_assert(!Healing::FitsCover(10, 15));
    static_assert(Healing::SmallFirst(0, 100, 50, 25, 50));
    static_assert(Healing::SmallFirst(25, 100, 50, 25, 50));
    static_assert(!Healing::SmallFirst(0, 100, 50, 25, 25));
    static_assert(!Healing::SmallFirst(0, 50, 50, 25, 50));
    static_assert(!Healing::SmallFirst(50, 100, 50, 0, 50));
    static_assert(!Healing::SmallFirst(25, 100, 50, 25, 75));
    // Compare the decision with applying both caps in either order, including partially wasted shields.
    const auto Min = [](int A, int B) { return A < B ? A : B; };
    for (int Shield = 0; Shield < 100; ++Shield)
    {
        for (int Cap = 10; Cap < 100; Cap += 10)
        {
            for (int Amount = 10; Amount <= 100; Amount += 10)
            {
                const int Small = Shield < Cap ? Min(Cap - Shield, 25) : 0;
                const int Big = Min(100 - Shield, Amount);
                const int FirstSmall = Min(100, Shield + Small + Amount);
                const int FirstBig = Shield + Big < Cap ? Min(Cap, Shield + Big + 25) : Shield + Big;
                assert(Healing::SmallFirst(static_cast<float>(Shield), 100, static_cast<float>(Cap),
                    static_cast<float>(Small), static_cast<float>(Big)) == (FirstSmall > FirstBig));
            }
        }
    }
    std::puts("Healing: cover time, danger and 9000 shield orders passed.");
}

static void TestRifleBursts()
{
    using Rifle = FCoreChapterOneRifle;
    static_assert(Rifle::Hold(4, 0.2f, 2300, 2999, 0) == 4);
    static_assert(Rifle::Hold(4, 0.2f, 900, 6000, 0) == 4);
    static_assert(Rifle::Hold(4, 0, 2300, 6000, 0) == 4);
    static_assert(Rifle::Hold(0.1f, 0.2f, 2300, 6000, 0) == 0.1f);
    for (int32_t Rate = 2; Rate <= 16; ++Rate)
    {
        const float Interval = 1.0f / static_cast<float>(Rate);
        for (int32_t Roll = 0; Roll < 10; ++Roll)
        {
            const float Variation = static_cast<float>(Roll) / 10.0f;
            const float Far = Rifle::Hold(6, Interval, 2300, 5000, Variation);
            const float Mid = Rifle::Hold(6, Interval, 2300, 3000, Variation);
            const float Regular = Rifle::Hold(6, Interval, 1300, 5000, Variation);
            assert(Far < Mid && Far < Regular);
            int32_t Count = 0;
            for (float Time = 0; Time < Far; Time += Interval)
            {
                ++Count;
            }
            assert(Count == (Roll < 5 ? 4 : 3));
        }
    }
}

static void TestStrafing()
{
    using Step = FCoreChapterOneStrafe;
    static_assert(Step::Duration(2300, 900, false, 0) < Step::Duration(1300, 900, false, 0));
    static_assert(Step::Duration(2300, 3000, true, 1) < Step::Duration(2300, 3000, false, 1));
    static_assert(Step::Duration(600, 3000, true, 0) == Step::Duration(600, 900, false, 0));
    static_assert(Step::UnsafeStep(950, 1001, 1000));
    static_assert(Step::UnsafeStep(1100, 1200, 1000));
    static_assert(!Step::UnsafeStep(1200, 1100, 1000));
    static_assert(!Step::UnsafeStep(950, 1000, 1000));
    static_assert(!Step::UnsafeStep(950, 1300, 0));
    static_assert(Step::SteadyAim(2000, 3000, 0.4f, false));
    static_assert(!Step::SteadyAim(2000, 3000, 0.4f, true));
    static_assert(!Step::SteadyAim(2000, 900, 0.4f, false));
    static_assert(!Step::SteadyAim(600, 3000, 0.2f, false));
    static_assert(!Step::SteadyAim(2000, 3000, -0.1f, false));
}

static void TestSightLoss()
{
    using Sight = FCoreChapterOneSight;
    static_assert(Sight::PressureWall(1300, true, 0.6f));
    static_assert(!Sight::PressureWall(1300, false, 0.6f));
    static_assert(!Sight::PressureWall(1300, true, -1));
    static_assert(!Sight::PressureWall(1300, true, 2.1f));
    static_assert(Sight::PressureWall(2400, true, 2.1f));
    static_assert(!Sight::PressureWall(3000, true, 3));
    // Keep a useful magazine ready for a second peek, but let a nearly empty gun reload.
    static_assert(Sight::KeepReady(1200, 0.4f, 4, 8));
    static_assert(!Sight::KeepReady(1200, 0.4f, 3, 8));
    static_assert(!Sight::KeepReady(1200, 0.4f, 0, 0));
    static_assert(!Sight::KeepReady(1200, 3, 4, 8));
    static_assert(!Sight::KeepReady(4000, 0.4f, 4, 8));
    static_assert(Sight::HoldAngle(2300, 1400, 0.5f, false));
    static_assert(!Sight::HoldAngle(500, 1400, 0.5f, false));
    static_assert(!Sight::HoldAngle(2300, 1400, 0.5f, true));
    static_assert(!Sight::HoldAngle(2300, 1400, 1.5f, false));
    static_assert(!Sight::HoldAngle(2300, 250, 0.5f, false));
}

static void TestReloadUnderPressure()
{
    using Reload = FCoreChapterOneReload;
    // A beginner finishes the reload. At the same distance a better player reacts sooner.
    static_assert(!Reload::UnderPressure(650, 400, 1, 2));
    static_assert(!Reload::UnderPressure(1300, 900, 0.2f, 2));
    static_assert(Reload::UnderPressure(2300, 900, 0.2f, 2));
    static_assert(!Reload::UnderPressure(1300, 1500, 1, 2));
    static_assert(Reload::UnderPressure(1300, 900, 0.4f, 2));
    static_assert(!Reload::UnderPressure(3000, 800, 1, 0.2f));
    static_assert(!Reload::UnderPressure(3000, 800, -1, 2));
    // Keep a useful round in hand. A long swap should never replace a nearly full reload.
    static_assert(Reload::CanUse(1, 900, 900, 0.1f, 0.25f, 0.7f));
    static_assert(!Reload::CanUse(0, 900, 900, 0.1f, 0.25f, 0.7f));
    static_assert(!Reload::CanUse(1, 901, 900, 0.1f, 0.25f, 0.7f));
    static_assert(!Reload::CanUse(1, 900, 900, 1, 0.25f, 0.7f));
    static_assert(!Reload::CanUse(1, 900, 900, 0, 0.75f, 0.7f));
}

static void TestLanding()
{
    using Landing = FCoreChapterOneLanding;
    static_assert(!Landing::Enabled(false, 100, 4, false));
    static_assert(!Landing::Enabled(true, 0, 0, false));
    static_assert(!Landing::Enabled(true, 1, 50, false));
    static_assert(!Landing::Enabled(true, 100, 4, true));
    static_assert(Landing::Enabled(true, 100, 1, false));
    static_assert(Landing::Enabled(true, 2, 50, false));
    // The party uses its actual seats. A duo in a squads playlist can take the last two.
    static_assert(Landing::Weight(7, 5, 2, 0, false) > 0);
    static_assert(Landing::Weight(7, 5, 4, 0, false) == 0);
    static_assert(Landing::Weight(6, 2, 4, 0, false) > 0);
    static_assert(Landing::Weight(7, 7, 1, 0, true) == 0);
    static_assert(Landing::Weight(3, 0, 1, 0, true) > Landing::Weight(4, 1, 1, 0, true));
    static_assert(Landing::Weight(8, 0, 4, 0, false) > Landing::Weight(8, 0, 4, 1, false));
    static_assert(Landing::PreferFallback(3, 0, 20, 18, 4));
    static_assert(Landing::PreferFallback(8, 8, 2, 2, 4));
    static_assert(!Landing::PreferFallback(0, 0, 1, 5, 2));
    static_assert(Landing::PreferFallback(0, 1, 0, 4, 2));
    // Adjacent loot beats the same roof, but a distant building is not worth splitting up.
    static_assert(Landing::DropCost(1600, 1600, 2) < Landing::DropCost(200, 200, 2));
    static_assert(Landing::DropCost(200, 200, 2) < Landing::DropCost(6000, 6000, 2));
    static_assert(Landing::DropCost(1900, 1700, 4) < Landing::DropCost(1800, 100, 4));
    for (int32_t Count = 1; Count <= 4; ++Count)
    {
        for (int32_t Room = 0; Room <= 100; ++Room)
        {
            for (int32_t Taken = 0; Taken <= 100; ++Taken)
            {
                const float Weight = Landing::Weight(Room, Taken, Count, 0, Count == 1);
                assert((Weight > 0) == (Room - Taken >= Count));
            }
        }
    }
    std::puts("Landing: mode gates, capacity, overflow, squad spacing and solo spread passed.");
}

static void TestSquadLoot()
{
    using Areas = FCoreChapterOneLootAreas;
    static_assert(Areas::IsActive(8.0f, 7.5f, true));
    static_assert(!Areas::IsActive(8.0f, 7.5f, false));
    static_assert(!Areas::IsActive(8.0f, 6.0f, true));
    static_assert(!Areas::IsActive(8.0f, 9.0f, true));
    Areas Loot;
    int Chest = 0, Weapon = 0;
    assert(Loot.Cost(800, 800, 100, 50, 1500) == 800);
    Loot.Add(&Chest, 100, 50);
    assert(Loot.Taken(&Chest) && !Loot.Taken(&Weapon));
    // A pickup next to the claimed chest loses to an adjacent house, even on a different floor.
    const float Busy = Loot.Cost(800, 800, 100, 50, 5000);
    assert(Busy > Loot.Cost(1400, 1400, 1800, 50, 5000));
    assert(Busy < 2500);
    assert(Loot.Cost(250, 250, 100, 50, 1500) == 250);
    assert(Loot.Cost(800, 800, 100, 50, 1500) < 1500);
    assert(Loot.Cost(800, 1000, 100, 50, 1500, 0.8f) < 1200);
    // Nearby human teammates have space too, with no item reservation.
    Loot.Add(nullptr, 2500, 50);
    assert(!Loot.Taken(nullptr) && Loot.Cost(700, 700, 2500, 50, 5000) > 700);
    Loot.Add(&Weapon, 100, 50);
    assert(Loot.Cost(800, 800, 100, 50, 5000) == Busy);
    assert(Loot.Cost(800, 800, 100, 50, 5000, 1.0f, false) == 800);
    std::puts("Squad loot: active claims, neighboring houses, immediate pickups and search ranges passed.");
}

int main()
{
    static_assert(FCoreChapterOneRoute::NeedsCompletePath(true, false, 1800));
    static_assert(!FCoreChapterOneRoute::NeedsCompletePath(true, true, 100));
    static_assert(!FCoreChapterOneRoute::NeedsCompletePath(false, false, 100));
    static_assert(!FCoreChapterOneRoute::NeedsCompletePath(true, false, 1801));
    FCoreChapterOneRoute Route;
    assert(Route.Side(10, 0) == 0);
    Route.Failed(10);
    assert(Route.Side(11, 0) == 1);
    Route.Failed(11);
    assert(Route.Side(12, 0) == -1);
    Route.Failed(12);
    assert(Route.Side(13, 0) == 0);
    assert(Route.Side(13, 384) == 0 && Route.Failures == 0);
    Route.Failed(14);
    assert(Route.Side(18, 0) == 0 && Route.Failures == 0);
    static_assert(Rules::ProtectedAdvance(1600, 0, 90, 3, 40, 10));
    static_assert(Rules::ProtectedAdvance(3800, 250, 150, 7, 80, 20));
    static_assert(!Rules::ProtectedAdvance(900, 0, 100, 4, 100, 10));
    static_assert(!Rules::ProtectedAdvance(4000, 0, 100, 4, 100, 10));
    static_assert(!Rules::ProtectedAdvance(2200, -300, 100, 4, 100, 10));
    static_assert(!Rules::ProtectedAdvance(2200, 0, 70, 4, 100, 10));
    static_assert(!Rules::ProtectedAdvance(2200, 0, 100, 2, 100, 10));
    static_assert(!Rules::ProtectedAdvance(2200, 0, 100, 4, 39, 10));
    static_assert(!Rules::ProtectedAdvance(2200, 0, 100, 4, 100, 0));
    static_assert(Rules::StairRise(40, 85, 45));
    static_assert(Rules::StairRise(60, 120, 45));
    static_assert(!Rules::StairRise(45, 45, 45));
    static_assert(!Rules::StairRise(90, 180, 45));
    static_assert(!Rules::StairRise(12, 80, 45));
    static_assert(!Rules::StairRise(-40, -85, 45));
    static_assert(Rules::NearSupport(512, 512, 100));
    static_assert(Rules::NearSupport(-512, -512, -20));
    static_assert(!Rules::NearSupport(800, 0, 0));
    static_assert(!Rules::NearSupport(0, 0, 384));
    static_assert(!Rules::NearSupport(0, 0, -384));
    static_assert(Rules::HarvestGoal(0) == 80);
    static_assert(Rules::HarvestGoal(1500) == 120);
    static_assert(Rules::HarvestGoal(3500) == 160);
    static_assert(!Rules::FollowPlayer(1400, 0, false, true, true));
    static_assert(Rules::FollowPlayer(1401, 0, false, true, true));
    static_assert(Rules::FollowPlayer(950, 0, true, true, false));
    static_assert(!Rules::FollowPlayer(650, 0, true, true, true));
    static_assert(Rules::FollowPlayer(100, 384, false, true, true));
    static_assert(!Rules::FollowPlayer(100, 384, false, true, false));
    static_assert(!Rules::FollowPlayer(2000, 0, false, false, true));
    static_assert(Rules::FollowPlayer(2600, 0, false, false, true));
    static_assert(Rules::FollowPlayer(41000, 0, false, true, true));
    static_assert(!Rules::NeedsFloorChange(false, 768));
    static_assert(!Rules::NeedsFloorChange(true, 200));
    static_assert(Rules::NeedsFloorChange(true, 384));
    static_assert(Rules::NeedsFloorChange(true, -384));
    static_assert(Rules::TryFloorPath(true, true, 8));
    static_assert(!Rules::TryFloorPath(true, true, 8.1f));
    static_assert(!Rules::TryFloorPath(true, false, 1));
    static_assert(!Rules::TryFloorPath(false, true, 1));
    static_assert(Rules::StalledBelowAlly(0, 384, 8));
    static_assert(!Rules::StalledBelowAlly(0, 190, 9));
    static_assert(!Rules::StalledBelowAlly(250, -384, 9));
    static_assert(!Rules::StalledBelowAlly(0, 384, 7));
    std::puts("Navigation: overlapping floors, route grace and blocked revive handoff passed.");
    static_assert(Rules::WantsAccessRamp(384, 500, 384));
    static_assert(Rules::WantsAccessRamp(768, 1000, 384));
    static_assert(!Rules::WantsAccessRamp(384, 25, 384));
    static_assert(!Rules::WantsAccessRamp(384, 2600, 384));
    static_assert(!Rules::WantsAccessRamp(-384, 500, 384));
    static_assert(!Rules::WantsAccessRamp(1152, 500, 384));
    static_assert(!Rules::NeedsUpperRamp(true, 400, 384));
    static_assert(Rules::NeedsUpperRamp(true, 700, 384));
    static_assert(Rules::NeedsUpperRamp(false, 300, 384));
    std::puts("Access ramps: height, distance, direction and classic fallback passed.");
    using Turn = FCoreChapterOneRampTurn;
    static_assert(Turn::CanStart(2600, 75, 768, 384, 70, 10));
    static_assert(!Turn::CanStart(2000, 100, 768, 384, 200, 10));
    static_assert(!Turn::CanStart(3000, 74, 768, 384, 200, 10));
    static_assert(!Turn::CanStart(3000, 100, 384, 384, 200, 10));
    static_assert(!Turn::CanStart(3000, 100, 768, 384, 69, 10));
    static_assert(Turn::OnLanding(768, 0, 88, 512));
    static_assert(!Turn::OnLanding(767, 0, 88, 512));
    static_assert(!Turn::OnLanding(1024, 0, 88, 512));
    static_assert(!Turn::OnLanding(768, 256, 88, 512));
    static_assert(!Turn::OnLanding(768, 0, -300, 512));
    for (int X = -4; X <= 4; ++X)
    {
        for (int Y = -4; Y <= 4; ++Y)
        {
            if (X || Y)
            {
                const auto Plan = Turn::Plan(static_cast<float>(X), static_cast<float>(Y));
                const int Forward[] = { X, Y, -X, -Y };
                assert(Forward[Plan.Entry] >= 0 && Forward[Plan.Exit] > 0);
                assert((Plan.Entry + (Plan.TurnsRight() ? 1 : 3)) % 4 == Plan.Exit);
            }
        }
    }
    std::puts("Ramp turns: 80 bearings, skill, materials, health, height and landing bounds passed.");
    TestSquadLoot();
    TestPositioning();
    TestSquadSupport();
    std::puts("Squad: focus, reports, flank timing, spacing, floors and progress passed.");
    TestCoverHealing();
    TestRifleBursts();
    TestStrafing();
    TestSightLoss();
    TestReloadUnderPressure();
    std::puts("Combat: reload pressure, sight loss, strafe safety and rifle bursts passed.");
    TestLanding();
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
    static_assert(!Rules::RepeatedStormDetour(2, true, 10, 100));
    static_assert(Rules::RepeatedStormDetour(3, true, 10, 100));
    static_assert(!Rules::RepeatedStormDetour(4, false, 10, 100));
    static_assert(Rules::RepeatedStormDetour(5, false, 59, 2499));
    static_assert(!Rules::RepeatedStormDetour(5, true, 60, 100));
    static_assert(!Rules::RepeatedStormDetour(5, true, 10, 2500));
    static_assert(!Rules::RepeatedStormDetour(5, true, -1, 100));
    static_assert(Rules::StormDelay(12, 0, 15) == 0);
    static_assert(Rules::StormDelay(3, 1, 15) == 0);
    static_assert(Rules::StormDelay(6, 1, 15) == 6);
    static_assert(Rules::StormDelay(30, 2, 15) == 15);
    std::puts("Chapter 1: build boundaries, loot selection, storm delay and repeated detours passed.");
    // The final lobby may be smaller than requested. Taking the survivors first must
    // preserve their profiles wherever possible and fill only the remaining places.
    for (int32_t Count = 0; Count <= 100; ++Count)
    {
        for (uint32_t Seed = 1; Seed <= 32; ++Seed)
        {
            FCoreChapterOneSkillPool Pool(Count);
            int32_t Totals[4] = {};
            uint32_t Roll = Seed;
            for (int32_t Slot = 0; Slot < Count; ++Slot)
            {
                Roll = Roll * 1664525u + 1013904223u;
                const int32_t Band = Pool.Draw(Roll);
                assert(Band >= 0 && Band < 4);
                ++Totals[Band];
                for (int32_t Level = 1; Level <= 10; ++Level)
                {
                    const int32_t Skill = Pool.Level(Band, Level, Roll);
                    assert(Skill >= 1 && Skill <= 10);
                    if (Level == 5)
                    {
                        constexpr int32_t Min[] = { 2, 4, 7, 9 };
                        constexpr int32_t Max[] = { 3, 6, 8, 10 };
                        assert(Skill >= Min[Band] && Skill <= Max[Band]);
                    }
                }
            }
            assert(Pool.Draw(0) == -1);
            constexpr int32_t Weights[] = { 20, 50, 25, 5 };
            for (int32_t Band = 0; Band < 4; ++Band)
            {
                const int32_t Error = Totals[Band] * 100 - Weights[Band] * Count;
                assert(Error > -100 && Error < 100);
            }
            if (Count == 99)
            {
                assert(Totals[0] == 20 && Totals[1] == 49 && Totals[2] == 25 && Totals[3] == 5);
            }
        }
    }
    FCoreChapterOneSkillPool Changed(4);
    assert(!Changed.Take(-1) && !Changed.Take(4));
    assert(Changed.Take(1) && Changed.Take(1) && !Changed.Take(1));
    assert(Changed.Take(0) && Changed.Draw(0) == 2 && Changed.Draw(0) == -1);
    std::puts("Skill mix: 0-100 bots, 32 seeds, 10 panel levels and changed lobby passed.");

    using Approach = FCoreChapterOneReviveApproach;
    static_assert(Approach::YieldTo(Approach::Cost(60, 0, true), Approach::Cost(165, 0), true, 0, 1));
    static_assert(!Approach::YieldTo(Approach::Cost(165, 0), Approach::Cost(60, 0, true), false, 1, 0));
    static_assert(Approach::UsePartialCover(1, true, true, 5));
    static_assert(Approach::UsePartialCover(2, true, true, 8));
    static_assert(!Approach::UsePartialCover(2, false, true, 5));
    static_assert(!Approach::UsePartialCover(2, true, false, 5));
    static_assert(!Approach::UsePartialCover(1, true, true, 9));
    static_assert(!Approach::UsePartialCover(0, true, true, 2));
    static_assert(Approach::InWall(-40, 260, 40, 512, 384, 60));
    static_assert(!Approach::InWall(65, 0, 40, 512, 384, 60));
    static_assert(!Approach::InWall(0, 320, 40, 512, 384, 60));
    static_assert(!Approach::InWall(0, 0, 450, 512, 384, 60));
    static_assert(!Approach::InWall(0, 0, -250, 512, 384, 60));
    static_assert(Approach::GiveWayAtWall(true, 3.0f));
    static_assert(!Approach::GiveWayAtWall(true, 2.9f));
    static_assert(!Approach::GiveWayAtWall(false, 10.0f));
    static_assert(Approach::Cost(0, 1000) > Approach::Cost(500, 20));
    static_assert(Approach::Cost(90, -1000) == Approach::Cost(90, 1000));
    static_assert(Approach::Cost(125, 200) == 125);
    Approach Helper;
    assert(!Helper.Active(0));
    Helper.Observe(10, 2500);
    assert(Helper.Active(10.2f));
    assert(!Helper.Active(11.1f));
    Helper.Observe(11, 2490);
    Helper.Observe(12, 2510);
    Helper.Observe(13.1f, 2490);
    assert(!Helper.Active(13.1f));
    Helper.Observe(13.2f, 2350);
    assert(Helper.Active(13.2f));
    assert(Approach::YieldTo(1700, 1200, false, 1, 2));
    assert(!Approach::YieldTo(1200, 1700, false, 2, 1));
    assert(Approach::YieldTo(1200, 1300, false, 1, 2));
    assert(!Approach::YieldTo(1200, 1300, true, 1, 2));
    assert(Approach::YieldTo(1300, 1200, true, 2, 1));
    assert(!Approach::YieldTo(120, 330, false, 2, 1));
    static_assert(Approach::CanBox(false, -50, 20, 3));
    static_assert(!Approach::CanBox(false, 0, 5, 3));
    static_assert(!Approach::CanBox(true, 0, 30, 2));
    static_assert(!Approach::CanBox(false, 180, 30, 2));
    static_assert(Approach::InsideBox(0, 511, 512));
    static_assert(!Approach::InsideBox(-1, 200, 512));
    static_assert(!Approach::InsideBox(200, 512, 512));
    // Only continue a safe interaction. A hit always matters, even with no visible attacker.
    static_assert(Approach::Interrupt(false, true, false, false));
    static_assert(Approach::Interrupt(true, true, false, false));
    static_assert(Approach::Interrupt(false, false, true, false));
    static_assert(Approach::Interrupt(true, false, true, true));
    static_assert(!Approach::Interrupt(true, false, true, false));
    static_assert(!Approach::Interrupt(true, false, false, true));
    static_assert(!Approach::Interrupt(false, false, false, true));
    static_assert(Approach::PreferRescue(true, 4500, 5000));
    static_assert(!Approach::PreferRescue(true, 5500, 5000));
    static_assert(!Approach::PreferRescue(false, 100, 5000));
    std::puts("Revive: floor access, handover, combat priority and interruptions passed.");

    // Only close-range weapons with a ready, healthy shooter can use the shorter preferred range.
    static_assert(Rules::OpeningHit(25, false));
    static_assert(Rules::OpeningHit(5, true));
    static_assert(!Rules::OpeningHit(0, true));
    static_assert(!Rules::OpeningHit(24, false));
    static_assert(Rules::PressRange(2500, 1500, 100, 1, 3, false, true, 6, true) == 1850);
    static_assert(Rules::PressRange(2500, 2600, 100, 1, 3, false, true, 6, true) == 1450);
    static_assert(Rules::PressRange(1200, 2600, 100, 1, 3, true, false, 2, true) == 700);
    static_assert(Rules::PressRange(550, 2600, 100, 1, 3, true, false, 2, true) == 550);
    static_assert(Rules::PressRange(2500, 500, 100, 1, 3, false, true, 6, true) == 2500);
    static_assert(Rules::PressRange(2500, 1500, 80, 1, 3, false, true, 6, true) == 2500);
    static_assert(Rules::PressRange(2500, 1500, 100, 1.5f, 1.2f, false, true, 6, true) == 2500);
    static_assert(Rules::PressRange(2500, 1500, 100, 3, 4, false, true, 6, true) == 2500);
    static_assert(Rules::PressRange(2500, 1500, 100, 1, 3, false, true, 5, true) == 2500);
    static_assert(Rules::PressRange(2500, 1500, 100, 1, 3, false, true, 6, false) == 2500);
    static_assert(Rules::PressRange(2500, 1500, 100, 1, 3, false, false, 6, true) == 2500);
    static_assert(Rules::PushRange(2000, 3000, 100, true, true) == 1600);
    static_assert(Rules::PushRange(2000, 2000, 100, true, true) == 1800);
    static_assert(Rules::PushRange(2000, 1000, 100, true, true) == 2000);
    static_assert(Rules::PushRange(2000, 3000, 74, true, true) == 2000);
    static_assert(Rules::PushRange(2000, 3000, 100, false, true) == 2000);
    static_assert(Rules::PushRange(2000, 3000, 100, true, false) == 2000);
    static_assert(Rules::PushRange(500, 3000, 100, true, true) == 500);
    static_assert(Rules::PushRange(850, 3000, 100, true, true) == 800);
    static_assert(Rules::StopAfterBlockedPiece(true, true, true));
    static_assert(!Rules::StopAfterBlockedPiece(false, true, true));
    static_assert(!Rules::StopAfterBlockedPiece(true, false, true));
    static_assert(!Rules::StopAfterBlockedPiece(true, true, false));
    std::puts("Combat: range, health, skill, readiness and blocked ramp checks passed.");

}

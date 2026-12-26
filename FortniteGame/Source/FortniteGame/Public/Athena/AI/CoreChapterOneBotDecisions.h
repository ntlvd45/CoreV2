#pragma once

#include <stdint.h>

// Building and movement keep the full skill draw. Shooting stays near the configured lobby,
// including when the draw lands in the top five percent.
struct FCoreChapterOneAim
{
    static constexpr int32_t Level(int32_t Draw, int32_t Base)
    {
        const int32_t Ceiling = Base < 8 ? Base + 2 : 9;
        return Draw < Ceiling ? Draw : Ceiling;
    }

    static constexpr float Reaction(float Seconds)
    {
        return Seconds < 0.19f ? 0.19f : Seconds;
    }

    static constexpr float MinErrorScale(float Rating)
    {
        return 0.65f - 0.25f * Rating / 3000.0f;
    }
};

// Only an unclaimed card expires. A collected id belongs to the squad until the van consumes it.
struct FCoreChapterOneCard
{
    static constexpr bool CanPickUp(float Now, float Expires, float Range, bool bDown, bool bClear)
    {
        return Now < Expires && Range <= 180.0f && !bDown && bClear;
    }

    static constexpr bool CanReturn(bool bDead, bool bCollected, bool bRespawning, bool bSafeZones)
    {
        return bDead && bCollected && !bRespawning && bSafeZones;
    }
};

// Compare short moves with fighting from the current angle. Scores are relative to
// that safe default. A better shot never makes an unsafe destination walkable.
struct FCoreChapterOneTactics
{
    enum class EMove : uint8_t { Fight, Support, Close, OpenDistance, ChangeAngle };

    static constexpr EMove Choose(float Skill, float Health, float Distance, float Ideal, float VisibleFor,
        bool bCloseGun, bool bFullBurst, bool bOpening, bool bHurt, bool bPartnerMoving, bool bCanStep, int32_t Index, EMove Blocked = EMove::Fight)
    {
        EMove Best = EMove::Fight;
        int32_t Score = 50;
        auto Consider = [&](EMove Move, int32_t Value)
        {
            if (Move != Blocked && Value > Score)
            {
                Best = Move;
                Score = Value;
            }
        };
        const bool bWeak = Health < 85.0f;
        const bool bCrowded = Distance < Ideal * 0.65f;
        const int32_t Confidence = (Skill >= 2000.0f ? 8 : 0) + (Index % 3) * 4;
        if (bPartnerMoving)
        {
            Consider(EMove::Support, 78 + (bFullBurst ? 8 : -15) - (bCrowded ? 10 : 0));
        }
        if (!bCanStep || VisibleFor < (Skill < 1000.0f ? 1.2f : 0.55f))
        {
            return Best;
        }
        if (bFullBurst && !bHurt && !bWeak && Distance > 1300.0f && Distance > Ideal * 0.75f)
        {
            Consider(EMove::Close, 14 + Confidence + (bOpening ? 35 : 0) + (bCloseGun ? 18 : 0)
                + (Distance > Ideal ? 15 : 0) - (bPartnerMoving ? 25 : 0));
        }
        Consider(EMove::OpenDistance, 5 + (bCrowded ? 30 : 0) + (bWeak ? 25 : 0) + (bHurt ? 25 : 0)
            + (bFullBurst ? 0 : 14) - (bCloseGun ? 12 : 0));
        // A hit favours pushing while the route is open. If both diagonals failed,
        // favour a lateral shot instead of trying to run through the same obstruction.
        const int32_t AngleBonus = Blocked == EMove::Close ? 30 : bOpening ? -12 : 0;
        Consider(EMove::ChangeAngle, 14 + Confidence + (VisibleFor > 2.5f ? 23 : 0)
            + (bHurt ? 15 : 0) + AngleBonus - (bFullBurst ? 0 : 10));
        return Best;
    }
};

struct FCoreChapterOneDefense
{
    enum class EShape : uint8_t { Wall, Corner, OpenBox, Ramp, GuardedRamp };

    // The first wall buys time. One roll per response lets a rushed builder
    // settle for a corner instead of reliably completing the whole sequence.
    static constexpr EShape Choose(float Health, float Distance, float Height, bool bReload, bool bCrossfire,
        int32_t Pieces, float CoverOdds, float Roll)
    {
        const bool bClose = Distance < 1550.0f;
        const bool bProtect = Health < 85.0f || bReload || bCrossfire;
        const float Finish = CoverOdds + (bClose ? 0.1f : 0.0f) + (bProtect ? 0.15f : 0.0f);
        if (Pieces < 2 || Roll >= Finish)
        {
            return EShape::Wall;
        }
        const bool bThird = Pieces >= 3 && Roll < Finish * 0.82f;
        if (bProtect || (bClose && Height < 100.0f && Health < 120.0f))
        {
            return bThird ? EShape::OpenBox : EShape::Corner;
        }
        if (bClose && !bThird && Height < 100.0f)
        {
            return EShape::Corner;
        }
        return bThird && (bClose || Height > 150.0f) ? EShape::GuardedRamp : EShape::Ramp;
    }

    // Negative side is left looking along the snapped grid axis. Keep the rear
    // free even when the shooter is almost directly in front of the bot.
    static constexpr bool RightFirst(float X, float Y, float OtherX, float OtherY, int32_t Index)
    {
        const float Side = (X < 0 ? -X : X) >= (Y < 0 ? -Y : Y)
            ? (X >= 0 ? OtherY : -OtherY) : (Y >= 0 ? -OtherX : OtherX);
        return (Side > -0.05f && Side < 0.05f) ? Index % 2 == 0 : Side > 0.0f;
    }

    static constexpr bool RampReady(float FromLowEnd, float YawError, float FeetAboveBase, bool bWalking)
    {
        return bWalking && FromLowEnd <= 60.0f && YawError <= 40.0f && FeetAboveBase >= -45.0f && FeetAboveBase <= 125.0f;
    }
};

struct FCoreChapterOnePosition
{
    static constexpr float TurnPitch(float Current, float Desired, float Seconds, bool bFocused)
    {
        const float Target = Desired < -80.0f ? -80.0f : Desired > 80.0f ? 80.0f : Desired;
        const float Step = (bFocused ? 240.0f : 100.0f) * (Seconds < 0.0f ? 0.0f : Seconds > 0.1f ? 0.1f : Seconds);
        return Target < Current - Step ? Current - Step : Target > Current + Step ? Current + Step : Target;
    }

    static constexpr bool NeedsCover(float Skill, float Health, float Distance, float SinceHit, float ReloadLeft, float VisibleFor)
    {
        if (Skill < 1000.0f || Distance < 900.0f || Distance > 5500.0f || VisibleFor < 0.25f)
        {
            return false;
        }
        return (SinceHit >= 0.0f && SinceHit < 2.0f && Health < 100.0f) || ReloadLeft > 1.0f;
    }

    static constexpr bool CanFlank(float Skill, float Health, float Distance, float Height, float VisibleFor, float SinceHit)
    {
        return Skill >= 1000.0f && Health >= 100.0f && Distance >= 1400.0f && Distance <= 4200.0f
            && Height >= -250.0f && Height <= 250.0f && VisibleFor >= (Skill >= 2000.0f ? 0.6f : 1.0f) && SinceHit >= 2.0f;
    }

    static constexpr float FlankSide(float AllyOffset, float Width, int32_t Index)
    {
        // Already shooting from different angles? Keep them. Otherwise move away from our teammate.
        if (AllyOffset <= -Width || AllyOffset >= Width)
        {
            return 0.0f;
        }
        if (AllyOffset > 100.0f || AllyOffset < -100.0f)
        {
            return AllyOffset > 0.0f ? -1.0f : 1.0f;
        }
        return Index % 2 == 0 ? 1.0f : -1.0f;
    }

    static constexpr bool Walkable(float Delta, float StepHeight)
    {
        return StepHeight > 0.0f && Delta >= -StepHeight && Delta <= StepHeight;
    }

    static constexpr bool KeepMoving(float Now, float Until, float LastProgress, float Remaining)
    {
        return Now < Until && Now - LastProgress < 0.8f && Remaining > 90.0f;
    }
};

struct FCoreChapterOneSquad
{
    static constexpr bool FreshReport(float Due, float Now)
    {
        return Now >= Due && Now - Due <= 1.5f;
    }

    static constexpr bool Supporting(float Separation, float SinceShot)
    {
        return Separation <= 3500.0f && SinceShot >= 0.0f && SinceShot <= 1.5f;
    }

    static constexpr bool CoverAdvance(bool bFlanking, float SinceAdvance, bool bMoving, int32_t MyIndex, int32_t OtherIndex)
    {
        // A flank needs a fixed angle of fire. For two simultaneous pushes the lower
        // index keeps moving, so both shooters cannot wait for one another.
        return bFlanking || (SinceAdvance >= 0.0f && SinceAdvance <= 0.6f && (!bMoving || OtherIndex < MyIndex));
    }

    static constexpr float FocusDistance(float SortedDistance, float Skill)
    {
        // A shared target wins close calls, never pulling a bot off a point-blank threat.
        if (Skill < 1000.0f || SortedDistance <= 1200.0f)
        {
            return SortedDistance;
        }
        const float Weighted = SortedDistance * (Skill >= 2000.0f ? 0.8f : 0.9f);
        return Weighted < 1200.0f ? 1200.0f : Weighted;
    }
};

struct FCoreChapterOneHealing
{
    // Behind defensive cover only. A recent sighting is needed for the cover trace and a
    // nearby opponent could round the wall before even a small shield finishes.
    static constexpr bool CanRecover(float Skill, float HealthAndShield, float SinceHit, float SinceSight, float Distance)
    {
        return Skill >= 1000.0f && HealthAndShield < 100.0f && SinceHit >= 1.25f && SinceHit < 4.0f
            && SinceSight >= 0.25f && SinceSight <= 4.0f && Distance >= 1200.0f;
    }

    static constexpr bool FitsCover(float UseTime, float TimeLeft)
    {
        return UseTime > 0.0f && UseTime <= 3.5f && UseTime + 0.15f <= TimeLeft;
    }

    // Use the smaller shield first only if both together give more in that order.
    static constexpr bool SmallFirst(float Shield, float MaxShield, float SmallCap, float SmallGain, float LargeGain)
    {
        if (SmallGain <= 0.0f || LargeGain <= 0.0f || SmallCap >= MaxShield || Shield >= SmallCap)
        {
            return false;
        }
        const float RoomAfterLarge = SmallCap - Shield - LargeGain;
        const float ExtraAfterLarge = RoomAfterLarge > 0.0f ? RoomAfterLarge : 0.0f;
        return ExtraAfterLarge < SmallGain && Shield + LargeGain + ExtraAfterLarge < MaxShield;
    }
};

struct FCoreChapterOneRifle
{
    // At range, release the trigger between groups. This limits a long hold, never extends a short
    // one. Expressing the cap in rounds keeps the behaviour consistent across rifle fire rates.
    static constexpr float Hold(float Rolled, float Interval, float Skill, float Distance, float Variation)
    {
        if (Interval <= 0.0f || Skill < 1000.0f || Distance < 3000.0f)
        {
            return Rolled;
        }
        const int32_t Rounds = (Distance >= 5000.0f ? 3 : 5) + (Skill < 2000.0f ? 2 : 0) + (Variation < 0.5f ? 1 : 0);
        // Shot one is at time zero. Release halfway before the next interval to avoid rounding up.
        const float Limit = (static_cast<float>(Rounds) - 0.5f) * Interval;
        return Rolled < Limit ? Rolled : Limit;
    }
};

struct FCoreChapterOneStrafe
{
    static constexpr float Duration(float Skill, float Distance, bool bPressed, float Roll)
    {
        if (Skill < 1000.0f)
        {
            return 0.9f + 1.3f * Roll;
        }
        // A short dodge while changing magazines, taking hits or duelling at shotgun range.
        if (bPressed || Distance < 1200.0f)
        {
            return (Skill >= 2000.0f ? 0.55f : 0.8f) + 0.65f * Roll;
        }
        return 0.95f + 1.35f * Roll;
    }

    static constexpr bool UnsafeStep(float Current, float Next, float Radius)
    {
        // Allow steps back into the zone even when both positions are outside its edge.
        return Radius > 0.0f && Next > Radius && Next > Current;
    }

    static constexpr bool SteadyAim(float Skill, float Distance, float UntilChange, bool bPressed)
    {
        // Settle briefly at the end of a long strafe. Normal weapon spread still applies.
        return Skill >= 1000.0f && !bPressed && Distance >= 2500.0f && UntilChange > 0.0f
            && UntilChange <= (Skill >= 2000.0f ? 0.45f : 0.3f);
    }
};

struct FCoreChapterOneSight
{
    // One short attempt at the piece that cut off sight. Sound and squad marks aren't visual contact.
    static constexpr bool PressureWall(float Skill, bool bSameTarget, float SinceSight)
    {
        const float Window = Skill >= 2000.0f ? 2.5f : Skill >= 1000.0f ? 1.8f : 1.2f;
        return bSameTarget && SinceSight >= 0.0f && SinceSight < Window;
    }

    static constexpr bool KeepReady(float Distance, float SinceSight, int32_t Loaded, int32_t Clip)
    {
        return Distance <= 3000.0f && SinceSight >= 0.0f && SinceSight < 2.5f && Clip > 0 && Loaded >= (Clip + 1) / 2;
    }

    static constexpr bool HoldAngle(float Skill, float Distance, float SinceSight, bool bUnderFire)
    {
        return !bUnderFire && Skill >= 1000.0f && Distance > 600.0f && Distance <= 3000.0f
            && SinceSight >= 0.0f && SinceSight < (Skill >= 2000.0f ? 1.1f : 0.7f);
    }
};

// A top-up can be abandoned sooner than an empty gun can be put away.
// Times are seconds. Distances are in Unreal units (cm).
struct FCoreChapterOneReload
{
    static constexpr bool UnderPressure(float Skill, float Distance, float VisibleFor, float Remaining)
    {
        const bool bExperienced = Skill >= 2000.0f;
        return Skill >= 1000.0f && Distance <= (bExperienced ? 1800.0f : 1200.0f)
            && VisibleFor >= (bExperienced ? 0.18f : 0.35f) && Remaining > 0.35f;
    }

    static constexpr bool CanUse(int32_t Loaded, float Distance, float MaxRange, float Cooldown, float Draw, float Remaining)
    {
        // Leave a margin so the bot doesn't cancel just before the magazine would have filled.
        return Loaded > 0 && Distance <= MaxRange && Cooldown + 0.1f < Remaining && Draw + 0.1f < Remaining;
    }
};

// Decisions for the Core backport only. The manager has already ruled out native Phoebe.
// Retry a nearby interaction from either side on the existing path-request cadence.
// The navmesh checks one destination at a time, even in a full lobby.
struct FCoreChapterOneRoute
{
    int32_t Failures = 0;
    float LastFailure = -1.0f;

    static constexpr bool NeedsCompletePath(bool bPrecise, bool bInStorm, float Distance)
    {
        return bPrecise && !bInStorm && Distance <= 1800.0f;
    }

    int32_t Side(float Now, float Drift)
    {
        if (Drift > 120.0f || Now < LastFailure || Now - LastFailure > 3.0f)
        {
            Failures = 0;
        }
        return Failures == 1 ? 1 : Failures == 2 ? -1 : 0;
    }

    void Failed(float Now)
    {
        LastFailure = Now;
        Failures = Failures < 3 ? Failures + 1 : 3;
    }
};

struct FCoreChapterOneBotDecisions
{
    // A headless server has no reliable client render time. Allow for a third-person
    // camera and a turn between updates, even when a wall blocks the pawn's view.
    static constexpr bool TeleportVisible(float Distance, float ForwardDistance)
    {
        return Distance <= 5000.0f || (Distance <= 18000.0f && ForwardDistance >= Distance * 0.258819f);
    }

    static constexpr bool TeleportRange(float Distance)
    {
        return Distance >= 900.0f && Distance <= 3500.0f;
    }

    static constexpr bool Enabled(uint32_t Changelist, bool bBattleRoyale, bool bCreative, bool bClassic)
    {
        // First BR build (1.7.2) through Season X (10.40). Missing CLs keep the default behaviour.
        return Changelist >= 3700114 && Changelist <= 9380822 && bBattleRoyale && !bCreative && !bClassic;
    }

    static constexpr bool NeedsFloorChange(bool bInteraction, float Height)
    {
        // Match the revive reach. Using only horizontal distance stops the path under the target.
        return bInteraction && (Height > 200.0f || Height < -200.0f);
    }

    static constexpr bool ProtectedAdvance(float Distance, float Height, float Health, float SinceBuild, int32_t Materials, int32_t Cost)
    {
        // A wall and ramp to push with, plus two pieces in reserve if the push fails.
        return Distance >= 1600.0f && Distance <= 3800.0f && Height >= -150.0f && Height <= 250.0f
            && Health >= 90.0f && SinceBuild >= 3.0f && Cost > 0 && Materials / Cost >= 4;
    }

    static constexpr bool StairRise(float NearRise, float FarRise, float StepHeight)
    {
        // Samples 80 cm apart. Allow a continuous ramp or several shallow steps, not a single ledge.
        return NearRise >= 8.0f && NearRise <= 70.0f && FarRise - NearRise >= 8.0f
            && FarRise - NearRise <= 70.0f && StepHeight >= 8.0f
            && FarRise - 2.0f * NearRise <= StepHeight && 2.0f * NearRise - FarRise <= StepHeight;
    }

    static constexpr bool NearSupport(float X, float Y, float Z)
    {
        // The hit can be at the opposite corner of a 512 cm floor tile.
        return Z >= -80.0f && Z <= 200.0f && X * X + Y * Y <= 740.0f * 740.0f;
    }

    static constexpr float HarvestGoal(float Skill)
    {
        // Enough for 8 to 16 pieces. Extra resources can still come from floor loot or eliminations.
        return Skill <= 0.0f ? 80.0f : Skill >= 3000.0f ? 160.0f : 80.0f + 80.0f * Skill / 3000.0f;
    }

    static constexpr bool FollowPlayer(float Distance, float Height, bool bReturning, bool bArmed, bool bNavigation)
    {
        // Leave room to loot the next house, but close the gap before resuming a detour.
        if (!bReturning && !bArmed && Distance <= 2500.0f)
        {
            return false;
        }
        return Distance > (bReturning ? 650.0f : 1400.0f) || NeedsFloorChange(bNavigation, Height);
    }

    static constexpr bool TryFloorPath(bool bEnabled, bool bNavigation, float Age)
    {
        return bEnabled && bNavigation && Age >= 0.0f && Age <= 8.0f;
    }

    static constexpr bool StalledBelowAlly(float Horizontal, float Height, float NoProgress)
    {
        return Horizontal <= 180.0f && NeedsFloorChange(true, Height) && NoProgress >= 8.0f;
    }

    static constexpr float LootCost(float Distance, float HeightDelta)
    {
        // Allow steps and the height of the pawn. Changing floors usually means a detour.
        const float Height = HeightDelta < 0.0f ? -HeightDelta : HeightDelta;
        return Distance + (Height > 150.0f ? (Height - 150.0f) * 1.5f : 0.0f);
    }

    static constexpr bool WantsAccessRamp(float Rise, float Distance, float LevelHeight)
    {
        // Leave room to get onto the ramp. A target directly overhead needs stairs or a ceiling exit.
        return Rise > 250.0f && Rise <= 2.0f * LevelHeight + 100.0f && Distance >= 250.0f && Distance <= 1400.0f;
    }

    static constexpr bool NeedsUpperRamp(bool bEnabled, float Rise, float LevelHeight)
    {
        // One piece reaches one building level plus a small step.
        return !bEnabled || Rise > LevelHeight + 60.0f;
    }

    static constexpr bool StopAfterBlockedPiece(bool bEnabled, bool bClimbing, bool bRamp)
    {
        return bEnabled && bClimbing && bRamp;
    }

    static constexpr float PushRange(float Preferred, float Skill, float HealthAndShield, bool bCloseWeapon, bool bReady)
    {
        // Keep the normal range for wounded bots. Never move a short-range weapon's sweet spot further away.
        if (!bCloseWeapon || !bReady || HealthAndShield < 75.0f || Skill < 2000.0f || Preferred <= 800.0f)
        {
            return Preferred;
        }
        const float Closer = Preferred * (Skill >= 2600.0f ? 0.8f : 0.9f);
        return Closer < 800.0f ? 800.0f : Closer;
    }

    static constexpr bool OpeningHit(float Damage, bool bShieldBroken)
    {
        return Damage >= 25.0f || (Damage > 0.0f && bShieldBroken);
    }

    static constexpr float PressRange(float Preferred, float Skill, float Health, float SinceHit, float SinceHurt,
        bool bCloseWeapon, bool bRifle, int32_t Loaded, bool bReady)
    {
        // Leave enough in the magazine for the next peek. Counterfire ends the opportunity.
        if (!bReady || (!bCloseWeapon && !bRifle) || Loaded < (bRifle ? 6 : 2) || Skill < 900.0f || Health < 90.0f
            || SinceHit < 0.0f || SinceHit > 2.5f || SinceHurt < 1.0f || SinceHurt <= SinceHit)
        {
            return Preferred;
        }
        const float Limit = bRifle ? (Skill >= 2000.0f ? 1450.0f : 1850.0f) : (Skill >= 2000.0f ? 700.0f : 950.0f);
        return Limit < Preferred ? Limit : Preferred;
    }

    static constexpr bool RepeatedStormDetour(int32_t GiveUps, bool bInStorm, float Age, float Distance)
    {
        // The usual 20 m stuck area resets on the longer detours. Count returns to the
        // obstacle using GiveUp's own 60 s / 25 m window (CoreV2 fb2a7eb3).
        return GiveUps >= (bInStorm ? 3 : 5) && Age >= 0.0f && Age < 60.0f && Distance < 2500.0f;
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


// One protected 90-degree turn. Approach along the smaller horizontal component,
// then face the enemy along the dominant one from the newly built landing.
struct FCoreChapterOneRampTurn
{
    int32_t Entry = -1;
    int32_t Exit = -1;

    static constexpr bool CanStart(float Skill, float Health, float Rise, float LevelHeight, int32_t Materials, int32_t Cost)
    {
        // Two walls and a ramp per flight, plus the single connecting floor.
        return Skill >= 2600.0f && Health >= 75.0f && Rise >= 1.5f * LevelHeight && Materials >= 7 * Cost;
    }

    static constexpr FCoreChapterOneRampTurn Plan(float X, float Y)
    {
        const float AcrossX = X < 0.0f ? -X : X;
        const float AcrossY = Y < 0.0f ? -Y : Y;
        const int32_t AxisX = X >= 0.0f ? 0 : 2;
        const int32_t AxisY = Y >= 0.0f ? 1 : 3;
        return AcrossX >= AcrossY ? FCoreChapterOneRampTurn{ AxisY, AxisX } : FCoreChapterOneRampTurn{ AxisX, AxisY };
    }

    constexpr bool TurnsRight() const { return (Entry + 1) % 4 == Exit; }

    static constexpr bool OnLanding(float Along, float Side, float HeightAboveFloor, float Width)
    {
        return Along >= Width * 1.5f && Along < Width * 2.0f && Side < Width * 0.5f
            && HeightAboveFloor >= 0.0f && HeightAboveFloor <= 180.0f;
    }
};

// A POI's room counts chests and weapons. Reserve the party in one go, even if its bots
// are interleaved with another party in the aircraft list.
struct FCoreChapterOneLanding
{
    static constexpr bool Enabled(bool bChapterOne, int32_t Teams, int32_t TeamSize, bool bHotDrop)
    {
        return bChapterOne && Teams >= 2 && TeamSize >= 1 && !bHotDrop;
    }

    static constexpr float Weight(int32_t Room, int32_t Taken, int32_t Party, int32_t FriendlySquads, bool bSolo)
    {
        const int32_t Free = Room - Taken;
        if (Free < Party)
        {
            return 0.0f;
        }
        // Solos lean towards unoccupied spots. Large teams spread their squads across the map.
        const float Spread = static_cast<float>(1 + FriendlySquads);
        const float FirstPick = bSolo && Taken == 0 ? 1.5f : 1.0f;
        return static_cast<float>(Free) * FirstPick / (Spread * Spread);
    }

    static constexpr bool PreferFallback(int32_t Room, int32_t Taken, int32_t OtherRoom, int32_t OtherTaken, int32_t Party)
    {
        // No spot fits. Arm as many as possible, then compare projected crowding.
        const int32_t Free = Room > Taken ? Room - Taken : 0;
        const int32_t OtherFree = OtherRoom > OtherTaken ? OtherRoom - OtherTaken : 0;
        if (Free != OtherFree)
        {
            return Free > OtherFree;
        }
        // POIs with only non-weapon loot cannot arm anyone, however empty they look.
        if (Room == 0 || OtherRoom == 0)
        {
            return Room != OtherRoom ? Room > OtherRoom : Taken < OtherTaken;
        }
        return (Taken + Party) * OtherRoom < (OtherTaken + Party) * Room;
    }

    static constexpr float DropCost(float ToLeader, float NearestMate, int32_t SquadSize)
    {
        // Like the human-led drop, use horizontal spacing. Never chase perfect separation across town.
        const float Spacing = SquadSize <= 2 ? 1500.0f : 1800.0f;
        return ToLeader + (NearestMate < Spacing ? 2.0f * (Spacing - NearestMate) : 0.0f);
    }
};

// A snapshot for one loot search. Chapter 1 exposes loot positions, not a house ID.
// A squad has at most three teammates. All floors share a footprint, not a reservation.
struct FCoreChapterOneLootAreas
{
    struct FArea
    {
        const void* Object;
        float X;
        float Y;
    };
    static constexpr int32_t MaxAreas = 3;
    FArea Areas[MaxAreas] = {};
    int32_t Count = 0;

    static constexpr bool IsActive(float Now, float LastPursuit, bool bStanding)
    {
        return bStanding && Now >= LastPursuit && Now - LastPursuit <= 1.0f;
    }

    void Add(const void* Object, float X, float Y)
    {
        if (Count < MaxAreas)
        {
            Areas[Count++] = { Object, X, Y };
        }
    }

    bool Taken(const void* Object) const
    {
        for (int32_t Index = 0; Index < Count; ++Index)
        {
            if (Object && Areas[Index].Object == Object)
            {
                return true;
            }
        }
        return false;
    }

    float Cost(float Base, float Distance, float X, float Y, float Range, float RangeScale = 1.0f, bool bArmed = true) const
    {
        // Never delay an unarmed bot or leave loot within a few steps. A soft preference
        // keeps a shared building usable when the other houses are empty or unsafe.
        if (!bArmed || Distance <= 350.0f || Count == 0)
        {
            return Base;
        }
        constexpr float RadiusSquared = 1500.0f * 1500.0f;
        float Nearest = RadiusSquared;
        for (int32_t Index = 0; Index < Count; ++Index)
        {
            const float DX = X - Areas[Index].X;
            const float DY = Y - Areas[Index].Y;
            const float Squared = DX * DX + DY * DY;
            if (Squared < Nearest)
            {
                Nearest = Squared;
            }
        }
        // A short search can cache distant loot for a later goal. Do not push an in-range
        // choice past the cheapest out-of-range one (chests use 80% of horizontal distance).
        const float Limit = Range * RangeScale - 1.0f;
        const float Ranked = Base + 1400.0f * (1.0f - Nearest / RadiusSquared);
        return Limit <= Base ? Base : Ranked < Limit ? Ranked : Limit;
    }
};

// Draw without replacement. A changed roster can keep its existing assignments up to each quota.
struct FCoreChapterOneSkillPool
{
    static constexpr int32_t NumBands = 4;
    int32_t Remaining[NumBands] = {};

    explicit FCoreChapterOneSkillPool(int32_t Count)
    {
        constexpr int32_t Percent[NumBands] = { 20, 50, 25, 5 };
        static_assert(Percent[0] + Percent[1] + Percent[2] + Percent[3] == 100);
        int32_t Fractions[NumBands] = {};
        int32_t Left = Count;
        for (int32_t Band = 0; Band < NumBands; ++Band)
        {
            Remaining[Band] = Count * Percent[Band] / 100;
            Fractions[Band] = Count * Percent[Band] % 100;
            Left -= Remaining[Band];
        }
        // Largest remainders, with a stable tie break for small lobbies.
        while (Left-- > 0)
        {
            int32_t Best = 0;
            for (int32_t Band = 1; Band < NumBands; ++Band)
            {
                if (Fractions[Band] > Fractions[Best])
                {
                    Best = Band;
                }
            }
            ++Remaining[Best];
            Fractions[Best] = -1;
        }
    }

    bool Take(int32_t Band)
    {
        if (Band < 0 || Band >= NumBands || Remaining[Band] <= 0)
        {
            return false;
        }
        --Remaining[Band];
        return true;
    }

    int32_t Draw(uint32_t Roll)
    {
        int32_t Total = 0;
        for (int32_t Slots : Remaining)
        {
            Total += Slots;
        }
        if (Total <= 0)
        {
            return -1;
        }
        int32_t Slot = static_cast<int32_t>(Roll % static_cast<uint32_t>(Total));
        for (int32_t Band = 0; Band < NumBands; ++Band)
        {
            if (Slot < Remaining[Band])
            {
                --Remaining[Band];
                return Band;
            }
            Slot -= Remaining[Band];
        }
        return -1;
    }

    static int32_t Level(int32_t Band, int32_t Base, uint32_t Roll)
    {
        if (Band < 0 || Band >= NumBands)
        {
            return Base;
        }
        // At the panel default of 5: 2-3, 4-6, 7-8, 9-10. The panel shifts the whole lobby.
        constexpr int32_t Offset[NumBands] = { -3, -1, 2, 4 };
        const int32_t Value = Base + Offset[Band] + static_cast<int32_t>(Roll % (Band == 1 ? 3u : 2u));
        return Value < 1 ? 1 : Value > 10 ? 10 : Value;
    }
};

// A squadmate running to a revive holds a short claim only while making progress.
struct FCoreChapterOneReviveApproach
{
    float BestCost = -1.0f;
    float LastProgress = -1.0f;
    float LastStep = -1.0f;

    static constexpr bool CanBox(bool bStorm, float Height, float TimeToBleedOut, float BuildTime)
    {
        // The interaction pauses bleeding. Leave time to get back into reach after placing the walls.
        return !bStorm && Height >= -150.0f && Height <= 150.0f && TimeToBleedOut > BuildTime + 2.0f;
    }

    static constexpr bool UsePartialCover(int32_t Walls, bool bRescue, bool bFrontWall, float SinceSight)
    {
        // With only one or two walls, protect the last known firing angle or start the revive now.
        return bRescue && Walls > 0 && Walls < 3 && bFrontWall && SinceSight >= 0.0f && SinceSight <= 8.0f;
    }

    static constexpr bool InWall(float Across, float Along, float Height, float Width, float LevelHeight, float Clearance)
    {
        return Height >= 0.0f && Height <= LevelHeight && Across > -Clearance && Across < Clearance
            && Along > -Width * 0.5f - Clearance && Along < Width * 0.5f + Clearance;
    }

    static constexpr bool InsideBox(float X, float Y, float Width)
    {
        return X >= 0.0f && X < Width && Y >= 0.0f && Y < Width;
    }

    static constexpr bool Interrupt(bool bInProgress, bool bRecentlyHit, bool bVisibleStandingEnemy, bool bEnemyNear)
    {
        // Wait for a clear opening. Once hands are on the revive, a distant sighting
        // alone should not throw away the interaction and its elapsed time.
        return bRecentlyHit || (bVisibleStandingEnemy && (!bInProgress || bEnemyNear));
    }

    static constexpr bool PreferRescue(bool bEnabled, float AllyDistance, float EngageRange)
    {
        return bEnabled && AllyDistance < EngageRange;
    }

    static constexpr float Cost(float Horizontal, float HeightDelta, bool bBlocked = false)
    {
        const float Height = HeightDelta < 0.0f ? -HeightDelta : HeightDelta;
        // A helper on the other side of a wall still needs to find a way around it.
        return Horizontal + (Height > 200.0f ? Height : 0.0f) + (bBlocked ? 500.0f : 0.0f);
    }

    static constexpr bool GiveWayAtWall(bool bBlocked, float NoProgress)
    {
        return bBlocked && NoProgress >= 3.0f;
    }

    void Observe(float Now, float Distance)
    {
        if (BestCost < 0.0f || Distance <= BestCost - 75.0f)
        {
            BestCost = Distance;
            LastProgress = Now;
        }
        LastStep = Now;
    }

    bool Active(float Now) const
    {
        return BestCost >= 0.0f && Now >= LastStep && Now - LastStep <= 1.0f && Now - LastProgress < 3.0f;
    }

    static constexpr bool YieldTo(float Mine, float Other, bool bAlreadyOnMyWay, int32_t MyIndex, int32_t OtherIndex)
    {
        // Someone already in reach can help immediately. Otherwise avoid swapping for small changes.
        if ((Mine <= 180.0f) != (Other <= 180.0f))
        {
            return Other <= 180.0f;
        }
        if (Mine + 400.0f < Other || Other + 400.0f < Mine)
        {
            return Other < Mine;
        }
        return !bAlreadyOnMyWay || OtherIndex < MyIndex;
    }
};

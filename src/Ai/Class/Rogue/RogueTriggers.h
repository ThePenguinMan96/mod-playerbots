/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#ifndef _PLAYERBOT_ROGUETRIGGERS_H
#define _PLAYERBOT_ROGUETRIGGERS_H

#include "GenericTriggers.h"

class PlayerbotAI;

class KickInterruptSpellTrigger : public InterruptSpellTrigger
{
public:
    KickInterruptSpellTrigger(PlayerbotAI* botAI) : InterruptSpellTrigger(botAI, "kick") {}
};

class SliceAndDiceTrigger : public BuffTrigger
{
public:
    SliceAndDiceTrigger(PlayerbotAI* botAI) : BuffTrigger(botAI, "slice and dice") {}
};

class HungerForBloodTrigger : public BuffTrigger
{
public:
    HungerForBloodTrigger(PlayerbotAI* botAI) : BuffTrigger(botAI, "hunger for blood") {}
};

class AdrenalineRushTrigger : public BoostTrigger
{
public:
    AdrenalineRushTrigger(PlayerbotAI* botAI) : BoostTrigger(botAI, "adrenaline rush") {}

    // bool isPossible();
};

class BladeFlurryTrigger : public BoostTrigger
{
public:
    BladeFlurryTrigger(PlayerbotAI* botAI) : BoostTrigger(botAI, "blade flurry") {}
};

class KillingSpreeTrigger : public BoostTrigger
{
public:
    KillingSpreeTrigger(PlayerbotAI* botAI) : BoostTrigger(botAI, "killing spree") {}
};

class EviscerationExecuteTrigger : public Trigger
{
public:
    EviscerationExecuteTrigger(PlayerbotAI* botAI) : Trigger(botAI, "eviscerate execute") {}
    bool IsActive() override;
};

class RuptureTrigger : public DebuffTrigger
{
public:
    RuptureTrigger(PlayerbotAI* botAI) : DebuffTrigger(botAI, "rupture", 1, true) {}
};

class ExposeArmorTrigger : public DebuffTrigger
{
public:
    ExposeArmorTrigger(PlayerbotAI* botAI) : DebuffTrigger(botAI, "expose armor") {}
    virtual bool IsActive() override;
};

class KickInterruptEnemyHealerSpellTrigger : public InterruptEnemyHealerTrigger
{
public:
    KickInterruptEnemyHealerSpellTrigger(PlayerbotAI* botAI) : InterruptEnemyHealerTrigger(botAI, "kick") {}
};

class InStealthTrigger : public HasAuraTrigger
{
public:
    InStealthTrigger(PlayerbotAI* botAI) : HasAuraTrigger(botAI, "stealth") {}
};

class NoStealthTrigger : public HasNoAuraTrigger
{
public:
    NoStealthTrigger(PlayerbotAI* botAI) : HasNoAuraTrigger(botAI, "stealth") {}
};

class UnstealthTrigger : public BuffTrigger
{
public:
    UnstealthTrigger(PlayerbotAI* botAI) : BuffTrigger(botAI, "stealth", 3) {}

    bool IsActive() override;
};

class StealthTrigger : public Trigger
{
public:
    StealthTrigger(PlayerbotAI* botAI) : Trigger(botAI, "stealth") {}

    bool IsActive() override;
};

class StealthBreakTrigger : public Trigger
{
public:
    StealthBreakTrigger(PlayerbotAI* botAI) : Trigger(botAI, "stealth break") {}

    bool IsActive() override;
};

class ReachSapTargetTrigger : public Trigger
{
public:
    ReachSapTargetTrigger(PlayerbotAI* botAI) : Trigger(botAI, "reach sap target") {}

    bool IsActive() override;
};

class SapTrigger : public HasCcTargetTrigger
{
public:
    SapTrigger(PlayerbotAI* botAI) : HasCcTargetTrigger(botAI, "sap") {}

    bool IsActive() override;
};

class BlindCcTrigger : public HasCcTargetTrigger
{
public:
    BlindCcTrigger(PlayerbotAI* botAI) : HasCcTargetTrigger(botAI, "blind") {}

    bool IsActive() override;
};

class GougeCcTrigger : public HasCcTargetTrigger
{
public:
    GougeCcTrigger(PlayerbotAI* botAI) : HasCcTargetTrigger(botAI, "gouge") {}

    bool IsActive() override;
};

class DismantleTrigger : public DebuffTrigger
{
public:
    DismantleTrigger(PlayerbotAI* botAI) : DebuffTrigger(botAI, "dismantle") {}
};

class SprintTrigger : public BuffTrigger
{
public:
    SprintTrigger(PlayerbotAI* botAI) : BuffTrigger(botAI, "sprint", 3) {}

    bool IsPossible();
    bool IsActive() override;
};

class MainHandWeaponNoEnchantTrigger : public BuffTrigger
{
public:
    MainHandWeaponNoEnchantTrigger(PlayerbotAI* ai) : BuffTrigger(ai, "main hand", 1) {}
    virtual bool IsActive();
};

class OffHandWeaponNoEnchantTrigger : public BuffTrigger
{
public:
    OffHandWeaponNoEnchantTrigger(PlayerbotAI* ai) : BuffTrigger(ai, "off hand", 1) {}
    virtual bool IsActive();
};

class TricksOfTheTradeOnMainTankTrigger : public BuffOnMainTankTrigger
{
public:
    TricksOfTheTradeOnMainTankTrigger(PlayerbotAI* ai) : BuffOnMainTankTrigger(ai, "tricks of the trade", true) {}
};

class TricksOfTradeDpsTrigger : public Trigger
{
public:
    TricksOfTradeDpsTrigger(PlayerbotAI* ai) : Trigger(ai, "tricks of the trade on dps") {}

    bool IsActive() override;
};

// --- Weapon needs specific poison triggers ---

class Item;

class WeaponNeedsPoisonTrigger : public Trigger
{
public:
    WeaponNeedsPoisonTrigger(PlayerbotAI* ai, std::string const& name,
                              std::string const& poisonBase, uint8 slot)
        : Trigger(ai, name), _poisonBase(poisonBase), _slot(slot) {}

    bool IsActive() override;

private:
    std::string _poisonBase;
    uint8       _slot;

    std::vector<Item*> FindPoison();
};

// MH poison triggers
class MainHandNeedsInstantPoisonTrigger : public WeaponNeedsPoisonTrigger {
public:
    MainHandNeedsInstantPoisonTrigger(PlayerbotAI* ai)
        : WeaponNeedsPoisonTrigger(ai, "main hand needs instant poison", "Instant Poison", EQUIPMENT_SLOT_MAINHAND) {}
};

class MainHandNeedsDeadlyPoisonTrigger : public WeaponNeedsPoisonTrigger {
public:
    MainHandNeedsDeadlyPoisonTrigger(PlayerbotAI* ai)
        : WeaponNeedsPoisonTrigger(ai, "main hand needs deadly poison", "Deadly Poison", EQUIPMENT_SLOT_MAINHAND) {}
};

class MainHandNeedsWoundPoisonTrigger : public WeaponNeedsPoisonTrigger {
public:
    MainHandNeedsWoundPoisonTrigger(PlayerbotAI* ai)
        : WeaponNeedsPoisonTrigger(ai, "main hand needs wound poison", "Wound Poison", EQUIPMENT_SLOT_MAINHAND) {}
};

class MainHandNeedsCripplingPoisonTrigger : public WeaponNeedsPoisonTrigger {
public:
    MainHandNeedsCripplingPoisonTrigger(PlayerbotAI* ai)
        : WeaponNeedsPoisonTrigger(ai, "main hand needs crippling poison", "Crippling Poison", EQUIPMENT_SLOT_MAINHAND) {}
};

class MainHandNeedsMindNumbingPoisonTrigger : public WeaponNeedsPoisonTrigger {
public:
    MainHandNeedsMindNumbingPoisonTrigger(PlayerbotAI* ai)
        : WeaponNeedsPoisonTrigger(ai, "main hand needs mind numbing poison", "Mind-Numbing Poison", EQUIPMENT_SLOT_MAINHAND) {}
};

class MainHandNeedsAnestheticPoisonTrigger : public WeaponNeedsPoisonTrigger {
public:
    MainHandNeedsAnestheticPoisonTrigger(PlayerbotAI* ai)
        : WeaponNeedsPoisonTrigger(ai, "main hand needs anesthetic poison", "Anesthetic Poison", EQUIPMENT_SLOT_MAINHAND) {}
};

// OH poison triggers
class OffHandNeedsInstantPoisonTrigger : public WeaponNeedsPoisonTrigger {
public:
    OffHandNeedsInstantPoisonTrigger(PlayerbotAI* ai)
        : WeaponNeedsPoisonTrigger(ai, "off hand needs instant poison", "Instant Poison", EQUIPMENT_SLOT_OFFHAND) {}
};

class OffHandNeedsDeadlyPoisonTrigger : public WeaponNeedsPoisonTrigger {
public:
    OffHandNeedsDeadlyPoisonTrigger(PlayerbotAI* ai)
        : WeaponNeedsPoisonTrigger(ai, "off hand needs deadly poison", "Deadly Poison", EQUIPMENT_SLOT_OFFHAND) {}
};

class OffHandNeedsWoundPoisonTrigger : public WeaponNeedsPoisonTrigger {
public:
    OffHandNeedsWoundPoisonTrigger(PlayerbotAI* ai)
        : WeaponNeedsPoisonTrigger(ai, "off hand needs wound poison", "Wound Poison", EQUIPMENT_SLOT_OFFHAND) {}
};

class OffHandNeedsCripplingPoisonTrigger : public WeaponNeedsPoisonTrigger {
public:
    OffHandNeedsCripplingPoisonTrigger(PlayerbotAI* ai)
        : WeaponNeedsPoisonTrigger(ai, "off hand needs crippling poison", "Crippling Poison", EQUIPMENT_SLOT_OFFHAND) {}
};

class OffHandNeedsMindNumbingPoisonTrigger : public WeaponNeedsPoisonTrigger {
public:
    OffHandNeedsMindNumbingPoisonTrigger(PlayerbotAI* ai)
        : WeaponNeedsPoisonTrigger(ai, "off hand needs mind numbing poison", "Mind-Numbing Poison", EQUIPMENT_SLOT_OFFHAND) {}
};

class OffHandNeedsAnestheticPoisonTrigger : public WeaponNeedsPoisonTrigger {
public:
    OffHandNeedsAnestheticPoisonTrigger(PlayerbotAI* ai)
        : WeaponNeedsPoisonTrigger(ai, "off hand needs anesthetic poison", "Anesthetic Poison", EQUIPMENT_SLOT_OFFHAND) {}
};

class ThistleTeaTrigger : public Trigger
{
public:
    ThistleTeaTrigger(PlayerbotAI* botAI) : Trigger(botAI, "thistle tea") {}

    bool IsActive() override;
};

class DistractTrigger : public Trigger
{
public:
    DistractTrigger(PlayerbotAI* botAI) : Trigger(botAI, "distract") {}

    bool IsActive() override;
};

class PremeditationTrigger : public SpellNoCooldownTrigger
{
public:
    PremeditationTrigger(PlayerbotAI* botAI) : SpellNoCooldownTrigger(botAI, "premeditation") {}

    bool IsActive() override;
};

class ShadowstepTrigger : public Trigger
{
public:
    ShadowstepTrigger(PlayerbotAI* botAI) : Trigger(botAI, "shadowstep") {}

    bool IsActive() override;
};

class ReachSapCommandTargetTrigger : public Trigger
{
public:
    ReachSapCommandTargetTrigger(PlayerbotAI* botAI) : Trigger(botAI, "reach sap command target") {}

    bool IsActive() override;
};

class SapCommandTrigger : public Trigger
{
public:
    SapCommandTrigger(PlayerbotAI* botAI) : Trigger(botAI, "sap command") {}

    bool IsActive() override;
};

class MissingBleedAndHFBTrigger : public Trigger
{
public:
    MissingBleedAndHFBTrigger(PlayerbotAI* botAI) : Trigger(botAI, "missing bleed and hfb") {}
    bool IsActive() override;
};


#endif

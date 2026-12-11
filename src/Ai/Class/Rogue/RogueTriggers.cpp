/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#include "RogueTriggers.h"

#include "GenericTriggers.h"
#include "Playerbots.h"
#include "ServerFacade.h"
#include "SpellMgr.h"

namespace
{
constexpr uint32 SPELL_STEALTH = 1784;
constexpr uint32 SPELL_SPRINT_RANK_1 = 2983;
constexpr uint32 SPELL_TRICKS_OF_THE_TRADE = 57934;
}

// bool AdrenalineRushTrigger::isPossible()
// {
//     return !botAI->HasAura("stealth", bot);
// }

bool UnstealthTrigger::IsActive()
{
    if (!botAI->HasAura("stealth", bot))
        return false;

    return botAI->HasAura("stealth", bot) && !AI_VALUE(uint8, "attacker count") &&
           (AI_VALUE2(bool, "moving", "self target") &&
            ((botAI->GetMaster() &&
              ServerFacade::instance().IsDistanceGreaterThan(AI_VALUE2(float, "distance", "group leader"), 10.0f) &&
              AI_VALUE2(bool, "moving", "group leader")) ||
             !AI_VALUE(uint8, "attacker count")));
}

bool StealthBreakTrigger::IsActive()
{
    if (!botAI->HasAura("stealth", bot) || bot->IsInCombat())
        return false;

    if (!botAI->GetMaster())
        return false;

    return ServerFacade::instance().IsDistanceGreaterThan(
        AI_VALUE2(float, "distance", "group leader"), 25.0f);
}

bool ReachSapTargetTrigger::IsActive()
{
    if (!botAI->HasAura("stealth", bot) || bot->IsInCombat())
        return false;

    Unit* ccTarget = context->GetValue<Unit*>("rti cc target")->Get();
    if (!ccTarget)
        return false;

    return !botAI->HasAura("sap", ccTarget);
}

bool StealthTrigger::IsActive()
{
    if (bot->HasAura(SPELL_STEALTH) || bot->IsInCombat() || bot->HasSpellCooldown(SPELL_STEALTH))
        return false;

    float distance = 30.f;

    Unit* target = AI_VALUE(Unit*, "enemy player target");
    if (target && !target->IsInWorld())
    {
        return false;
    }
    if (!target)
        target = AI_VALUE(Unit*, "grind target");

    if (!target)
        target = AI_VALUE(Unit*, "dps target");

    if (!target)
        return false;

    if (target && target->GetVictim())
        distance -= 10;

    if (target->isMoving() && target->GetVictim())
        distance -= 10;

    if (bot->InBattleground())
        distance += 15;

    if (bot->InArena())
        distance += 15;

    return target && ServerFacade::instance().GetDistance2d(bot, target) < distance;
}

bool SprintTrigger::IsPossible() { return bot->HasSpell(SPELL_SPRINT_RANK_1); }

bool SprintTrigger::IsActive()
{
    if (bot->HasSpellCooldown(SPELL_SPRINT_RANK_1))
        return false;

    float distance = botAI->GetMaster() ? 45.0f : 35.0f;
    if (botAI->HasAura("stealth", bot))
        distance -= 10;

    bool targeted = false;

    Unit* dps = AI_VALUE(Unit*, "dps target");
    Unit* enemyPlayer = AI_VALUE(Unit*, "enemy player target");

    if (enemyPlayer && !enemyPlayer->IsInWorld())
    {
        return false;
    }
    if (dps)
        targeted = (dps == AI_VALUE(Unit*, "current target"));

    if (enemyPlayer && !targeted)
        targeted = (enemyPlayer == AI_VALUE(Unit*, "current target"));

    if (!targeted)
        return false;

    if ((dps && dps->IsInCombat()) || enemyPlayer)
        distance -= 10;

    return AI_VALUE2(bool, "moving", "self target") &&
           (AI_VALUE2(bool, "moving", "dps target") || AI_VALUE2(bool, "moving", "enemy player target")) && targeted &&
           (ServerFacade::instance().IsDistanceGreaterThan(AI_VALUE2(float, "distance", "dps target"), distance) ||
            ServerFacade::instance().IsDistanceGreaterThan(AI_VALUE2(float, "distance", "enemy player target"), distance));
}

bool SapTrigger::IsActive()
{
    Unit* rtiCcTarget = context->GetValue<Unit*>("rti cc target")->Get();
    if (!rtiCcTarget)
        return false;

    if (botAI->HasAura("blind", rtiCcTarget) || botAI->HasAura("gouge", rtiCcTarget))
        return false;

    Unit* ccTarget = context->GetValue<Unit*>("cc target", "sap")->Get();
    if (ccTarget && ccTarget == rtiCcTarget)
        return HasCcTargetTrigger::IsActive();

    return botAI->CanCastSpell("sap", rtiCcTarget);
}

bool BlindCcTrigger::IsActive()
{
    Unit* rtiCcTarget = context->GetValue<Unit*>("rti cc target")->Get();
    if (!rtiCcTarget)
        return false;

    if (botAI->HasAura("sap", rtiCcTarget) || botAI->HasAura("gouge", rtiCcTarget))
        return false;

    Unit* ccTarget = context->GetValue<Unit*>("cc target", "blind")->Get();
    if (ccTarget && ccTarget == rtiCcTarget)
        return HasCcTargetTrigger::IsActive();

    return botAI->CanCastSpell("blind", rtiCcTarget);
}

bool GougeCcTrigger::IsActive()
{
    Unit* rtiCcTarget = context->GetValue<Unit*>("rti cc target")->Get();
    if (!rtiCcTarget)
        return false;

    if (botAI->HasAura("sap", rtiCcTarget) || botAI->HasAura("blind", rtiCcTarget) || botAI->HasAura("gouge", rtiCcTarget))
        return false;

    Unit* ccTarget = context->GetValue<Unit*>("cc target", "gouge")->Get();
    if (ccTarget && ccTarget == rtiCcTarget)
        return HasCcTargetTrigger::IsActive();

    return botAI->CanCastSpell("gouge", rtiCcTarget);
}

bool ExposeArmorTrigger::IsActive()
{
    Unit* target = AI_VALUE(Unit*, "current target");
    return DebuffTrigger::IsActive() && !botAI->HasAura("sunder armor", target, false, false, -1, true) &&
           AI_VALUE2(uint8, "combo", "current target") <= 3;
}

bool MainHandWeaponNoEnchantTrigger::IsActive()
{
    Item* const itemForSpell = bot->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND);
    if (!itemForSpell)
        return false;
    uint32 enchantId = itemForSpell->GetEnchantmentId(TEMP_ENCHANTMENT_SLOT);
    if (!enchantId)
        return true;
    return itemForSpell->GetEnchantmentDuration(TEMP_ENCHANTMENT_SLOT) < 15u * 60u * 1000u;
}

bool OffHandWeaponNoEnchantTrigger::IsActive()
{
    Item* const itemForSpell = bot->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_OFFHAND);
    if (!itemForSpell)
        return false;
    uint32 enchantId = itemForSpell->GetEnchantmentId(TEMP_ENCHANTMENT_SLOT);
    if (!enchantId)
        return true;
    return itemForSpell->GetEnchantmentDuration(TEMP_ENCHANTMENT_SLOT) < 15u * 60u * 1000u;
}

bool ThistleTeaTrigger::IsActive()
{
    if (bot->GetPower(POWER_ENERGY) >= 30)
        return false;

    std::vector<Item*> items = AI_VALUE2(std::vector<Item*>, "inventory items", "thistle tea");
    if (items.empty())
        return false;

    Item* tea = items.front();
    for (uint8 i = 0; i < MAX_ITEM_PROTO_SPELLS; ++i)
    {
        uint32 spellId = tea->GetTemplate()->Spells[i].SpellId;
        if (spellId > 0 && !botAI->CanCastSpell(spellId, bot, false, nullptr, tea))
            return false;
    }

    return true;
}

bool DistractTrigger::IsActive()
{
    if (!botAI->HasAura("stealth", bot))
        return false;

    Unit* sapTarget = context->GetValue<Unit*>("sap command target")->Get();
    if (sapTarget)
        return !AI_VALUE2(bool, "behind", "sap command target");

    Unit* ccTarget = context->GetValue<Unit*>("rti cc target")->Get();
    if (ccTarget)
        return !AI_VALUE2(bool, "behind", "rti cc target");

    Unit* target = AI_VALUE(Unit*, "current target");
    if (!target)
        return false;

    return !AI_VALUE2(bool, "behind", "current target");
}

bool ReachSapCommandTargetTrigger::IsActive()
{
    if (!botAI->HasAura("stealth", bot) || bot->IsInCombat())
        return false;

    Unit* sapTarget = context->GetValue<Unit*>("sap command target")->Get();
    if (!sapTarget || !sapTarget->IsAlive() || sapTarget->IsInCombat())
        return false;

    return !botAI->HasAura("sap", sapTarget);
}

bool SapCommandTrigger::IsActive()
{
    Unit* sapTarget = context->GetValue<Unit*>("sap command target")->Get();
    if (!sapTarget)
        return false;

    if (!sapTarget->IsAlive() || sapTarget->IsInCombat() || bot->IsInCombat())
    {
        context->GetValue<Unit*>("sap command target")->Set(nullptr);
        return false;
    }

    if (botAI->HasAura("sap", sapTarget))
    {
        context->GetValue<Unit*>("sap command target")->Set(nullptr);
        return false;
    }

    return true;
}

bool PremeditationTrigger::IsActive()
{
    if (!SpellNoCooldownTrigger::IsActive())
        return false;

    Unit* target = AI_VALUE(Unit*, "current target");
    if (!target || !target->IsAlive())
        return false;

    return AI_VALUE2(uint8, "combo", "current target") < 4;
}

bool ShadowstepTrigger::IsActive()
{
    Unit* target = AI_VALUE(Unit*, "current target");
    if (!target || !target->IsAlive())
        return false;

    return ServerFacade::instance().IsDistanceGreaterThan(
        AI_VALUE2(float, "distance", "current target"),
        sPlayerbotAIConfig.meleeDistance + sPlayerbotAIConfig.contactDistance);
}

// --- WeaponNeedsPoisonTrigger ---

std::vector<Item*> WeaponNeedsPoisonTrigger::FindPoison()
{
    static std::vector<std::string> const suffixes = {" IX", " VIII", " VII", " VI", " V", " IV", " III", " II", ""};
    for (std::string const& suffix : suffixes)
    {
        std::vector<Item*> items = AI_VALUE2(std::vector<Item*>, "inventory items", _poisonBase + suffix);
        if (!items.empty())
            return items;
    }
    return {};
}

bool WeaponNeedsPoisonTrigger::IsActive()
{
    Item* const weapon = bot->GetItemByPos(INVENTORY_SLOT_BAG_0, _slot);
    if (!weapon)
        return false;

    uint32 const enchantId = weapon->GetEnchantmentId(TEMP_ENCHANTMENT_SLOT);

    // No enchant at all — apply immediately
    if (!enchantId)
        return true;

    // Nearly expired — reapply proactively
    if (weapon->GetEnchantmentDuration(TEMP_ENCHANTMENT_SLOT) < 15u * 60u * 1000u)
        return true;

    // Has a valid enchant — fire only if it's the wrong poison type
    std::vector<Item*> const poisons = FindPoison();
    if (poisons.empty())
        return false;

    ItemTemplate const* proto = poisons.front()->GetTemplate();
    for (uint8 i = 0; i < MAX_ITEM_PROTO_SPELLS; ++i)
    {
        if (proto->Spells[i].SpellTrigger != ITEM_SPELLTRIGGER_ON_USE)
            continue;
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(proto->Spells[i].SpellId);
        if (!spellInfo)
            continue;
        for (uint8 j = 0; j < MAX_SPELL_EFFECTS; ++j)
        {
            if (spellInfo->Effects[j].Effect == SPELL_EFFECT_ENCHANT_ITEM_TEMPORARY)
                return enchantId != spellInfo->Effects[j].MiscValue;
        }
    }
    return false;
}

bool EviscerationExecuteTrigger::IsActive()
{
    Unit* target = AI_VALUE(Unit*, "current target");
    if (!target || !target->IsAlive())
        return false;

    if (AI_VALUE2(uint8, "combo", "current target") < 1)
        return false;

    if (target->GetHealthPct() >= 25.0f)
        return false;

    if (target->GetHealth() >= 15000)
        return false;

    return true;
}


bool MissingBleedAndHFBTrigger::IsActive()
{
    if (botAI->HasAura("hunger for blood", bot))
        return false;

    Aura* snd = botAI->GetAura("slice and dice", bot);
    if (!snd || snd->GetDuration() < 10000)
        return false;

    Unit* target = AI_VALUE(Unit*, "current target");
    return target && !target->HasAuraWithMechanic(1 << MECHANIC_BLEED);
}

bool TricksOfTradeDpsTrigger::IsActive()
{
    if (bot->HasSpellCooldown(SPELL_TRICKS_OF_THE_TRADE))
        return false;

    Group* group = bot->GetGroup();
    if (!group)
        return false;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || member == bot || !member->IsAlive())
            continue;
        if (botAI->IsTank(member) || botAI->IsHeal(member))
            continue;
        if (!botAI->HasAura("tricks of the trade", member))
            return true;
    }
    return false;
}

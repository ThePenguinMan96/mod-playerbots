/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#include "RogueActions.h"

#include <cmath>
#include "Event.h"
#include "ObjectGuid.h"
#include "Player.h"
#include "PlayerbotAIConfig.h"
#include "Playerbots.h"

namespace
{
constexpr uint32 SPELL_WARSONG_FLAG = 23333;
constexpr uint32 SPELL_SILVERWING_FLAG = 23335;
constexpr uint32 SPELL_NETHERSTORM_FLAG = 34976;
}

bool CastStealthAction::isUseful()
{
    Unit* target = AI_VALUE(Unit*, "current target");
    if (target && bot->GetDistance(target) >= sPlayerbotAIConfig.spellDistance)
        return false;
    return true;
}

bool CastStealthAction::isPossible()
{
    // do not use with WSG flag or EYE flag
    return !bot->HasAura(SPELL_WARSONG_FLAG) && !bot->HasAura(SPELL_SILVERWING_FLAG) &&
           !bot->HasAura(SPELL_NETHERSTORM_FLAG);
}

bool UnstealthAction::Execute(Event /*event*/)
{
    botAI->RemoveAura("stealth");
    // botAI->ChangeStrategy("-stealth", BOT_STATE_COMBAT);

    return true;
}

bool CheckStealthAction::Execute(Event /*event*/)
{
    return true;
}

bool CastVanishAction::isUseful()
{
    // do not use with WSG flag or EYE flag
    return !bot->HasAura(SPELL_WARSONG_FLAG) && !bot->HasAura(SPELL_SILVERWING_FLAG) &&
           !bot->HasAura(SPELL_NETHERSTORM_FLAG);
}

bool CastEnvenomAction::isUseful()
{
    if (botAI->GetAura("envenom", bot))
        return false;

    Aura* snd = botAI->GetAura("slice and dice", bot);
    if (snd && snd->GetDuration() < 2000)
        return true;

    return AI_VALUE2(uint8, "energy", "self target") >= 80;
}

bool CastTricksOfTheTradeOnMainTankAction::isUseful()
{
    return CastSpellAction::isUseful() && AI_VALUE2(float, "distance", GetTargetName()) < 20.0f;
}

Unit* CastTricksOfTheTradeOnDpsAction::GetTarget()
{
    Group* group = bot->GetGroup();
    if (!group)
        return nullptr;

    for (GroupReference* ref = group->GetFirstMember(); ref; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member || member == bot || !member->IsAlive())
            continue;
        if (botAI->IsTank(member) || botAI->IsHeal(member))
            continue;
        if (!botAI->HasAura("tricks of the trade", member))
            return member;
    }
    return nullptr;
}

bool CastTricksOfTheTradeOnDpsAction::isPossible()
{
    return GetTarget() != nullptr && CastSpellAction::isPossible();
}

Value<Unit*>* CastBlindOnCcAction::GetTargetValue()
{
    return context->GetValue<Unit*>("rti cc target");
}

Value<Unit*>* CastGougeOnCcAction::GetTargetValue()
{
    return context->GetValue<Unit*>("rti cc target");
}

std::vector<Item*> UseRoguePoisonAction::FindPoison()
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

bool UseRoguePoisonAction::Execute(Event /*event*/)
{
    std::vector<Item*> items = FindPoison();
    if (items.empty())
        return false;
    Item* const targetWeapon = bot->GetItemByPos(INVENTORY_SLOT_BAG_0, _slot);
    return UseItem(*items.begin(), ObjectGuid::Empty, targetWeapon);
}

bool UseRoguePoisonAction::isPossible()
{
    return !FindPoison().empty();
}

bool UseThistleTeaAction::isUseful()
{
    return AI_VALUE2(bool, "combat", "self target");
}

bool CastDistractAction::isUseful()
{
    return botAI->HasAura("stealth", bot);
}

bool CastDistractAction::Execute(Event /*event*/)
{
    Unit* target = context->GetValue<Unit*>("sap command target")->Get();
    if (!target)
        target = context->GetValue<Unit*>("rti cc target")->Get();
    if (!target)
        target = AI_VALUE(Unit*, "current target");
    if (!target)
        return false;

    float angle = bot->GetAngle(target);
    float x = target->GetPositionX() + 4.0f * cosf(angle);
    float y = target->GetPositionY() + 4.0f * sinf(angle);
    float z = target->GetPositionZ();

    uint32 spellId = AI_VALUE2(uint32, "spell id", "distract");
    return botAI->CastSpell(spellId, x, y, z);
}

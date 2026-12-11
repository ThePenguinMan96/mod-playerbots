/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#ifndef _PLAYERBOT_ROGUECOMBOACTIONS_H
#define _PLAYERBOT_ROGUECOMBOACTIONS_H

#include "GenericSpellActions.h"

class PlayerbotAI;

constexpr uint32 SPELL_MUTILATE_RANK_1 = 1329;
constexpr uint32 SPELL_AMBUSH_RANK_1   = 8676;

class CastComboAction : public CastMeleeSpellAction
{
public:
    CastComboAction(PlayerbotAI* botAI, std::string const name) : CastMeleeSpellAction(botAI, name) {}

    bool isUseful() override;
};

class CastSinisterStrikeAction : public CastComboAction
{
public:
    CastSinisterStrikeAction(PlayerbotAI* botAI) : CastComboAction(botAI, "sinister strike") {}

    bool isUseful() override
    {
        if (bot->HasSpell(SPELL_MUTILATE_RANK_1))
            return false;
        return CastComboAction::isUseful();
    }
};

class CastMutilateAction : public CastComboAction
{
public:
    CastMutilateAction(PlayerbotAI* botAI) : CastComboAction(botAI, "mutilate") {}

    bool isUseful() override;
};

class CastRiposteAction : public CastSpellAction
{
public:
    CastRiposteAction(PlayerbotAI* botAI) : CastSpellAction(botAI, "riposte") {}
};

class CastGougeAction : public CastSpellAction
{
public:
    CastGougeAction(PlayerbotAI* botAI) : CastSpellAction(botAI, "gouge") {}

    bool isUseful() override
    {
        if (botAI->HasAura("stealth", bot))
            return false;
        return CastSpellAction::isUseful();
    }
};

class CastBackstabAction : public CastSpellAction
{
public:
    CastBackstabAction(PlayerbotAI* botAI) : CastSpellAction(botAI, "backstab") {}

    bool isUseful() override
    {
        if (bot->HasSpell(SPELL_MUTILATE_RANK_1))
            return false;
        if (botAI->HasAura("stealth", bot) && bot->HasSpell(SPELL_AMBUSH_RANK_1))
            return false;
        return CastSpellAction::isUseful();
    }
};

class CastSinisterStrikeEnergyCapAction : public CastMeleeSpellAction
{
public:
    CastSinisterStrikeEnergyCapAction(PlayerbotAI* botAI) : CastMeleeSpellAction(botAI, "sinister strike") {}

    bool isUseful() override
    {
        return CastMeleeSpellAction::isUseful() && bot->GetPower(POWER_ENERGY) >= 100;
    }
};

class CastHemorrhageAction : public CastComboAction
{
public:
    CastHemorrhageAction(PlayerbotAI* botAI) : CastComboAction(botAI, "hemorrhage") {}

    bool isUseful() override
    {
        if (!CastComboAction::isUseful())
            return false;

        Unit* target = GetTarget();
        if (!target)
            return false;

        return !botAI->GetAura("hemorrhage", target, false, false);
    }
};

#endif

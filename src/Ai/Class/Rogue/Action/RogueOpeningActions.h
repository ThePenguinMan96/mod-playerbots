/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#ifndef _PLAYERBOT_ROGUEOPENINGACTIONS_H
#define _PLAYERBOT_ROGUEOPENINGACTIONS_H

#include "Action.h"
#include "GenericSpellActions.h"
#include "ReachTargetActions.h"

class PlayerbotAI;
class Player;
class Unit;

class ReachSapTargetAction : public ReachTargetAction
{
public:
    ReachSapTargetAction(PlayerbotAI* botAI)
        : ReachTargetAction(botAI, "reach sap target", sPlayerbotAIConfig.meleeDistance) {}

    std::string const GetTargetName() override { return "rti cc target"; }

    bool isUseful() override
    {
        if (!botAI->HasAura("stealth", bot))
            return false;
        return ReachTargetAction::isUseful();
    }
};

class CastSapAction : public CastMeleeSpellAction
{
public:
    CastSapAction(PlayerbotAI* botAI) : CastMeleeSpellAction(botAI, "sap") {}

    Value<Unit*>* GetTargetValue() override;
    bool isUseful() override { return true; }
};

class CastGarroteAction : public CastDebuffSpellAction
{
public:
    CastGarroteAction(PlayerbotAI* botAI) : CastDebuffSpellAction(botAI, "garrote", true, 8.0f) {}

    bool isUseful() override { return botAI->HasAura("stealth", bot) && CastDebuffSpellAction::isUseful(); }
};

class CastCheapShotAction : public CastMeleeSpellAction
{
public:
    CastCheapShotAction(PlayerbotAI* botAI) : CastMeleeSpellAction(botAI, "cheap shot") {}

    bool isUseful() override { return botAI->HasAura("stealth", bot) && CastMeleeSpellAction::isUseful(); }
};

class CastAmbushAction : public CastMeleeSpellAction
{
public:
    CastAmbushAction(PlayerbotAI* botAI) : CastMeleeSpellAction(botAI, "ambush") {}

    bool isUseful() override { return botAI->HasAura("stealth", bot) && CastMeleeSpellAction::isUseful(); }
};

class CastPremeditationAction : public CastSpellAction
{
public:
    CastPremeditationAction(PlayerbotAI* botAI) : CastSpellAction(botAI, "premeditation") {}
};

class CastShadowstepAction : public CastReachTargetSpellAction
{
public:
    CastShadowstepAction(PlayerbotAI* botAI)
        : CastReachTargetSpellAction(botAI, "shadowstep", sPlayerbotAIConfig.meleeDistance) {}
};

class SapMyTargetAction : public Action
{
public:
    SapMyTargetAction(PlayerbotAI* botAI) : Action(botAI, "sap my target") {}

    bool Execute(Event event) override;
};

class ReachSapCommandTargetAction : public ReachTargetAction
{
public:
    ReachSapCommandTargetAction(PlayerbotAI* botAI)
        : ReachTargetAction(botAI, "reach sap command target", sPlayerbotAIConfig.meleeDistance) {}

    std::string const GetTargetName() override { return "sap command target"; }

    bool isUseful() override
    {
        if (!botAI->HasAura("stealth", bot))
            return false;
        return ReachTargetAction::isUseful();
    }
};

class CastSapCommandAction : public CastMeleeSpellAction
{
public:
    CastSapCommandAction(PlayerbotAI* botAI) : CastMeleeSpellAction(botAI, "sap") {}

    Value<Unit*>* GetTargetValue() override;
    bool isUseful() override;
    bool Execute(Event event) override;
};

#endif

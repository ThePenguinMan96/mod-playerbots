/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#include "RogueOpeningActions.h"

#include "Player.h"
#include "Playerbots.h"
#include "SpellMgr.h"

Value<Unit*>* CastSapAction::GetTargetValue() { return context->GetValue<Unit*>("rti cc target"); }

bool SapMyTargetAction::Execute(Event /*event*/)
{
    Player* master = GetMaster();
    if (!master)
        return false;

    ObjectGuid guid = master->GetTarget();
    if (!guid)
        return false;

    Unit* target = botAI->GetUnit(guid);
    if (!target || !target->IsAlive())
        return false;

    if (bot->IsInCombat() || target->IsInCombat())
        return false;

    if (bot->IsFriendlyTo(target))
        return false;

    if (botAI->HasAura("sap", target))
        return false;

    uint32 sapSpellId = AI_VALUE2(uint32, "spell id", "sap");
    if (SpellInfo const* sapInfo = sSpellMgr->GetSpellInfo(sapSpellId))
    {
        if (!sapInfo->CheckTargetCreatureType(target) || target->IsImmunedToSpell(sapInfo))
            return botAI->TellError("Target cannot be sapped.");
    }

    context->GetValue<Unit*>("sap command target")->Set(target);
    return true;
}

Value<Unit*>* CastSapCommandAction::GetTargetValue()
{
    return context->GetValue<Unit*>("sap command target");
}

bool CastSapCommandAction::isUseful()
{
    return botAI->HasAura("stealth", bot) && CastMeleeSpellAction::isUseful();
}

bool CastSapCommandAction::Execute(Event event)
{
    bool result = CastMeleeSpellAction::Execute(event);
    context->GetValue<Unit*>("sap command target")->Set(nullptr);
    return result;
}

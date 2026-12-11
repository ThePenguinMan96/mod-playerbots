/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#include "GenericRogueNonCombatStrategy.h"

#include "Playerbots.h"

GenericRogueNonCombatStrategy::GenericRogueNonCombatStrategy(PlayerbotAI* botAI) : NonCombatStrategy(botAI)
{
}

void GenericRogueNonCombatStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    NonCombatStrategy::InitTriggers(triggers);

    triggers.push_back(new TriggerNode("player has flag",
                                       { NextAction("sprint", 91.0f) }));
    triggers.push_back(new TriggerNode("enemy flagcarrier near",
                                       { NextAction("sprint", 92.0f) }));

    triggers.push_back(
        new TriggerNode(
            "reach sap command target",
            { NextAction("reach sap command target", 41.5f) }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "distract",
            { NextAction("distract", 41.0f) }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "sap command",
            {
                NextAction("stealth", 42.0f),
                NextAction("cast sap command", 40.0f)
            }
        )
    );
}

// --- MH poison strategies ---

void InstantPoisonMhStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("main hand needs instant poison",
                                       { NextAction("use instant poison on main hand", 20.0f) }));
}

void DeadlyPoisonMhStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("main hand needs deadly poison",
                                       { NextAction("use deadly poison on main hand", 20.0f) }));
}

void WoundPoisonMhStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("main hand needs wound poison",
                                       { NextAction("use wound poison on main hand", 20.0f) }));
}

void CripplingPoisonMhStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("main hand needs crippling poison",
                                       { NextAction("use crippling poison on main hand", 20.0f) }));
}

void MindNumbingPoisonMhStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("main hand needs mind numbing poison",
                                       { NextAction("use mind-numbing poison on main hand", 20.0f) }));
}

void AnestheticPoisonMhStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("main hand needs anesthetic poison",
                                       { NextAction("use anesthetic poison on main hand", 20.0f) }));
}

// --- OH poison strategies ---

void InstantPoisonOhStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("off hand needs instant poison",
                                       { NextAction("use instant poison on off hand", 19.0f) }));
}

void DeadlyPoisonOhStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("off hand needs deadly poison",
                                       { NextAction("use deadly poison on off hand", 19.0f) }));
}

void WoundPoisonOhStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("off hand needs wound poison",
                                       { NextAction("use wound poison on off hand", 19.0f) }));
}

void CripplingPoisonOhStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("off hand needs crippling poison",
                                       { NextAction("use crippling poison on off hand", 19.0f) }));
}

void MindNumbingPoisonOhStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("off hand needs mind numbing poison",
                                       { NextAction("use mind-numbing poison on off hand", 19.0f) }));
}

void AnestheticPoisonOhStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("off hand needs anesthetic poison",
                                       { NextAction("use anesthetic poison on off hand", 19.0f) }));
}


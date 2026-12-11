/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#include "GenericRogueStrategy.h"

#include "AiFactory.h"
#include "Playerbots.h"

class GenericRogueStrategyActionNodeFactory : public NamedObjectFactory<ActionNode>
{
public:
    GenericRogueStrategyActionNodeFactory()
    {
        creators["kick"] = &kick;
    }

private:
    static ActionNode* kick([[maybe_unused]] PlayerbotAI* botAI)
    {
        return new ActionNode(
            "kick",
            /*P*/ {},
            /*A*/ { NextAction("kidney shot") },
            /*C*/ {}
        );
    }
};

GenericRogueStrategy::GenericRogueStrategy(PlayerbotAI* botAI) : MeleeCombatStrategy(botAI)
{
    actionNodeFactories.Add(new GenericRogueStrategyActionNodeFactory());
}

void GenericRogueStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    MeleeCombatStrategy::InitTriggers(triggers);

    triggers.push_back(
        new TriggerNode(
            "kick",
            { NextAction("kick", 42.0f) }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "kick on enemy healer",
            { NextAction("kick on enemy healer", 41.0f) }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "low health",
            {
                NextAction("evasion", 29.0f),
                NextAction("feint", 28.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "critical health",
            { NextAction("cloak of shadows", 27.0f) }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "low tank threat",
            { NextAction("tricks of the trade on main tank", 29.0f) }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "tricks of the trade on dps",
            { NextAction("tricks of the trade on dps", 28.0f) }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "medium threat",
            { NextAction("vanish", 20.0f) }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "enemy out of melee",
            {
                NextAction("sprint", 22.0f),
                NextAction("reach melee", 21.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "thistle tea",
            { NextAction("thistle tea", 27.0f) }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "sprint",
            { NextAction("sprint", 40.0f) }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "enemy flagcarrier near",
            { NextAction("sprint", 91.0f) }
        )
    );
}

void RogueCcStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    // Sap: pre-combat RTI CC on designated target (requires stealth)
    triggers.push_back(
        new TriggerNode(
            "rti sap",
            {
                NextAction("stealth", 42.0f),
                NextAction("rti sap", 40.0f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "reach sap target",
            { NextAction("reach sap target", 41.0f) }
        )
    );

    // Blind: RTI CC on designated target
    triggers.push_back(
        new TriggerNode(
            "blind",
            { NextAction("blind on cc", 25.0f) }
        )
    );

    // Gouge: RTI melee incapacitate on designated target
    triggers.push_back(
        new TriggerNode(
            "gouge",
            { NextAction("gouge on cc", 24.0f) }
        )
    );

    // Dismantle: disarm on current target
    triggers.push_back(
        new TriggerNode(
            "dismantle",
            { NextAction("dismantle", 23.0f) }
        )
    );
}

void RogueBoostStrategy::InitTriggers([[maybe_unused]] std::vector<TriggerNode*>& triggers)
{
    // Placeholder — spec-aware boost cooldowns to be wired per spec
}

void RogueAoeStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(
        new TriggerNode(
            "high aoe",
            { NextAction("fan of knives", 15.0f) }
        )
    );
}

void RogueExposeArmorStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(
        new TriggerNode(
            "expose armor",
            { NextAction("expose armor", 24.0f) }
        )
    );
}

StealthStrategy::StealthStrategy(PlayerbotAI* botAI) : Strategy(botAI) {}

void StealthStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    Player* bot = botAI->GetBot();
    int tab = AiFactory::GetPlayerSpecTab(bot);

    triggers.push_back(
        new TriggerNode(
            "distract",
            { NextAction("distract", 10.9f) }
        )
    );

    if (tab == ROGUE_TAB_ASSASSINATION)
    {
        triggers.push_back(new TriggerNode("almost full energy available", {
            NextAction("mutilate", 10.4f)
        }));
        triggers.push_back(new TriggerNode("combo points not full and high energy", {
            NextAction("mutilate", 10.3f)
        }));
    }
    else if (tab == ROGUE_TAB_SUBTLETY)
    {
        // Premeditation banks 2 CPs before the opener; Shadowstep closes the gap
        triggers.push_back(new TriggerNode("premeditation", {
            NextAction("premeditation", 11.2f)
        }));
        triggers.push_back(new TriggerNode("shadowstep", {
            NextAction("shadowstep", 11.1f)
        }));
        triggers.push_back(new TriggerNode("almost full energy available", {
            NextAction("ambush",     10.6f),
            NextAction("cheap shot", 10.2f),
            NextAction("hemorrhage", 10.1f)
        }));
        triggers.push_back(new TriggerNode("combo points not full and high energy", {
            NextAction("ambush",      10.5f),
            NextAction("cheap shot",  10.15f),
            NextAction("hemorrhage",  10.05f)
        }));
    }
    else // Combat
    {
        // Cheap Shot stun opener; falls back to sinister strike via ActionNode when not stealthed
        triggers.push_back(new TriggerNode("almost full energy available", {
            NextAction("cheap shot", 10.6f)
        }));
        triggers.push_back(new TriggerNode("combo points not full and high energy", {
            NextAction("cheap shot", 10.5f)
        }));
    }

    triggers.push_back(
        new TriggerNode(
            "stealth",
            { NextAction("stealth", 29.5f) }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "unstealth",
            { NextAction("unstealth", 10.0f) }
        )
    );
}

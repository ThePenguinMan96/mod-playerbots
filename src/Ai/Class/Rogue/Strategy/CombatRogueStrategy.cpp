/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#include "CombatRogueStrategy.h"

#include "Playerbots.h"

class CombatRogueStrategyActionNodeFactory : public NamedObjectFactory<ActionNode>
{
public:
    CombatRogueStrategyActionNodeFactory()
    {
        creators["cheap shot"]      = &cheap_shot;
        creators["sinister strike"] = &sinister_strike;
        creators["rupture"]         = &rupture;
    }

private:
    // From stealth: cheap_shot stun opener; sinister strike fallback when not stealthed
    static ActionNode* cheap_shot([[maybe_unused]] PlayerbotAI* botAI)
    {
        return new ActionNode(
            "cheap shot",
            /*P*/ {},
            /*A*/ { NextAction("sinister strike") },
            /*C*/ {}
        );
    }

    static ActionNode* sinister_strike([[maybe_unused]] PlayerbotAI* botAI)
    {
        return new ActionNode(
            "sinister strike",
            /*P*/ {},
            /*A*/ { NextAction("melee") },
            /*C*/ {}
        );
    }

    static ActionNode* rupture([[maybe_unused]] PlayerbotAI* botAI)
    {
        return new ActionNode(
            "rupture",
            /*P*/ {},
            /*A*/ { NextAction("eviscerate") },
            /*C*/ {}
        );
    }
};

CombatRogueStrategy::CombatRogueStrategy(PlayerbotAI* botAI) : GenericRogueStrategy(botAI)
{
    actionNodeFactories.Add(new CombatRogueStrategyActionNodeFactory());
}

std::vector<NextAction> CombatRogueStrategy::getDefaultActions()
{
    return {
        NextAction("melee", 5.0f)
    };
}

void CombatRogueStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    GenericRogueStrategy::InitTriggers(triggers);

    // Cooldowns — isUseful() on each gates them behind Slice and Dice
    triggers.push_back(
        new TriggerNode(
            "blade flurry",
            { NextAction("blade flurry", 27.0f) }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "killing spree",
            { NextAction("killing spree", 26.0f) }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "adrenaline rush",
            { NextAction("adrenaline rush", 25.0f) }
        )
    );

    // Finishers
    triggers.push_back(
        new TriggerNode(
            "slice and dice",
            { NextAction("slice and dice", 25.0f) }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "eviscerate execute",
            { NextAction("eviscerate execute", 23.0f) }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "combo points 5 available",
            {
                NextAction("rupture",                    21.0f),
                NextAction("safe eviscerate",            20.0f),
                NextAction("sinister strike energy cap", 19.5f)
            }
        )
    );

    // Builder — energy pooling pattern (mirrors Assassination/Cat Druid)
    triggers.push_back(
        new TriggerNode(
            "almost full energy available",
            { NextAction("sinister strike", 5.6f) }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "combo points not full and high energy",
            { NextAction("sinister strike", 5.5f) }
        )
    );
}

/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#include "SubtletyRogueStrategy.h"

#include "Playerbots.h"

class SubtletyRogueStrategyActionNodeFactory : public NamedObjectFactory<ActionNode>
{
public:
    SubtletyRogueStrategyActionNodeFactory()
    {
        creators["cheap shot"]      = &cheap_shot;
        creators["ambush"]          = &ambush;
        creators["backstab"]        = &backstab;
        creators["sinister strike"] = &sinister_strike;
        creators["rupture"]         = &rupture;
        creators["hemorrhage"]      = &hemorrhage;
    }

private:
    // From stealth: cheap_shot → hemorrhage → sinister strike
    static ActionNode* cheap_shot([[maybe_unused]] PlayerbotAI* botAI)
    {
        return new ActionNode(
            "cheap shot",
            /*P*/ {},
            /*A*/ { NextAction("hemorrhage") },
            /*C*/ {}
        );
    }

    static ActionNode* ambush([[maybe_unused]] PlayerbotAI* botAI)
    {
        return new ActionNode(
            "ambush",
            /*P*/ {},
            /*A*/ { NextAction("backstab") },
            /*C*/ {}
        );
    }

    // Backstab requires being behind the target; falls back to sinister strike when not in position
    static ActionNode* backstab([[maybe_unused]] PlayerbotAI* botAI)
    {
        return new ActionNode(
            "backstab",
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

    // Hemorrhage falls back to backstab when already fully stacked/fresh
    static ActionNode* hemorrhage([[maybe_unused]] PlayerbotAI* botAI)
    {
        return new ActionNode(
            "hemorrhage",
            /*P*/ {},
            /*A*/ { NextAction("backstab") },
            /*C*/ {}
        );
    }
};

SubtletyRogueStrategy::SubtletyRogueStrategy(PlayerbotAI* botAI) : GenericRogueStrategy(botAI)
{
    actionNodeFactories.Add(new SubtletyRogueStrategyActionNodeFactory());
}

std::vector<NextAction> SubtletyRogueStrategy::getDefaultActions()
{
    return {
        NextAction("melee", 5.0f)
    };
}

void SubtletyRogueStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    GenericRogueStrategy::InitTriggers(triggers);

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

    // Builder — Hemorrhage to maintain debuff stacks, falls back to backstab → sinister strike
    triggers.push_back(
        new TriggerNode(
            "almost full energy available",
            {
                NextAction("hemorrhage", 5.8f),
                NextAction("backstab",   5.6f)
            }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "combo points not full and high energy",
            {
                NextAction("hemorrhage", 5.7f),
                NextAction("backstab",   5.5f)
            }
        )
    );
}

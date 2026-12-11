/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#include "AssassinationRogueStrategy.h"

#include "Playerbots.h"

class AssassinationRogueStrategyActionNodeFactory : public NamedObjectFactory<ActionNode>
{
public:
    AssassinationRogueStrategyActionNodeFactory()
    {
        creators["garrote"]         = &garrote;
        creators["mutilate"]        = &mutilate;
        creators["sinister strike"] = &sinister_strike;
        creators["envenom"]         = &envenom;
    }

private:
    // Garrote requires stealth + behind; falls back to backstab
    static ActionNode* garrote([[maybe_unused]] PlayerbotAI* botAI)
    {
        return new ActionNode(
            "garrote",
            /*P*/ {},
            /*A*/ { NextAction("backstab") },
            /*C*/ {}
        );
    }

    // Mutilate: front-facing builder; falls back to sinister strike
    static ActionNode* mutilate([[maybe_unused]] PlayerbotAI* botAI)
    {
        return new ActionNode(
            "mutilate",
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

    static ActionNode* envenom([[maybe_unused]] PlayerbotAI* botAI)
    {
        return new ActionNode(
            "envenom",
            /*P*/ {},
            /*A*/ { NextAction("eviscerate") },
            /*C*/ {}
        );
    }
};

AssassinationRogueStrategy::AssassinationRogueStrategy(PlayerbotAI* botAI) : GenericRogueStrategy(botAI)
{
    actionNodeFactories.Add(new AssassinationRogueStrategyActionNodeFactory());
}

std::vector<NextAction> AssassinationRogueStrategy::getDefaultActions()
{
    return {
        NextAction("melee", 5.0f)
    };
}

void AssassinationRogueStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    GenericRogueStrategy::InitTriggers(triggers);

    triggers.push_back(
        new TriggerNode(
            "hunger for blood",
            { NextAction("hunger for blood", 26.0f) }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "slice and dice",
            { NextAction("slice and dice", 25.0f) }
        )
    );

    // Finishers
    triggers.push_back(
        new TriggerNode(
            "eviscerate execute",
            { NextAction("eviscerate execute", 23.0f) }
        )
    );

    // Apply Rupture to enable Hunger for Blood when no bleed is on the target
    triggers.push_back(
        new TriggerNode(
            "missing bleed and hfb",
            { NextAction("rupture", 22.0f) }
        )
    );

    triggers.push_back(
        new TriggerNode(
            "combo points 4 available",
            {
                NextAction("cold blood", 21.0f),
                NextAction("envenom", 20.5f)
            }
        )
    );

    // Builders — Mutilate: primary builder (60 energy), only fires when energy >= 60
    triggers.push_back(
        new TriggerNode(
            "almost full energy available",
            { NextAction("mutilate", 5.6f) }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "combo points not full and high energy",
            { NextAction("mutilate", 5.5f) }
        )
    );

    // Sinister Strike: fallback builder (45 energy), fires only when mutilate is unavailable
    triggers.push_back(
        new TriggerNode(
            "almost full energy available",
            { NextAction("sinister strike", 5.4f) }
        )
    );
    triggers.push_back(
        new TriggerNode(
            "combo points not full and high energy",
            { NextAction("sinister strike", 5.3f) }
        )
    );
}

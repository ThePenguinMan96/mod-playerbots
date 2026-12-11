/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#ifndef _PLAYERBOT_SUBTLETYROGUESTRATEGY_H
#define _PLAYERBOT_SUBTLETYROGUESTRATEGY_H

#include "GenericRogueStrategy.h"

class PlayerbotAI;

class SubtletyRogueStrategy : public GenericRogueStrategy
{
public:
    SubtletyRogueStrategy(PlayerbotAI* botAI);

    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
    std::string const getName() override { return "subtlety"; }
    std::vector<NextAction> getDefaultActions() override;
};

#endif

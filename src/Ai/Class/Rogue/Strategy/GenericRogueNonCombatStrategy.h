/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#ifndef _PLAYERBOT_GENERICROGUENONCOMBATSTRATEGY_H
#define _PLAYERBOT_GENERICROGUENONCOMBATSTRATEGY_H

#include "NonCombatStrategy.h"

class PlayerbotAI;

class GenericRogueNonCombatStrategy : public NonCombatStrategy
{
public:
    GenericRogueNonCombatStrategy(PlayerbotAI* botAI);

    std::string const getName() override { return "nc"; }
    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
};

class InstantPoisonMhStrategy : public NonCombatStrategy
{
public:
    InstantPoisonMhStrategy(PlayerbotAI* ai) : NonCombatStrategy(ai) {}
    std::string const getName() override { return "instant mh"; }
    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
};

class DeadlyPoisonMhStrategy : public NonCombatStrategy
{
public:
    DeadlyPoisonMhStrategy(PlayerbotAI* ai) : NonCombatStrategy(ai) {}
    std::string const getName() override { return "deadly mh"; }
    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
};

class WoundPoisonMhStrategy : public NonCombatStrategy
{
public:
    WoundPoisonMhStrategy(PlayerbotAI* ai) : NonCombatStrategy(ai) {}
    std::string const getName() override { return "wound mh"; }
    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
};

class CripplingPoisonMhStrategy : public NonCombatStrategy
{
public:
    CripplingPoisonMhStrategy(PlayerbotAI* ai) : NonCombatStrategy(ai) {}
    std::string const getName() override { return "crippling mh"; }
    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
};

class MindNumbingPoisonMhStrategy : public NonCombatStrategy
{
public:
    MindNumbingPoisonMhStrategy(PlayerbotAI* ai) : NonCombatStrategy(ai) {}
    std::string const getName() override { return "mind numbing mh"; }
    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
};

class AnestheticPoisonMhStrategy : public NonCombatStrategy
{
public:
    AnestheticPoisonMhStrategy(PlayerbotAI* ai) : NonCombatStrategy(ai) {}
    std::string const getName() override { return "anesthetic mh"; }
    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
};

// --- OH poison overlay strategies (mutually exclusive) ---

class InstantPoisonOhStrategy : public NonCombatStrategy
{
public:
    InstantPoisonOhStrategy(PlayerbotAI* ai) : NonCombatStrategy(ai) {}
    std::string const getName() override { return "instant oh"; }
    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
};

class DeadlyPoisonOhStrategy : public NonCombatStrategy
{
public:
    DeadlyPoisonOhStrategy(PlayerbotAI* ai) : NonCombatStrategy(ai) {}
    std::string const getName() override { return "deadly oh"; }
    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
};

class WoundPoisonOhStrategy : public NonCombatStrategy
{
public:
    WoundPoisonOhStrategy(PlayerbotAI* ai) : NonCombatStrategy(ai) {}
    std::string const getName() override { return "wound oh"; }
    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
};

class CripplingPoisonOhStrategy : public NonCombatStrategy
{
public:
    CripplingPoisonOhStrategy(PlayerbotAI* ai) : NonCombatStrategy(ai) {}
    std::string const getName() override { return "crippling oh"; }
    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
};

class MindNumbingPoisonOhStrategy : public NonCombatStrategy
{
public:
    MindNumbingPoisonOhStrategy(PlayerbotAI* ai) : NonCombatStrategy(ai) {}
    std::string const getName() override { return "mind numbing oh"; }
    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
};

class AnestheticPoisonOhStrategy : public NonCombatStrategy
{
public:
    AnestheticPoisonOhStrategy(PlayerbotAI* ai) : NonCombatStrategy(ai) {}
    std::string const getName() override { return "anesthetic oh"; }
    void InitTriggers(std::vector<TriggerNode*>& triggers) override;
};

#endif

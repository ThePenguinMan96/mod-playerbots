/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#ifndef _PLAYERBOT_ROGUEACTIONS_H
#define _PLAYERBOT_ROGUEACTIONS_H

#include "GenericSpellActions.h"
#include "UseItemAction.h"

class PlayerbotAI;

class CastEvasionAction : public CastBuffSpellAction
{
public:
    CastEvasionAction(PlayerbotAI* botAI) : CastBuffSpellAction(botAI, "evasion") {}
};

class CastCloakOfShadowsAction : public CastBuffSpellAction
{
public:
    CastCloakOfShadowsAction(PlayerbotAI* botAI) : CastBuffSpellAction(botAI, "cloak of shadows") {}
};

class CastHungerForBloodAction : public CastBuffSpellAction
{
public:
    CastHungerForBloodAction(PlayerbotAI* botAI) : CastBuffSpellAction(botAI, "hunger for blood") {}

    std::string const GetTargetName() override { return "current target"; }
};

class CastSprintAction : public CastBuffSpellAction
{
public:
    CastSprintAction(PlayerbotAI* botAI) : CastBuffSpellAction(botAI, "sprint") {}

    std::string const GetTargetName() override { return "self target"; }
};

class CastStealthAction : public CastBuffSpellAction
{
public:
    CastStealthAction(PlayerbotAI* botAI) : CastBuffSpellAction(botAI, "stealth") {}

    bool isUseful() override;
    bool isPossible() override;
    std::string const GetTargetName() override { return "self target"; }
};

class UnstealthAction : public Action
{
public:
    UnstealthAction(PlayerbotAI* botAI) : Action(botAI, "unstealth") {}

    bool Execute(Event event) override;
};

class CheckStealthAction : public Action
{
public:
    CheckStealthAction(PlayerbotAI* botAI) : Action(botAI, "check stealth") {}

    bool Execute(Event event) override;
    bool isPossible() override { return true; }
};

class CastKickAction : public CastSpellAction
{
public:
    CastKickAction(PlayerbotAI* botAI) : CastSpellAction(botAI, "kick") {}
};

class CastFeintAction : public CastBuffSpellAction
{
public:
    CastFeintAction(PlayerbotAI* botAI) : CastBuffSpellAction(botAI, "feint") {}
};

class CastColdBloodAction : public CastBuffSpellAction
{
public:
    CastColdBloodAction(PlayerbotAI* botAI) : CastBuffSpellAction(botAI, "cold blood") {}
};

class CastDismantleAction : public CastSpellAction
{
public:
    CastDismantleAction(PlayerbotAI* botAI) : CastSpellAction(botAI, "dismantle") {}
};

class CastDistractAction : public CastSpellAction
{
public:
    CastDistractAction(PlayerbotAI* botAI) : CastSpellAction(botAI, "distract") {}

    bool Execute(Event event) override;
    bool isUseful() override;
};

class CastVanishAction : public CastBuffSpellAction
{
public:
    CastVanishAction(PlayerbotAI* botAI) : CastBuffSpellAction(botAI, "vanish") {}

    bool isUseful() override;
};

class CastBlindAction : public CastDebuffSpellAction
{
public:
    CastBlindAction(PlayerbotAI* botAI) : CastDebuffSpellAction(botAI, "blind") {}

    bool isUseful() override
    {
        if (botAI->HasAura("stealth", bot))
            return false;
        return CastDebuffSpellAction::isUseful();
    }
};

class CastBlindOnCcAction : public CastCrowdControlSpellAction
{
public:
    CastBlindOnCcAction(PlayerbotAI* botAI) : CastCrowdControlSpellAction(botAI, "blind") {}

    Value<Unit*>* GetTargetValue() override;

    bool isUseful() override
    {
        if (botAI->HasAura("stealth", bot))
            return false;
        return CastCrowdControlSpellAction::isUseful();
    }
};

class CastGougeOnCcAction : public CastCrowdControlSpellAction
{
public:
    CastGougeOnCcAction(PlayerbotAI* botAI) : CastCrowdControlSpellAction(botAI, "gouge") {}

    Value<Unit*>* GetTargetValue() override;

    bool isUseful() override
    {
        if (botAI->HasAura("stealth", bot))
            return false;
        return CastCrowdControlSpellAction::isUseful();
    }
};

class CastBladeFlurryAction : public CastBuffSpellAction
{
public:
    CastBladeFlurryAction(PlayerbotAI* botAI) : CastBuffSpellAction(botAI, "blade flurry") {}

    bool isUseful() override
    {
        return botAI->HasAura("slice and dice", bot) && CastBuffSpellAction::isUseful();
    }
};

class CastAdrenalineRushAction : public CastBuffSpellAction
{
public:
    CastAdrenalineRushAction(PlayerbotAI* botAI) : CastBuffSpellAction(botAI, "adrenaline rush") {}

    bool isUseful() override
    {
        return botAI->HasAura("slice and dice", bot) && CastBuffSpellAction::isUseful();
    }
};

class CastKillingSpreeAction : public CastMeleeSpellAction
{
public:
    CastKillingSpreeAction(PlayerbotAI* botAI) : CastMeleeSpellAction(botAI, "killing spree") {}

    bool isUseful() override
    {
        return botAI->HasAura("slice and dice", bot) && CastMeleeSpellAction::isUseful();
    }
};

class CastKickOnEnemyHealerAction : public CastSpellOnEnemyHealerAction
{
public:
    CastKickOnEnemyHealerAction(PlayerbotAI* botAI) : CastSpellOnEnemyHealerAction(botAI, "kick") {}
};

class CastEnvenomAction : public CastMeleeSpellAction
{
public:
    CastEnvenomAction(PlayerbotAI* ai) : CastMeleeSpellAction(ai, "envenom") {}

    bool isUseful() override;
};

class CastTricksOfTheTradeOnMainTankAction : public BuffOnMainTankAction
{
public:
    CastTricksOfTheTradeOnMainTankAction(PlayerbotAI* ai) : BuffOnMainTankAction(ai, "tricks of the trade", true) {}

    bool isUseful() override;
};

class CastTricksOfTheTradeOnDpsAction : public CastBuffSpellAction
{
public:
    CastTricksOfTheTradeOnDpsAction(PlayerbotAI* ai)
        : CastBuffSpellAction(ai, "tricks of the trade") {}

    std::string const getName() override { return "tricks of the trade on dps"; }
    Unit* GetTarget() override;
    bool isPossible() override;
};

class UseRoguePoisonAction : public UseItemAction
{
public:
    UseRoguePoisonAction(PlayerbotAI* ai, std::string const& name,
                         std::string const& poisonBase, uint8 slot)
        : UseItemAction(ai, name), _poisonBase(poisonBase), _slot(slot) {}

    bool Execute(Event event) override;
    bool isPossible() override;

private:
    std::vector<Item*> FindPoison();
    std::string _poisonBase;
    uint8 _slot;
};

class UseInstantPoisonAction : public UseRoguePoisonAction
{
public:
    UseInstantPoisonAction(PlayerbotAI* ai)
        : UseRoguePoisonAction(ai, "use instant poison on main hand", "Instant Poison", EQUIPMENT_SLOT_MAINHAND) {}
};

class UseDeadlyPoisonAction : public UseRoguePoisonAction
{
public:
    UseDeadlyPoisonAction(PlayerbotAI* ai)
        : UseRoguePoisonAction(ai, "use deadly poison on off hand", "Deadly Poison", EQUIPMENT_SLOT_OFFHAND) {}
};

class UseInstantPoisonOffHandAction : public UseRoguePoisonAction
{
public:
    UseInstantPoisonOffHandAction(PlayerbotAI* ai)
        : UseRoguePoisonAction(ai, "use instant poison on off hand", "Instant Poison", EQUIPMENT_SLOT_OFFHAND) {}
};

class UseDeadlyPoisonMhAction : public UseRoguePoisonAction
{
public:
    UseDeadlyPoisonMhAction(PlayerbotAI* ai)
        : UseRoguePoisonAction(ai, "use deadly poison on main hand", "Deadly Poison", EQUIPMENT_SLOT_MAINHAND) {}
};

class UseWoundPoisonMhAction : public UseRoguePoisonAction
{
public:
    UseWoundPoisonMhAction(PlayerbotAI* ai)
        : UseRoguePoisonAction(ai, "use wound poison on main hand", "Wound Poison", EQUIPMENT_SLOT_MAINHAND) {}
};

class UseCripplingPoisonMhAction : public UseRoguePoisonAction
{
public:
    UseCripplingPoisonMhAction(PlayerbotAI* ai)
        : UseRoguePoisonAction(ai, "use crippling poison on main hand", "Crippling Poison", EQUIPMENT_SLOT_MAINHAND) {}
};

class UseMindNumbingPoisonMhAction : public UseRoguePoisonAction
{
public:
    UseMindNumbingPoisonMhAction(PlayerbotAI* ai)
        : UseRoguePoisonAction(ai, "use mind-numbing poison on main hand", "Mind-Numbing Poison", EQUIPMENT_SLOT_MAINHAND) {}
};

class UseAnestheticPoisonMhAction : public UseRoguePoisonAction
{
public:
    UseAnestheticPoisonMhAction(PlayerbotAI* ai)
        : UseRoguePoisonAction(ai, "use anesthetic poison on main hand", "Anesthetic Poison", EQUIPMENT_SLOT_MAINHAND) {}
};

class UseWoundPoisonOhAction : public UseRoguePoisonAction
{
public:
    UseWoundPoisonOhAction(PlayerbotAI* ai)
        : UseRoguePoisonAction(ai, "use wound poison on off hand", "Wound Poison", EQUIPMENT_SLOT_OFFHAND) {}
};

class UseCripplingPoisonOhAction : public UseRoguePoisonAction
{
public:
    UseCripplingPoisonOhAction(PlayerbotAI* ai)
        : UseRoguePoisonAction(ai, "use crippling poison on off hand", "Crippling Poison", EQUIPMENT_SLOT_OFFHAND) {}
};

class UseMindNumbingPoisonOhAction : public UseRoguePoisonAction
{
public:
    UseMindNumbingPoisonOhAction(PlayerbotAI* ai)
        : UseRoguePoisonAction(ai, "use mind-numbing poison on off hand", "Mind-Numbing Poison", EQUIPMENT_SLOT_OFFHAND) {}
};

class UseAnestheticPoisonOhAction : public UseRoguePoisonAction
{
public:
    UseAnestheticPoisonOhAction(PlayerbotAI* ai)
        : UseRoguePoisonAction(ai, "use anesthetic poison on off hand", "Anesthetic Poison", EQUIPMENT_SLOT_OFFHAND) {}
};

class UseThistleTeaAction : public UseItemAction
{
public:
    UseThistleTeaAction(PlayerbotAI* botAI) : UseItemAction(botAI, "thistle tea") {}

    bool isUseful() override;
};

class FanOfKnivesAction : public CastMeleeSpellAction
{
public:
    FanOfKnivesAction(PlayerbotAI* ai) : CastMeleeSpellAction(ai, "fan of knives") {}

    ActionThreatType getThreatType() override { return ActionThreatType::Aoe; }
};

#endif

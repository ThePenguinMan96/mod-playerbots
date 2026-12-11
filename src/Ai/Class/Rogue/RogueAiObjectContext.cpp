/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license, you may redistribute it
 * and/or modify it under version 3 of the License, or (at your option), any later version.
 */

#include "RogueAiObjectContext.h"

#include "AiObjectContext.h"
#include "Value.h"
#include "AssassinationRogueStrategy.h"
#include "CombatRogueStrategy.h"
#include "GenericRogueNonCombatStrategy.h"
#include "GenericRogueStrategy.h"
#include "SubtletyRogueStrategy.h"
#include "NamedObjectContext.h"
#include "Playerbots.h"
#include "PullStrategy.h"
#include "RogueActions.h"
#include "RogueComboActions.h"
#include "RogueFinishingActions.h"
#include "RogueOpeningActions.h"
#include "RogueTriggers.h"

class RogueStrategyFactoryInternal : public NamedObjectContext<Strategy>
{
public:
    RogueStrategyFactoryInternal()
    {
        creators["nc"] = &RogueStrategyFactoryInternal::nc;
        creators["pull"] = &RogueStrategyFactoryInternal::pull;
        creators["aoe"] = &RogueStrategyFactoryInternal::aoe;
        creators["boost"] = &RogueStrategyFactoryInternal::boost;
        creators["stealth"] = &RogueStrategyFactoryInternal::stealth;
        creators["cc"] = &RogueStrategyFactoryInternal::cc;
        creators["expose armor"] = &RogueStrategyFactoryInternal::expose_armor;
    }

private:
    static Strategy* boost(PlayerbotAI* botAI) { return new RogueBoostStrategy(botAI); }
    static Strategy* aoe(PlayerbotAI* botAI) { return new RogueAoeStrategy(botAI); }
    static Strategy* nc(PlayerbotAI* botAI) { return new GenericRogueNonCombatStrategy(botAI); }
    static Strategy* pull(PlayerbotAI* botAI) { return new PullStrategy(botAI, "shoot"); }
    static Strategy* stealth(PlayerbotAI* botAI) { return new StealthStrategy(botAI); }
    static Strategy* cc(PlayerbotAI* botAI) { return new RogueCcStrategy(botAI); }
    static Strategy* expose_armor(PlayerbotAI* botAI) { return new RogueExposeArmorStrategy(botAI); }
};

class RogueCombatStrategyFactoryInternal : public NamedObjectContext<Strategy>
{
public:
    RogueCombatStrategyFactoryInternal() : NamedObjectContext<Strategy>(false, true)
    {
        creators["combat"]       = &RogueCombatStrategyFactoryInternal::combat;
        creators["assassination"] = &RogueCombatStrategyFactoryInternal::assassination;
        creators["subtlety"]     = &RogueCombatStrategyFactoryInternal::subtlety;
    }

private:
    static Strategy* combat(PlayerbotAI* botAI)        { return new CombatRogueStrategy(botAI); }
    static Strategy* assassination(PlayerbotAI* botAI) { return new AssassinationRogueStrategy(botAI); }
    static Strategy* subtlety(PlayerbotAI* botAI)      { return new SubtletyRogueStrategy(botAI); }
};

class RogueMhPoisonStrategyFactoryInternal : public NamedObjectContext<Strategy>
{
public:
    RogueMhPoisonStrategyFactoryInternal() : NamedObjectContext<Strategy>(false, true)
    {
        creators["instant mh"]      = &RogueMhPoisonStrategyFactoryInternal::instant_mh;
        creators["deadly mh"]       = &RogueMhPoisonStrategyFactoryInternal::deadly_mh;
        creators["wound mh"]        = &RogueMhPoisonStrategyFactoryInternal::wound_mh;
        creators["crippling mh"]    = &RogueMhPoisonStrategyFactoryInternal::crippling_mh;
        creators["mind numbing mh"] = &RogueMhPoisonStrategyFactoryInternal::mind_numbing_mh;
        creators["anesthetic mh"]   = &RogueMhPoisonStrategyFactoryInternal::anesthetic_mh;
    }

private:
    static Strategy* instant_mh(PlayerbotAI* ai)      { return new InstantPoisonMhStrategy(ai); }
    static Strategy* deadly_mh(PlayerbotAI* ai)       { return new DeadlyPoisonMhStrategy(ai); }
    static Strategy* wound_mh(PlayerbotAI* ai)        { return new WoundPoisonMhStrategy(ai); }
    static Strategy* crippling_mh(PlayerbotAI* ai)    { return new CripplingPoisonMhStrategy(ai); }
    static Strategy* mind_numbing_mh(PlayerbotAI* ai) { return new MindNumbingPoisonMhStrategy(ai); }
    static Strategy* anesthetic_mh(PlayerbotAI* ai)   { return new AnestheticPoisonMhStrategy(ai); }
};

class RogueOhPoisonStrategyFactoryInternal : public NamedObjectContext<Strategy>
{
public:
    RogueOhPoisonStrategyFactoryInternal() : NamedObjectContext<Strategy>(false, true)
    {
        creators["instant oh"]      = &RogueOhPoisonStrategyFactoryInternal::instant_oh;
        creators["deadly oh"]       = &RogueOhPoisonStrategyFactoryInternal::deadly_oh;
        creators["wound oh"]        = &RogueOhPoisonStrategyFactoryInternal::wound_oh;
        creators["crippling oh"]    = &RogueOhPoisonStrategyFactoryInternal::crippling_oh;
        creators["mind numbing oh"] = &RogueOhPoisonStrategyFactoryInternal::mind_numbing_oh;
        creators["anesthetic oh"]   = &RogueOhPoisonStrategyFactoryInternal::anesthetic_oh;
    }

private:
    static Strategy* instant_oh(PlayerbotAI* ai)      { return new InstantPoisonOhStrategy(ai); }
    static Strategy* deadly_oh(PlayerbotAI* ai)       { return new DeadlyPoisonOhStrategy(ai); }
    static Strategy* wound_oh(PlayerbotAI* ai)        { return new WoundPoisonOhStrategy(ai); }
    static Strategy* crippling_oh(PlayerbotAI* ai)    { return new CripplingPoisonOhStrategy(ai); }
    static Strategy* mind_numbing_oh(PlayerbotAI* ai) { return new MindNumbingPoisonOhStrategy(ai); }
    static Strategy* anesthetic_oh(PlayerbotAI* ai)   { return new AnestheticPoisonOhStrategy(ai); }
};

class RogueTriggerFactoryInternal : public NamedObjectContext<Trigger>
{
public:
    RogueTriggerFactoryInternal()
    {
        creators["kick"] = &RogueTriggerFactoryInternal::kick;
        creators["eviscerate execute"] = &RogueTriggerFactoryInternal::eviscerate_execute;
        creators["rupture"] = &RogueTriggerFactoryInternal::rupture;
        creators["slice and dice"] = &RogueTriggerFactoryInternal::slice_and_dice;
        creators["hunger for blood"] = &RogueTriggerFactoryInternal::hunger_for_blood;
        creators["expose armor"] = &RogueTriggerFactoryInternal::expose_armor;
        creators["kick on enemy healer"] = &RogueTriggerFactoryInternal::kick_on_enemy_healer;
        creators["unstealth"] = &RogueTriggerFactoryInternal::unstealth;
        creators["rti sap"] = &RogueTriggerFactoryInternal::sap;
        creators["reach sap command target"] = &RogueTriggerFactoryInternal::reach_sap_command_target;
        creators["sap command"]              = &RogueTriggerFactoryInternal::sap_command;
        creators["in stealth"] = &RogueTriggerFactoryInternal::in_stealth;
        creators["no stealth"] = &RogueTriggerFactoryInternal::no_stealth;
        creators["stealth"] = &RogueTriggerFactoryInternal::stealth;
        creators["stealth break"] = &RogueTriggerFactoryInternal::stealth_break;
        creators["reach sap target"] = &RogueTriggerFactoryInternal::reach_sap_target;
        creators["sprint"] = &RogueTriggerFactoryInternal::sprint;
        creators["main hand weapon no enchant"] = &RogueTriggerFactoryInternal::main_hand_weapon_no_enchant;
        creators["off hand weapon no enchant"] = &RogueTriggerFactoryInternal::off_hand_weapon_no_enchant;
        creators["main hand needs instant poison"]      = &RogueTriggerFactoryInternal::mh_needs_instant;
        creators["main hand needs deadly poison"]       = &RogueTriggerFactoryInternal::mh_needs_deadly;
        creators["main hand needs wound poison"]        = &RogueTriggerFactoryInternal::mh_needs_wound;
        creators["main hand needs crippling poison"]    = &RogueTriggerFactoryInternal::mh_needs_crippling;
        creators["main hand needs mind numbing poison"] = &RogueTriggerFactoryInternal::mh_needs_mind_numbing;
        creators["main hand needs anesthetic poison"]   = &RogueTriggerFactoryInternal::mh_needs_anesthetic;
        creators["off hand needs instant poison"]       = &RogueTriggerFactoryInternal::oh_needs_instant;
        creators["off hand needs deadly poison"]        = &RogueTriggerFactoryInternal::oh_needs_deadly;
        creators["off hand needs wound poison"]         = &RogueTriggerFactoryInternal::oh_needs_wound;
        creators["off hand needs crippling poison"]     = &RogueTriggerFactoryInternal::oh_needs_crippling;
        creators["off hand needs mind numbing poison"]  = &RogueTriggerFactoryInternal::oh_needs_mind_numbing;
        creators["off hand needs anesthetic poison"]    = &RogueTriggerFactoryInternal::oh_needs_anesthetic;
        creators["tricks of the trade on main tank"] = &RogueTriggerFactoryInternal::tricks_of_the_trade_on_main_tank;
        creators["tricks of the trade on dps"]       = &RogueTriggerFactoryInternal::tricks_of_the_trade_on_dps;
        creators["adrenaline rush"]  = &RogueTriggerFactoryInternal::adrenaline_rush;
        creators["blade flurry"]     = &RogueTriggerFactoryInternal::blade_flurry;
        creators["killing spree"]    = &RogueTriggerFactoryInternal::killing_spree;
        creators["blind"]           = &RogueTriggerFactoryInternal::blind;
        creators["gouge"]           = &RogueTriggerFactoryInternal::gouge;
        creators["dismantle"]       = &RogueTriggerFactoryInternal::dismantle;
        creators["thistle tea"]     = &RogueTriggerFactoryInternal::thistle_tea;
        creators["distract"]        = &RogueTriggerFactoryInternal::distract;
        creators["premeditation"]   = &RogueTriggerFactoryInternal::premeditation;
        creators["shadowstep"]         = &RogueTriggerFactoryInternal::shadowstep;
        creators["missing bleed and hfb"] = &RogueTriggerFactoryInternal::missing_bleed_and_hfb;
    }

private:
    static Trigger* adrenaline_rush(PlayerbotAI* botAI) { return new AdrenalineRushTrigger(botAI); }
    static Trigger* blade_flurry(PlayerbotAI* botAI)    { return new BladeFlurryTrigger(botAI); }
    static Trigger* killing_spree(PlayerbotAI* botAI)   { return new KillingSpreeTrigger(botAI); }
    static Trigger* blind(PlayerbotAI* botAI)           { return new BlindCcTrigger(botAI); }
    static Trigger* gouge(PlayerbotAI* botAI)           { return new GougeCcTrigger(botAI); }
    static Trigger* dismantle(PlayerbotAI* botAI)       { return new DismantleTrigger(botAI); }
    static Trigger* thistle_tea(PlayerbotAI* botAI)     { return new ThistleTeaTrigger(botAI); }
    static Trigger* distract(PlayerbotAI* botAI)        { return new DistractTrigger(botAI); }
    static Trigger* premeditation(PlayerbotAI* botAI)  { return new PremeditationTrigger(botAI); }
    static Trigger* shadowstep(PlayerbotAI* botAI)          { return new ShadowstepTrigger(botAI); }
    static Trigger* missing_bleed_and_hfb(PlayerbotAI* botAI) { return new MissingBleedAndHFBTrigger(botAI); }
    static Trigger* eviscerate_execute(PlayerbotAI* botAI) { return new EviscerationExecuteTrigger(botAI); }
    static Trigger* kick(PlayerbotAI* botAI) { return new KickInterruptSpellTrigger(botAI); }
    static Trigger* rupture(PlayerbotAI* botAI) { return new RuptureTrigger(botAI); }
    static Trigger* slice_and_dice(PlayerbotAI* botAI) { return new SliceAndDiceTrigger(botAI); }
    static Trigger* hunger_for_blood(PlayerbotAI* botAI) { return new HungerForBloodTrigger(botAI); }
    static Trigger* expose_armor(PlayerbotAI* botAI) { return new ExposeArmorTrigger(botAI); }
    static Trigger* kick_on_enemy_healer(PlayerbotAI* botAI) { return new KickInterruptEnemyHealerSpellTrigger(botAI); }
    static Trigger* unstealth(PlayerbotAI* botAI) { return new UnstealthTrigger(botAI); }
    static Trigger* sap(PlayerbotAI* botAI)                         { return new SapTrigger(botAI); }
    static Trigger* reach_sap_command_target(PlayerbotAI* botAI)   { return new ReachSapCommandTargetTrigger(botAI); }
    static Trigger* sap_command(PlayerbotAI* botAI)                { return new SapCommandTrigger(botAI); }
    static Trigger* in_stealth(PlayerbotAI* botAI) { return new InStealthTrigger(botAI); }
    static Trigger* no_stealth(PlayerbotAI* botAI) { return new NoStealthTrigger(botAI); }
    static Trigger* stealth(PlayerbotAI* botAI) { return new StealthTrigger(botAI); }
    static Trigger* stealth_break(PlayerbotAI* botAI) { return new StealthBreakTrigger(botAI); }
    static Trigger* reach_sap_target(PlayerbotAI* botAI) { return new ReachSapTargetTrigger(botAI); }
    static Trigger* sprint(PlayerbotAI* botAI) { return new SprintTrigger(botAI); }
    static Trigger* main_hand_weapon_no_enchant(PlayerbotAI* ai) { return new MainHandWeaponNoEnchantTrigger(ai); }
    static Trigger* off_hand_weapon_no_enchant(PlayerbotAI* ai) { return new OffHandWeaponNoEnchantTrigger(ai); }
    static Trigger* mh_needs_instant(PlayerbotAI* ai)      { return new MainHandNeedsInstantPoisonTrigger(ai); }
    static Trigger* mh_needs_deadly(PlayerbotAI* ai)       { return new MainHandNeedsDeadlyPoisonTrigger(ai); }
    static Trigger* mh_needs_wound(PlayerbotAI* ai)        { return new MainHandNeedsWoundPoisonTrigger(ai); }
    static Trigger* mh_needs_crippling(PlayerbotAI* ai)    { return new MainHandNeedsCripplingPoisonTrigger(ai); }
    static Trigger* mh_needs_mind_numbing(PlayerbotAI* ai) { return new MainHandNeedsMindNumbingPoisonTrigger(ai); }
    static Trigger* mh_needs_anesthetic(PlayerbotAI* ai)   { return new MainHandNeedsAnestheticPoisonTrigger(ai); }
    static Trigger* oh_needs_instant(PlayerbotAI* ai)      { return new OffHandNeedsInstantPoisonTrigger(ai); }
    static Trigger* oh_needs_deadly(PlayerbotAI* ai)       { return new OffHandNeedsDeadlyPoisonTrigger(ai); }
    static Trigger* oh_needs_wound(PlayerbotAI* ai)        { return new OffHandNeedsWoundPoisonTrigger(ai); }
    static Trigger* oh_needs_crippling(PlayerbotAI* ai)    { return new OffHandNeedsCripplingPoisonTrigger(ai); }
    static Trigger* oh_needs_mind_numbing(PlayerbotAI* ai) { return new OffHandNeedsMindNumbingPoisonTrigger(ai); }
    static Trigger* oh_needs_anesthetic(PlayerbotAI* ai)   { return new OffHandNeedsAnestheticPoisonTrigger(ai); }
    static Trigger* tricks_of_the_trade_on_main_tank(PlayerbotAI* ai)
    {
        return new TricksOfTheTradeOnMainTankTrigger(ai);
    }
    static Trigger* tricks_of_the_trade_on_dps(PlayerbotAI* ai)
    {
        return new TricksOfTradeDpsTrigger(ai);
    }
};

class RogueAiObjectContextInternal : public NamedObjectContext<Action>
{
public:
    RogueAiObjectContextInternal()
    {
        creators["riposte"] = &RogueAiObjectContextInternal::riposte;
        creators["mutilate"] = &RogueAiObjectContextInternal::mutilate;
        creators["sinister strike"] = &RogueAiObjectContextInternal::sinister_strike;
        creators["gouge"] = &RogueAiObjectContextInternal::gouge;
        creators["kidney shot"] = &RogueAiObjectContextInternal::kidney_shot;
        creators["rupture"] = &RogueAiObjectContextInternal::rupture;
        creators["slice and dice"] = &RogueAiObjectContextInternal::slice_and_dice;
        creators["hunger for blood"] = &RogueAiObjectContextInternal::hunger_for_blood;
        creators["eviscerate"]        = &RogueAiObjectContextInternal::eviscerate;
        creators["eviscerate execute"] = &RogueAiObjectContextInternal::eviscerate_execute;
        creators["safe eviscerate"]   = &RogueAiObjectContextInternal::safe_eviscerate;
        creators["sinister strike energy cap"] = &RogueAiObjectContextInternal::sinister_strike_energy_cap;
        creators["vanish"] = &RogueAiObjectContextInternal::vanish;
        creators["evasion"] = &RogueAiObjectContextInternal::evasion;
        creators["cloak of shadows"] = &RogueAiObjectContextInternal::cloak_of_shadows;
        creators["kick"] = &RogueAiObjectContextInternal::kick;
        creators["feint"] = &RogueAiObjectContextInternal::feint;
        creators["backstab"] = &RogueAiObjectContextInternal::backstab;
        creators["expose armor"] = &RogueAiObjectContextInternal::expose_armor;
        creators["kick on enemy healer"] = &RogueAiObjectContextInternal::kick_on_enemy_healer;
        creators["blade flurry"] = &RogueAiObjectContextInternal::blade_flurry;
        creators["adrenaline rush"] = &RogueAiObjectContextInternal::adrenaline_rush;
        creators["ambush"] = &RogueAiObjectContextInternal::ambush;
        creators["stealth"] = &RogueAiObjectContextInternal::stealth;
        creators["sprint"] = &RogueAiObjectContextInternal::sprint;
        creators["garrote"] = &RogueAiObjectContextInternal::garrote;
        creators["cheap shot"] = &RogueAiObjectContextInternal::cheap_shot;
        creators["blind"] = &RogueAiObjectContextInternal::blind;
        creators["unstealth"] = &RogueAiObjectContextInternal::unstealth;
        creators["rti sap"]                   = &RogueAiObjectContextInternal::sap;
        creators["reach sap target"]          = &RogueAiObjectContextInternal::reach_sap_target;
        creators["sap my target"]             = &RogueAiObjectContextInternal::sap_my_target;
        creators["reach sap command target"]  = &RogueAiObjectContextInternal::reach_sap_command_target;
        creators["cast sap command"]          = &RogueAiObjectContextInternal::cast_sap_command;
        creators["check stealth"] = &RogueAiObjectContextInternal::check_stealth;
        creators["envenom"] = &RogueAiObjectContextInternal::envenom;
        creators["tricks of the trade on main tank"]    = &RogueAiObjectContextInternal::tricks_of_the_trade_on_main_tank;
        creators["tricks of the trade on dps"]          = &RogueAiObjectContextInternal::tricks_of_the_trade_on_dps;
        creators["use instant poison on main hand"] = &RogueAiObjectContextInternal::use_instant_poison;
        creators["use deadly poison on off hand"] = &RogueAiObjectContextInternal::use_deadly_poison;
        creators["use instant poison on off hand"] = &RogueAiObjectContextInternal::use_instant_poison_off_hand;
        creators["use deadly poison on main hand"]    = &RogueAiObjectContextInternal::use_deadly_poison_mh;
        creators["use wound poison on main hand"]     = &RogueAiObjectContextInternal::use_wound_poison_mh;
        creators["use crippling poison on main hand"] = &RogueAiObjectContextInternal::use_crippling_poison_mh;
        creators["use mind-numbing poison on main hand"] = &RogueAiObjectContextInternal::use_mind_numbing_poison_mh;
        creators["use anesthetic poison on main hand"]   = &RogueAiObjectContextInternal::use_anesthetic_poison_mh;
        creators["use wound poison on off hand"]      = &RogueAiObjectContextInternal::use_wound_poison_oh;
        creators["use crippling poison on off hand"]  = &RogueAiObjectContextInternal::use_crippling_poison_oh;
        creators["use mind-numbing poison on off hand"] = &RogueAiObjectContextInternal::use_mind_numbing_poison_oh;
        creators["use anesthetic poison on off hand"]   = &RogueAiObjectContextInternal::use_anesthetic_poison_oh;
        creators["thistle tea"]                       = &RogueAiObjectContextInternal::thistle_tea;
        creators["fan of knives"] = &RogueAiObjectContextInternal::fan_of_knives;
        creators["killing spree"]  = &RogueAiObjectContextInternal::killing_spree;
        creators["cold blood"]     = &RogueAiObjectContextInternal::cold_blood;
        creators["blind on cc"]    = &RogueAiObjectContextInternal::blind_on_cc;
        creators["gouge on cc"]    = &RogueAiObjectContextInternal::gouge_on_cc;
        creators["dismantle"]      = &RogueAiObjectContextInternal::dismantle;
        creators["distract"]       = &RogueAiObjectContextInternal::distract;
        creators["hemorrhage"]     = &RogueAiObjectContextInternal::hemorrhage;
        creators["premeditation"]  = &RogueAiObjectContextInternal::premeditation;
        creators["shadowstep"]     = &RogueAiObjectContextInternal::shadowstep;
    }

private:
    static Action* adrenaline_rush(PlayerbotAI* botAI) { return new CastAdrenalineRushAction(botAI); }
    static Action* blade_flurry(PlayerbotAI* botAI) { return new CastBladeFlurryAction(botAI); }
    static Action* riposte(PlayerbotAI* botAI) { return new CastRiposteAction(botAI); }
    static Action* mutilate(PlayerbotAI* botAI) { return new CastMutilateAction(botAI); }
    static Action* sinister_strike(PlayerbotAI* botAI) { return new CastSinisterStrikeAction(botAI); }
    static Action* gouge(PlayerbotAI* botAI) { return new CastGougeAction(botAI); }
    static Action* kidney_shot(PlayerbotAI* botAI) { return new CastKidneyShotAction(botAI); }
    static Action* rupture(PlayerbotAI* botAI) { return new CastRuptureAction(botAI); }
    static Action* slice_and_dice(PlayerbotAI* botAI) { return new CastSliceAndDiceAction(botAI); }
    static Action* hunger_for_blood(PlayerbotAI* botAI) { return new CastHungerForBloodAction(botAI); }
    static Action* eviscerate(PlayerbotAI* botAI)         { return new CastEviscerateAction(botAI); }
    static Action* eviscerate_execute(PlayerbotAI* botAI) { return new CastEviscerateExecuteAction(botAI); }
    static Action* safe_eviscerate(PlayerbotAI* botAI)    { return new CastSafeEvisceratAction(botAI); }
    static Action* sinister_strike_energy_cap(PlayerbotAI* botAI) { return new CastSinisterStrikeEnergyCapAction(botAI); }
    static Action* vanish(PlayerbotAI* botAI) { return new CastVanishAction(botAI); }
    static Action* evasion(PlayerbotAI* botAI) { return new CastEvasionAction(botAI); }
    static Action* cloak_of_shadows(PlayerbotAI* botAI) { return new CastCloakOfShadowsAction(botAI); }
    static Action* kick(PlayerbotAI* botAI) { return new CastKickAction(botAI); }
    static Action* feint(PlayerbotAI* botAI) { return new CastFeintAction(botAI); }
    static Action* backstab(PlayerbotAI* botAI) { return new CastBackstabAction(botAI); }
    static Action* expose_armor(PlayerbotAI* botAI) { return new CastExposeArmorAction(botAI); }
    static Action* kick_on_enemy_healer(PlayerbotAI* botAI) { return new CastKickOnEnemyHealerAction(botAI); }
    static Action* ambush(PlayerbotAI* botAI) { return new CastAmbushAction(botAI); }
    static Action* stealth(PlayerbotAI* botAI) { return new CastStealthAction(botAI); }
    static Action* sprint(PlayerbotAI* botAI) { return new CastSprintAction(botAI); }
    static Action* garrote(PlayerbotAI* botAI) { return new CastGarroteAction(botAI); }
    static Action* cheap_shot(PlayerbotAI* botAI) { return new CastCheapShotAction(botAI); }
    static Action* blind(PlayerbotAI* botAI) { return new CastBlindAction(botAI); }
    static Action* check_stealth(PlayerbotAI* botAI) { return new CheckStealthAction(botAI); }
    static Action* sap(PlayerbotAI* botAI) { return new CastSapAction(botAI); }
    static Action* reach_sap_target(PlayerbotAI* botAI) { return new ReachSapTargetAction(botAI); }
    static Action* unstealth(PlayerbotAI* botAI) { return new UnstealthAction(botAI); }
    static Action* envenom(PlayerbotAI* ai) { return new CastEnvenomAction(ai); }
    static Action* tricks_of_the_trade_on_main_tank(PlayerbotAI* ai)
    {
        return new CastTricksOfTheTradeOnMainTankAction(ai);
    }
    static Action* tricks_of_the_trade_on_dps(PlayerbotAI* ai)
    {
        return new CastTricksOfTheTradeOnDpsAction(ai);
    }
    static Action* use_instant_poison(PlayerbotAI* ai)         { return new UseInstantPoisonAction(ai); }
    static Action* use_deadly_poison(PlayerbotAI* ai)          { return new UseDeadlyPoisonAction(ai); }
    static Action* use_instant_poison_off_hand(PlayerbotAI* ai){ return new UseInstantPoisonOffHandAction(ai); }
    static Action* use_deadly_poison_mh(PlayerbotAI* ai)       { return new UseDeadlyPoisonMhAction(ai); }
    static Action* use_wound_poison_mh(PlayerbotAI* ai)        { return new UseWoundPoisonMhAction(ai); }
    static Action* use_crippling_poison_mh(PlayerbotAI* ai)    { return new UseCripplingPoisonMhAction(ai); }
    static Action* use_mind_numbing_poison_mh(PlayerbotAI* ai) { return new UseMindNumbingPoisonMhAction(ai); }
    static Action* use_anesthetic_poison_mh(PlayerbotAI* ai)   { return new UseAnestheticPoisonMhAction(ai); }
    static Action* use_wound_poison_oh(PlayerbotAI* ai)        { return new UseWoundPoisonOhAction(ai); }
    static Action* use_crippling_poison_oh(PlayerbotAI* ai)    { return new UseCripplingPoisonOhAction(ai); }
    static Action* use_mind_numbing_poison_oh(PlayerbotAI* ai) { return new UseMindNumbingPoisonOhAction(ai); }
    static Action* use_anesthetic_poison_oh(PlayerbotAI* ai)   { return new UseAnestheticPoisonOhAction(ai); }
    static Action* thistle_tea(PlayerbotAI* ai)                { return new UseThistleTeaAction(ai); }
    static Action* fan_of_knives(PlayerbotAI* ai) { return new FanOfKnivesAction(ai); }
    static Action* killing_spree(PlayerbotAI* ai)  { return new CastKillingSpreeAction(ai); }
    static Action* cold_blood(PlayerbotAI* ai)     { return new CastColdBloodAction(ai); }
    static Action* blind_on_cc(PlayerbotAI* botAI) { return new CastBlindOnCcAction(botAI); }
    static Action* gouge_on_cc(PlayerbotAI* botAI) { return new CastGougeOnCcAction(botAI); }
    static Action* dismantle(PlayerbotAI* botAI)   { return new CastDismantleAction(botAI); }
    static Action* distract(PlayerbotAI* botAI)             { return new CastDistractAction(botAI); }
    static Action* hemorrhage(PlayerbotAI* botAI)           { return new CastHemorrhageAction(botAI); }
    static Action* premeditation(PlayerbotAI* botAI)        { return new CastPremeditationAction(botAI); }
    static Action* shadowstep(PlayerbotAI* botAI)           { return new CastShadowstepAction(botAI); }
    static Action* sap_my_target(PlayerbotAI* botAI)        { return new SapMyTargetAction(botAI); }
    static Action* reach_sap_command_target(PlayerbotAI* botAI) { return new ReachSapCommandTargetAction(botAI); }
    static Action* cast_sap_command(PlayerbotAI* botAI)     { return new CastSapCommandAction(botAI); }
};

class RogueValueContext : public NamedObjectContext<UntypedValue>
{
public:
    RogueValueContext()
    {
        creators["sap command target"] = &sap_command_target;
    }

private:
    static UntypedValue* sap_command_target(PlayerbotAI* botAI)
    {
        return new UnitManualSetValue(botAI, nullptr, "sap command target");
    }
};

SharedNamedObjectContextList<Strategy> RogueAiObjectContext::sharedStrategyContexts;
SharedNamedObjectContextList<Action> RogueAiObjectContext::sharedActionContexts;
SharedNamedObjectContextList<Trigger> RogueAiObjectContext::sharedTriggerContexts;
SharedNamedObjectContextList<UntypedValue> RogueAiObjectContext::sharedValueContexts;

RogueAiObjectContext::RogueAiObjectContext(PlayerbotAI* botAI)
    : AiObjectContext(botAI, sharedStrategyContexts, sharedActionContexts,
                      sharedTriggerContexts, sharedValueContexts)
{
}

void RogueAiObjectContext::BuildSharedContexts()
{
    BuildSharedStrategyContexts(sharedStrategyContexts);
    BuildSharedActionContexts(sharedActionContexts);
    BuildSharedTriggerContexts(sharedTriggerContexts);
    BuildSharedValueContexts(sharedValueContexts);
}

void RogueAiObjectContext::BuildSharedStrategyContexts(SharedNamedObjectContextList<Strategy>& strategyContexts)
{
    AiObjectContext::BuildSharedStrategyContexts(strategyContexts);
    strategyContexts.Add(new RogueStrategyFactoryInternal());
    strategyContexts.Add(new RogueCombatStrategyFactoryInternal());
    strategyContexts.Add(new RogueMhPoisonStrategyFactoryInternal());
    strategyContexts.Add(new RogueOhPoisonStrategyFactoryInternal());
}

void RogueAiObjectContext::BuildSharedActionContexts(SharedNamedObjectContextList<Action>& actionContexts)
{
    AiObjectContext::BuildSharedActionContexts(actionContexts);
    actionContexts.Add(new RogueAiObjectContextInternal());
}

void RogueAiObjectContext::BuildSharedTriggerContexts(SharedNamedObjectContextList<Trigger>& triggerContexts)
{
    AiObjectContext::BuildSharedTriggerContexts(triggerContexts);
    triggerContexts.Add(new RogueTriggerFactoryInternal());
}

void RogueAiObjectContext::BuildSharedValueContexts(SharedNamedObjectContextList<UntypedValue>& valueContexts)
{
    AiObjectContext::BuildSharedValueContexts(valueContexts);
    valueContexts.Add(new RogueValueContext());
}

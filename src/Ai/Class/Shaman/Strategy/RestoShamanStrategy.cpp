/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "RestoShamanStrategy.h"
#include "Playerbots.h"

RestoShamanStrategy::RestoShamanStrategy(PlayerbotAI* botAI) : GenericShamanStrategy(botAI)
{
    // No custom ActionNodeFactory needed
}

// ===== Trigger Initialization ===
void RestoShamanStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    GenericShamanStrategy::InitTriggers(triggers);

    // Totem Triggers
    triggers.push_back(new TriggerNode("call of the elements", { NextAction("call of the elements", 60.0f) }));
    triggers.push_back(new TriggerNode("low health", { NextAction("stoneclaw totem", 40.0f) }));
    triggers.push_back(new TriggerNode("medium mana", { NextAction("mana tide totem", ACTION_HIGH + 5) }));

    // Healing Triggers — keep resto spell *order* (Riptide → fast/big heals). Missing
    // spells (low level / untalented) are skipped via isPossible fallthrough. Priorities
    // use ACTION_*_HEAL so heals beat default DPS actions when someone is hurt.
    triggers.push_back(new TriggerNode("group heal setting", { NextAction("riptide on party", ACTION_MEDIUM_HEAL + 7),
                                                               NextAction("chain heal on party", ACTION_MEDIUM_HEAL + 6) }));

    triggers.push_back(new TriggerNode("party member critical health", { NextAction("riptide on party", ACTION_CRITICAL_HEAL + 5),
                                                                         NextAction("lesser healing wave on party", ACTION_CRITICAL_HEAL + 4),
                                                                         NextAction("healing wave on party", ACTION_CRITICAL_HEAL + 3) }));

    triggers.push_back(new TriggerNode("party member low health", { NextAction("riptide on party", ACTION_MEDIUM_HEAL + 5),
                                                                    NextAction("healing wave on party", ACTION_MEDIUM_HEAL + 4),
                                                                    NextAction("lesser healing wave on party", ACTION_MEDIUM_HEAL + 3) }));

    triggers.push_back(new TriggerNode("party member medium health", { NextAction("riptide on party", ACTION_MEDIUM_HEAL + 2),
                                                                       NextAction("healing wave on party", ACTION_MEDIUM_HEAL + 1),
                                                                       NextAction("lesser healing wave on party", ACTION_MEDIUM_HEAL) }));

    triggers.push_back(new TriggerNode("party member almost full health", { NextAction("riptide on party", ACTION_LIGHT_HEAL + 2),
                                                                            NextAction("lesser healing wave on party", ACTION_LIGHT_HEAL + 1) }));

    triggers.push_back(new TriggerNode("earth shield on main tank", { NextAction("earth shield on main tank", ACTION_HIGH + 7) }));

    // Dispel Triggers
    triggers.push_back(new TriggerNode("party member cleanse spirit poison", { NextAction("cleanse spirit poison on party", ACTION_DISPEL + 2) }));
    triggers.push_back(new TriggerNode("party member cleanse spirit disease", { NextAction("cleanse spirit disease on party", ACTION_DISPEL + 2) }));
    triggers.push_back(new TriggerNode("party member cleanse spirit curse",{ NextAction("cleanse spirit curse on party", ACTION_DISPEL + 2) }));

    // Range/Mana Triggers
    triggers.push_back(new TriggerNode("enemy too close for spell", { NextAction("flee", ACTION_MOVE + 9) }));
    // Above critical heals so an OOR ally moves first instead of wasting the tick on a failed cast.
    triggers.push_back(new TriggerNode("party member to heal out of spell range", { NextAction("reach party member to heal", ACTION_CRITICAL_HEAL + 6) }));
    triggers.push_back(new TriggerNode("water shield", { NextAction("water shield", 19.5f) }));
}

void ShamanHealerDpsStrategy::InitTriggers(std::vector<TriggerNode*>& triggers)
{
    triggers.push_back(new TriggerNode("healer should attack", { NextAction("flame shock", ACTION_DEFAULT + 0.2f),
                                                                 NextAction("lava burst", ACTION_DEFAULT + 0.1f),
                                                                 NextAction("lightning bolt", ACTION_DEFAULT) }));

    triggers.push_back( new TriggerNode("medium aoe and healer should attack", { NextAction("chain lightning", ACTION_DEFAULT + 0.3f) }));
}

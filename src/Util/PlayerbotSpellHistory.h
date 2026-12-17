/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#ifndef _PLAYERBOT_SPELL_HISTORY_H
#define _PLAYERBOT_SPELL_HISTORY_H

// From The Ashes core compatibility.
//
// Upstream mod-playerbots reaches cooldowns through Unit::GetSpellHistory() (AzerothCore #28578).
// The FTA core predates that refactor and keeps the older cooldown API on Unit, Player and Creature.
// GetSpellHistory(unit) returns a small facade with the SpellHistory method names, so call sites
// read like upstream: `GetSpellHistory(bot)->HasCooldown(id)` becomes
// `GetSpellHistory(bot)->HasCooldown(id)`.

#include "CharmInfo.h"
#include "Creature.h"
#include "Duration.h"
#include "Player.h"
#include "SpellInfo.h"
#include "Unit.h"

class PlayerbotSpellHistory
{
public:
    explicit PlayerbotSpellHistory(Unit* owner) : _owner(owner) {}

    // Lets the facade be used as `GetSpellHistory(unit)->Method()`, like the upstream pointer.
    PlayerbotSpellHistory* operator->() { return this; }

    bool HasCooldown(uint32 spellId) const { return _owner && _owner->HasSpellCooldown(spellId); }

    // Milliseconds left on the spell's own cooldown, 0 when ready.
    uint32 GetRemainingCooldown(uint32 spellId) const
    {
        if (!_owner)
            return 0;

        if (Player const* player = _owner->ToPlayer())
            return player->GetSpellCooldownDelay(spellId);

        if (Creature const* creature = _owner->ToCreature())
            return creature->GetSpellCooldown(spellId);

        return 0;
    }

    // The old API's third argument is a duration in milliseconds, as upstream's Milliseconds overload.
    void AddCooldown(uint32 spellId, uint32 itemId, Milliseconds duration)
    {
        if (_owner)
            _owner->AddSpellCooldown(spellId, itemId, uint32(duration.count()));
    }

    void ResetCooldown(uint32 spellId, bool update = false)
    {
        if (Player* player = _owner ? _owner->ToPlayer() : nullptr)
            player->RemoveSpellCooldown(spellId, update);
    }

    void ResetAllCooldowns()
    {
        if (Player* player = _owner ? _owner->ToPlayer() : nullptr)
            player->RemoveAllSpellCooldown();
    }

    bool HasGlobalCooldown(SpellInfo const* spellInfo) const
    {
        if (Player* player = _owner ? _owner->ToPlayer() : nullptr)
            return spellInfo && player->GetGlobalCooldownMgr().HasGlobalCooldown(spellInfo);

        return false;
    }

private:
    Unit* _owner;
};

inline PlayerbotSpellHistory GetSpellHistory(Unit* unit) { return PlayerbotSpellHistory(unit); }

#endif

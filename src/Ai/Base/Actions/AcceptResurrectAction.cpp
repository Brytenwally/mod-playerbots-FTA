/*
 * This file is part of the mod-playerbots module for AzerothCore. See AUTHORS file for Copyright
 * information; released under GNU GPL v2 license, redistribute/modify under version 2 of the License,
 * or (at your option) any later version.
 */

#include "AcceptResurrectAction.h"
#include "Event.h"
#include "Playerbots.h"

bool AcceptResurrectAction::Execute(Event event)
{
    if (bot->IsAlive())
        return false;

    if (!event.getPacket().empty())
    {
        WorldPacket p(event.getPacket());
        p.rpos(0);
        p >> _casterGuid;
    }

    if (!_casterGuid)
        return false;

    // FTA: the core has no corpse-reclaim delay on resurrect accepts, so no hold is needed.

    WorldPacket packet(CMSG_RESURRECT_RESPONSE, 8 + 1);
    packet << _casterGuid;
    packet << uint8(1);                                        // accept
    bot->GetSession()->HandleResurrectResponseOpcode(packet);  // queue the packet to get around race condition

    return true;
}

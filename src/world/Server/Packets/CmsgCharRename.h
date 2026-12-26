/*
Copyright (c) 2014-2026 AscEmu Team <http://www.ascemu.org>
This file is released under the MIT license. See README-MIT for more information.
*/

#pragma once

#include "ManagedPacket.h"
#include <cstdint>

namespace AscEmu::Packets
{
    class CmsgCharRename : public ManagedPacket
    {
    public:
        WoWGuid guid;
        std::string name;

        size_t size = 0;

        CmsgCharRename() : CmsgCharRename(0, "")
        {
        }

        CmsgCharRename(uint64_t guid, std::string name) :
            ManagedPacket(CMSG_CHAR_RENAME, 0),
            guid(guid),
            name(name)
        {
        }

    protected:
        bool internalDeserialise(WorldPacket& packet) override
        {
            size = packet.size();

            if (m_protocol.isMop())
            {
                guid[6] = packet.readBit();
                guid[3] = packet.readBit();
                guid[0] = packet.readBit();
                const uint32_t nameLen = static_cast<uint32_t>(packet.readBits(6));
                guid[1] = packet.readBit();
                guid[5] = packet.readBit();
                guid[7] = packet.readBit();
                guid[2] = packet.readBit();
                guid[4] = packet.readBit();

                packet.readByteSeq(guid[1]);
                packet.readByteSeq(guid[6]);
                packet.readByteSeq(guid[5]);

                name = packet.readString(nameLen);

                packet.readByteSeq(guid[2]);
                packet.readByteSeq(guid[4]);
                packet.readByteSeq(guid[3]);
                packet.readByteSeq(guid[7]);
                packet.readByteSeq(guid[0]);

                return true;
            }
            else if (m_protocol.expansion <= WoW::Expansion::_Cata)
            {
                uint64_t unpackedGuid;
                packet >> unpackedGuid >> name;

                guid.init(unpackedGuid);
                return true;
            }

            return false;
        }
    };
}

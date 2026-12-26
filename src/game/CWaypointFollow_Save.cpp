// CWaypointFollow_Save -- 0x0050D960 -- waypointfollow.cpp (CWaypointFollow::Save(ZSaveGame*)): write the behaviour's state to the save stream. Returns AL = 1.
//
//   uint32_t __thiscall CWaypointFollow_Save(void* this, void* stream);      // RET 4; EAX = (result of the last stream call & 0xFFFFFF00) | 1  (`mov al,1` after the calls)
//
//   [+0x08] &= ~0x40;
//   mode = [+0x19A]; m = (mode == 0) ? 0 : (mode == 1) ? 1 : (mode == 2) ? 2 : (uint32_t)stream;          // the fall-through value is the stream pointer itself (EBX = [esp+0x10])
//   stream << (this+0x72) [12 bytes] << (this+0x7E) [36 bytes] << (this+0xA2) [link tab, slot 0x20 of the stream]   // 0x0042BE80 / 0x0042BEC0 / 0x0042BFF0, all RET 4, ECX = stream
//   stream << [+0x14E] << [+0x152] << [+0x162] << [+0x15A] << [+0x15E]  (4-byte values, 0x0042BDC0)
//   stream << (this+0x166) << (this+0x172) << (this+0x17E) << (this+0x18A)  (12-byte vectors, 0x0042BE80)
//   stream << [+0x196] << m  (0x0042BDC0)   stream << b[+0x19E] << b[+0x19F] << b[+0x1A0] << b[+0x1A1]  (zero-extended bytes, 0x0042BE00)
//
// Callee-EAX: all five stream callees (0x0042BDC0, 0x0042BE00, 0x0042BE80, 0x0042BEC0, 0x0042BFF0) end in `mov eax,esi` (= the stream), i.e. they write ALL of EAX on their only path, so the
// last call's result is the upper 24 bits of the returned EAX and a plain call is enough (read from their asm). Receiver of every call is the stream object (callees are direct, not virtual).
// Verified in the function lab (tests/lab/CWaypointFollow_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CWaypointFollow_Save(void* self, void* /*edx*/, void* stream) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    const uint32_t flags = h2::rd<uint32_t>(self, 0x08);
    const uint32_t mode = h2::rd<uint32_t>(self, 0x19A);
    h2::wr<uint32_t>(self, 0x08, flags & 0xFFFFFFBFu);
    uint32_t m;
    if (mode == 0) m = 0;
    else if (mode == 1) m = 1;
    else if (mode == 2) m = 2;
    else m = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    h2::callThis<uint32_t>(0x0042BE80, stream, static_cast<void*>(me + 0x72));
    h2::callThis<uint32_t>(0x0042BEC0, stream, static_cast<void*>(me + 0x7E));
    h2::callThis<uint32_t>(0x0042BFF0, stream, static_cast<void*>(me + 0xA2));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x14E));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x152));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x162));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x15A));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x15E));
    h2::callThis<uint32_t>(0x0042BE80, stream, static_cast<void*>(me + 0x166));
    h2::callThis<uint32_t>(0x0042BE80, stream, static_cast<void*>(me + 0x172));
    h2::callThis<uint32_t>(0x0042BE80, stream, static_cast<void*>(me + 0x17E));
    h2::callThis<uint32_t>(0x0042BE80, stream, static_cast<void*>(me + 0x18A));
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x196));
    h2::callThis<uint32_t>(0x0042BDC0, stream, m);
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x19E)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x19F)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x1A0)));
    const uint32_t last = h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x1A1)));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

// ZExplosive vtable slot 5 -- 0x00504C90 -- save the explosive to a ZSaveGame stream: the ZGEOM base writer first, then the fields of the explosive.
//
//   uint32_t __thiscall ZExplosive_vf005(ZExplosive* this, ZSaveGame* stream);       // RET 4; EAX = see below (a "bool" that is NOT a clean 0/1)
//
// r = 0x0043BBF0(this, stream)                       (__thiscall, RET 4: the ZGEOM slot-5 writer; ends with `mov al,1`)
// if (AL(r) == 0) return r;                          (EAX = the callee's EAX unchanged, `pop edi; pop esi; ret 4`; the real callee always returns AL = 1, so this path is
//                                                     only reachable with a different callee)
// stream << (uint32_t)byte [this+0x18]  x3           (0x0042BE00, operator<<(bool): bytes +0x18, +0x19, +0x1A, each zero-extended into the pushed dword)
// stream << dword [this+0x1E], [+0x22], [+0x26], [+0x32]   (0x0042BDC0, operator<<(int); unaligned dwords)
// stream << 0x00424310(sys98, dword [this+0x3A])     (sys98 = [0x006A8C64]->0x98; the dword is read BEFORE the global; result = a geometry reference pushed to 0x0042BDC0)
// stream << dword [this+0x54], [+0x36], [+0x2E], [+0x2A]   (0x0042BDC0)
// stream << (uint32_t)word [this+0x3E], [+0x40]      (0x0042BD80, operator<<(short): zero-extended words)
// return (r2 & 0xFFFFFF00) | 1                       (`mov al,1` rewrites ONLY AL: bits 8..31 stay what the last call (0x0042BD80, `mov eax,esi` = the stream pointer) left;
//                                                     NOT a clean bool, declared uint32_t)
// Every field is read at the moment the original reads it (after the previous call: a callee may change the object).
//
// Callee EAX audit: 0x0043BBF0 writes the whole of EAX before its final `mov al,1`; 0x0042BE00 / 0x0042BDC0 / 0x0042BD80 end in `mov eax,esi`; 0x00424310 is `mov ecx,[ecx+4]; jmp 0x004283E0`
// and its result is only pushed as an argument. None of the returned EAX values can be the caller's EAX, so plain calls are enough (no preload thunk).
// Global read: 0x006A8C64 (g_pSysInterface pointer, used unchecked).
// Verified in the function lab (tests/lab/ZExplosive_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZExplosive_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043BBF0, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x18)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x19)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x1A)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x1E));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x22));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x26));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x32));
    const uint32_t geomRef = rd<uint32_t>(self, 0x3A);
    void* const helper = rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::callThis<uint32_t>(0x00424310, helper, geomRef);
    h2::callThis<uint32_t>(0x0042BDC0, stream, ref);
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x54));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x36));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x2E));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x2A));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(rd<uint16_t>(self, 0x3E)));
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(rd<uint16_t>(self, 0x40)));
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

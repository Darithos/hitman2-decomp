// ZOnScreenDisplay vtable slot 5 -- 0x00561C80 -- save the on-screen-display state to a save-game stream: base save, then 11 bytes, 3 dwords, 1 byte, 1 dword, 1 dword.
//
//   uint32_t __thiscall ZOnScreenDisplay_vf005(ZOnScreenDisplay* this, ZSaveGame* stream);       // RET 4; AL = 1/0 (bool), the upper bits of EAX are NOT 0, see below
//
// r = callThis(0x0043BBF0, this, stream);                    // ZGEOM_vf005 (base save); `test al,al`
// if ((r & 0xFF) == 0) return r;                             // EAX untouched after the call: the callee's EAX, in full
// stream->WriteByte(this[OFF]) for OFF in  0x609, 0x602, 0x605, 0x606, 0x604, 0x608, 0x603, 0x60A, 0x607, 0x60D, 0x60E     (callThis 0x0042BE00, ECX = stream, arg = zero-extended byte)
// stream->WriteDword(*(uint32_t*)(this + OFF)) for OFF in 0x671, 0x615, 0x611                                               (callThis 0x0042BDC0, arg = unaligned dword)
// stream->WriteByte(this[0x60F]);   stream->WriteDword(this + 0x619);                                                         (0x0042BE00, 0x0042BDC0)
// r = callThis(0x0042C0B0, stream, *(uint32_t*)(this + 0x6C1));     // write a handle (converted by the callee)
// return (r & 0xFFFFFF00) | 1;                               // `mov al,1`: only AL is written, bits 8..31 stay the EAX the LAST call left (0x0042C0B0 returns its ECX, the stream)
//
// Every field is read right before its call (after the previous callee ran), as in the original. The byte arguments are pushed zero-extended (`xor eax,eax; mov al,[..]`).
//
// EAX AT THE RET (this is what the original really returns): the success path writes only AL, so EAX = (stream pointer & 0xFFFFFF00) | 1 as long as the last callee returns its
// ECX (0x0042C0B0 ends in `mov eax,esi`, esi = ECX = stream); the C++ below does not assume that, it uses the callee's actual result. The 0x0042BE00 / 0x0042BDC0 / 0x0042C0B0 /
// 0x0043BBF0 targets write all of EAX on every path (checked in the asm and with tools/audit_callee_eax.py), so no preload thunk is needed. The early-exit path (AL == 0 from
// 0x0043BBF0) is dead in the real game (that callee always ends in `mov al,1`) but is reproduced anyway.
// Verified in the function lab (tests/lab/ZOnScreenDisplay_vf005.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZOnScreenDisplay_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t r0 = h2::callThis<uint32_t>(0x0043BBF0, self, stream);
    if ((r0 & 0xFFu) == 0u) return r0;
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x609)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x602)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x605)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x606)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x604)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x608)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x603)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x60A)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x607)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x60D)));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x60E)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x671));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x615));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x611));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x60F)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x619));
    const uint32_t r = h2::callThis<uint32_t>(0x0042C0B0, stream, rd<uint32_t>(self, 0x6C1));
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

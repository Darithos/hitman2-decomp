// ZROOM vtable slot 6 -- 0x0044EC80 -- load the room from a stream object: run the base loader (0x0043F130), then read five more fields from the stream into this+0x87, +0x8B, +0xB3, a
// 4-byte local (an optional sub-object marker: when non-zero a 0x1C-byte sub-object is created, stored at +0x97 and announced to the stream) and +0x9F.
//
//   uint32_t __thiscall ZROOM_vf006(ZROOM* this, ZStream* a1);        // RET 4; EAX = see below
//
//   r0 = callThis(0x0043F130, this, a1);                  // base loader (RET 4, returns bool in AL)
//   if (AL(r0) == 0) return r0;                           // EAX = the callee's full EAX, low byte 0 (in the game 0x0043F130 always ends with AL = 1, so this branch is never taken there)
//   callThis(0x0042BDE0, a1, this + 0x87);                // stream read of 4 bytes into the pointer (RET 4); the callee returns its `this` (= a1) in EAX
//   callThis(0x0042BDE0, a1, this + 0x8B);
//   callThis(0x0042BDE0, a1, this + 0xB3);
//   uint32_t v;  callThis(0x0042BDE0, a1, &v);            // the original passes the address of its own incoming ARGUMENT slot (lea eax,[esp+0x1C]) and re-reads it afterwards:
//                                                         // a 4-byte local is the exact equivalent (the stream call writes 4 bytes, and the slot is dead after the RET anyway)
//   if (v != 0) {
//       p = cdecl 0x004DFA10(0x1C);                       // allocator (add esp,4)
//       r = p ? callThis(0x005ADE50, p, 0x20, 0) : 0;      // sub-object constructor (RET 8), the RESULT is stored (and equals p in the game)
//       [this + 0x97] = r;                                // unaligned dword store
//       a1.vf10(r);                                       // call [vtable + 0x28], __thiscall, ONE stack arg; its result is dead
//   }
//   last = callThis(0x0042BDE0, a1, this + 0x9F);
//   return (last & 0xFFFFFF00) | 1;                       // `mov al,1` after the call: bits 8..31 are what the last stream call returned (0x0042BDE0 ends with `mov eax,esi` on its single RET)
//
// Callee-EAX: 0x0043F130 and 0x0042BDE0 both write EAX on every path before returning (0x0043F130's upper bits come from calls inside it, never from the caller's EAX), so plain calls are exact
// and no preload is needed. The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable). Verified in the function lab (tests/lab/ZROOM_vf006.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZROOM_vf006(void* self, void* /*edx*/, void* a1) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    const uint32_t r0 = h2::callThis<uint32_t>(0x0043F130, self, a1);
    if ((r0 & 0xFFu) == 0u) return r0;
    h2::callThis<uint32_t>(0x0042BDE0, a1, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(base + 0x87)));
    h2::callThis<uint32_t>(0x0042BDE0, a1, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(base + 0x8B)));
    h2::callThis<uint32_t>(0x0042BDE0, a1, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(base + 0xB3)));
    uint32_t v = 0;                                         // the 4-byte slot the stream call fills (the original's incoming argument slot)
    h2::callThis<uint32_t>(0x0042BDE0, a1, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&v)));
    if (v != 0u) {
        const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 0x1Cu);
        uint32_t r;
        if (p != 0u) r = h2::callThis<uint32_t>(0x005ADE50, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0x20u, 0u);
        else r = 0u;
        wr<uint32_t>(self, 0x97, r);
        h2::vcall<uint32_t>(a1, 10, r);
    }
    const uint32_t last = h2::callThis<uint32_t>(0x0042BDE0, a1, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(base + 0x9F)));
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

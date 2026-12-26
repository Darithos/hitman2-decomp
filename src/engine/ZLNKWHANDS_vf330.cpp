// ZLNKWHANDS vtable slot 330 -- 0x004818B0 -- result code of a check on `x`: 0x3E7 when the engine flag is set or x resolves to something that is neither type-193 nor type-194; else forwards to vf191 of this.vf329(x).
//
//   uint32_t __thiscall ZLNKWHANDS_vf330(ZLNKWHANDS* this, ZObj* x);          // RET 4; EAX = 0x3E7, 0, or the result of vf191 (see below)
//
// if (([0x006A8C64]->0x98)->0xB98 != 0) return 0x3E7;                        // global pointer chain, byte test
// a = x.vf203();                                                             // vtable +0x32C
// if (a != 0 && (a.vf193() & 0xFF) == 0 && (a.vf194() & 0xFF) == 0) return 0x3E7;     // vtable +0x304, +0x308: only AL tested
// b = this.vf329(x);  if (b == 0) return 0;                                  // vtable +0x524 (slot 329, 1 stack arg); EAX = b = 0
// if ((b.vf115(0x1007D8) & 0xFF) == 0) return 0;                             // vtable +0x1CC; `xor eax,eax`
// return b.vf191();                                                          // vtable +0x2FC: the LAST call, its EAX is the result (tail position)
// Callee-EAX: the audit finds no slot-191 target (11 classes) that returns without writing all of EAX, so the plain call returns the original's EAX (EAX at that call is the vtable pointer of b).
// Global read: 0x006A8C64 (pointer, read once, first instruction; the engine object at +0x98 is dereferenced for the byte at +0xB98). Verified in tests/lab/ZLNKWHANDS_vf330.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZLNKWHANDS_vf330(void* self, void* /*edx*/, void* x) {
    const void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    if (h2::rd<uint8_t>(eng, 0xB98) != 0) return 0x3E7u;
    void* const a = h2::vcall<void*>(x, 203);
    if (a != nullptr) {
        if ((h2::vcall<uint32_t>(a, 193) & 0xFFu) == 0u && (h2::vcall<uint32_t>(a, 194) & 0xFFu) == 0u) return 0x3E7u;
    }
    void* const b = h2::vcall<void*>(self, 329, x);
    if (b == nullptr) return 0u;
    if ((h2::vcall<uint32_t>(b, 115, 0x1007D8u) & 0xFFu) == 0u) return 0u;
    return h2::vcall<uint32_t>(b, 191);
}

} // namespace h2::impl

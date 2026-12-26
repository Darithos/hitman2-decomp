// FUN_004c7ed0 -- 0x004C7ED0 -- cameracontrol.cpp: returns one of two float constants depending on what the geometry object behind this+0xB9 says (result in ST0).
//
//   float __thiscall FUN_004c7ed0(void* this);        // plain RET, no stack argument (ECX = this, read first: `mov esi,ecx`); result in ST0 (`fld dword ptr [const]`)
//
//   eng  = [g_pSysInterface (0x006A8C64) + 0x98];                         // read twice, once per lookup (the global is re-read after the virtual call)
//   obj  = 0x00424330(eng, this[0xB9]);                                   // __thiscall, one stack argument, RET 4 (GeomRefToPtr); unchecked deref: mov edx,[eax]
//   slot = this (the original's `push ecx` is a 4-byte local that holds the CALLER's ECX = this until the callee writes it)
//   obj.vf70(word this[0x7E], &slot, 0);                                  // call [vt+0x118], three stack arguments, ECX = obj (slot 70 as in CCHECKOBJINOBJ_Update; receiver = a ZGEOM-family object)
//   g2   = 0x00424330([g_pSysInterface+0x98] (re-read), slot);            // slot re-read from memory after the call
//   if (g2 != 0 && g2.vf115(0x200074) (AL only: test al,al) && g2.vf257() == 0) return (float)[0x00640A60];
//   return (float)[0x0063B7F0];
//
// Slot numbers: 0x118/4 = 70, 0x1CC/4 = 115, 0x404/4 = 257: read from the call instructions; the receiver is the object returned by the lookup (any class of the ZGEOM family, not a vtable
// stored by a constructor here). Each virtual call's pushes are all popped by that call (3, 1, 0): no leftover push, rule (m) not applied; the stack local is 4 bytes (the one `push ecx`).
// The two results are loaded with `fld` from .rdata constants (read live); the compare of slot 115 is `test al,al`, slot 257 `test eax,eax` (full EAX), neither result reaches ST0/EAX.
// Verified in the function lab (tests/lab/FUN_004c7ed0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

float __fastcall FUN_004c7ed0(void* self, void* /*edx*/) {
    volatile uint32_t slot = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));      // `push ecx`: the caller's ECX, a slot the callee may overwrite
    const uint32_t ref = h2::rd<uint32_t>(self, 0xB9);
    void* const eng1 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const obj = h2::callThis<void*>(0x00424330, eng1, ref);
    const uint32_t word = h2::rd<uint16_t>(self, 0x7E);
    h2::vcall<uint32_t>(obj, 70, word, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&slot)), 0u);
    const uint32_t key = slot;
    void* const eng2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const g2 = h2::callThis<void*>(0x00424330, eng2, key);
    if (g2 != nullptr) {
        const uint32_t r = h2::vcall<uint32_t>(g2, 115, 0x200074u);
        if ((r & 0xFFu) != 0u) {
            if (h2::vcall<uint32_t>(g2, 257) == 0u) return h2::g<float>(0x00640A60);
        }
    }
    return h2::g<float>(0x0063B7F0);
}

} // namespace h2::impl

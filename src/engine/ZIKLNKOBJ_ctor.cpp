// ZIKLNKOBJ constructor -- 0x00470000 -- base-class constructor, two embedded sub-objects, a heap helper object (8 bytes), three word-sized settings read from the engine data base and the
// field defaults.
//
//   ZIKLNKOBJ* __thiscall ZIKLNKOBJ_ctor(ZIKLNKOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12; EAX = this on the only path
//
//   callThis(0x0047BAD0, this, a1, a2, a3);                       // base constructor (RET 12, result ignored)
//   [0x143] = 0;  callThis(0x0046F990, this + 0x153, this);       // sub-object init (RET 4)   -- the [0x143] store comes BEFORE the call
//   callThis(0x0046F990, this + 0x1A0, this);
//   [0x00] = 0x006485D0 (vtable);  [0x13B] = 0;
//   [0x143] = 0;                                                   // the original guards this second store with `this+0x143 != &arg3-slot` (an address in its own frame): always true
//   [0x136] (byte) = 0;  [0x1ED] = 0x43200000 (100.0f);  [0x1F1] = 0;
//   p = cdecl 0x004DFA10(8);                                       // allocator wrapper (plain RET, caller `add esp,4`)
//   h = p ? callThis(0x00472250, p, this) : 0;                     // RET 4; `mov eax,ecx; ...; mov [eax],0; mov [eax+4],arg; ret 4` (writes EAX fully, = p): constructs the helper
//   [0x1F5] = h;  [0x105] = 0;
//   [0x147] = (uint16_t) engine.vf4206E0(0x00686A70, 0, 0x00686A84, 0x138);     // engine = [0x006A8C64] -> +0x98, re-read for EVERY call; thiscall, 4 stack args (RET 16); WORD store of AX
//   [0x149] = (uint16_t) ...(0x00686A5C, 0, 0x00686A84, 0x139);
//   [0x14D] = (uint16_t) ...(0x00686A4C, 0, 0x00686A84, 0x13A);
//   [0x14F] = 0;  [0x120] = [0x124] = [0x12C] = [0x128] = [0x130] = 0;  [0x134] = [0x135] = [0x11D] = [0x11E] = 0 (bytes);  [0x109] = [0x10D] = [0x111] = [0x115] = [0x119] = 0;  [0x11F] = 0 (byte);
//   return this;
//
// EAX AT THE RET: `mov eax,esi` = the object pointer (single ret); no callee result reaches EAX (0x00472250's result is stored, not returned; it writes EAX fully: audit_callee_eax leaky=False).
// The MSVC 6 exception frame (push -1 / handler 0x0062DB13 / fs:[0], the state byte updates 0 -> 1 -> 0) is NOT reproduced (not observable). Also not reproduced: the original's stores into its own
// (dead) argument slot [esp+0x28] (= the third argument's stack slot receives the allocator result).
// Globals: 0x006A8C64 (g_pSysInterface pointer, read 3 times, used unchecked; engine field +0x98 used unchecked). 0x00686A4C / 0x00686A5C / 0x00686A70 / 0x00686A84 are passed by address (h2::gaddr).
// Not driven: the allocator returning NULL is driven (no dereference of p on that path); the original's `this+0x143 == &frame slot` skip path is unreachable for a real object.
// Verified in the function lab (tests/lab/ZIKLNKOBJ_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t G(uintptr_t addr) { return A(h2::gaddr(addr)); }
// engine = [g_pSysInterface] -> +0x98 (the global and the field are read afresh for every call); AX of the result is stored
inline uint16_t getSetting(uint32_t nameAddr, uint32_t line) {
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, engine, G(nameAddr), 0u, G(0x00686A84), line));
}
} // namespace

uint32_t __fastcall ZIKLNKOBJ_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    const uint32_t me = A(self);
    h2::callThis<uint32_t>(0x0047BAD0, self, a1, a2, a3);
    wr<uint32_t>(self, 0x143, 0u);
    h2::callThis<uint32_t>(0x0046F990, base + 0x153, me);
    h2::callThis<uint32_t>(0x0046F990, base + 0x1A0, me);
    wr<uint32_t>(self, 0x00, 0x006485D0u);
    wr<uint32_t>(self, 0x13B, 0u);
    wr<uint32_t>(self, 0x143, 0u);
    wr<uint8_t>(self, 0x136, 0u);
    wr<uint32_t>(self, 0x1ED, 0x43200000u);
    wr<uint32_t>(self, 0x1F1, 0u);
    const uint32_t p = h2::callCdecl<uint32_t>(0x004DFA10, 8u);
    uint32_t h = 0u;
    if (p != 0u) h = h2::callThis<uint32_t>(0x00472250, reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), me);
    wr<uint32_t>(self, 0x1F5, h);
    wr<uint32_t>(self, 0x105, 0u);
    wr<uint16_t>(self, 0x147, getSetting(0x00686A70, 0x138));
    wr<uint16_t>(self, 0x149, getSetting(0x00686A5C, 0x139));
    wr<uint16_t>(self, 0x14D, getSetting(0x00686A4C, 0x13A));
    wr<uint32_t>(self, 0x14F, 0u);
    wr<uint32_t>(self, 0x120, 0u);
    wr<uint32_t>(self, 0x124, 0u);
    wr<uint32_t>(self, 0x12C, 0u);
    wr<uint32_t>(self, 0x128, 0u);
    wr<uint32_t>(self, 0x130, 0u);
    wr<uint8_t>(self, 0x134, 0u);
    wr<uint8_t>(self, 0x135, 0u);
    wr<uint8_t>(self, 0x11D, 0u);
    wr<uint8_t>(self, 0x11E, 0u);
    wr<uint32_t>(self, 0x109, 0u);
    wr<uint32_t>(self, 0x10D, 0u);
    wr<uint32_t>(self, 0x111, 0u);
    wr<uint32_t>(self, 0x115, 0u);
    wr<uint32_t>(self, 0x119, 0u);
    wr<uint8_t>(self, 0x11F, 0u);
    return me;
}

} // namespace h2::impl

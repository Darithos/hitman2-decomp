// ZExplosive constructor -- 0x00504220 -- base-class constructor, the explosive's defaults (vtable, flags, delays/radius floats, two empty fields) and nine word-sized
// settings read from the engine data base.
//
//   ZExplosive* __thiscall ZExplosive_ctor(ZExplosive* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12; EAX = this
//
//   callThis(0x00455100, this, a1, a2, a3);                  // base constructor (RET 12, result ignored)
//   [0x2E] = 0;  [0x32] = 0;  [0x00] = 0x006571E0 (vtable);  [0x18] = 0 (byte);  [0x19] = 0 (byte);  [0x1A] = 1 (byte);  [0x1E] = 1000.0f (0x447A0000);  [0x22] = 100.0f (0x42C80000);
//   [0x32] = 0 again and [0x26] = 0; [0x2A] = 0; [0x2E] = 0 again   (the two repeated stores sit behind `address != &arg3` guards: stack-address compares, never equal for an object that
//                                                                    does not overlap the caller's argument slot, so they always execute: the final memory is the same)
//   [0x42] = (uint16_t) engine.vf4206E0(0x00687EEC, 0, 0x0068D954, 0x98);  [0x44] = ...(0x0068BD74, 0, 0x0068D954, 0x99);  [0x46] = ...(0x0068DA04, .., 0x9A);  [0x48] = ...(0x0068D9F8, .., 0x9B);
//   [0x4A] = ...(0x0068D9E0, .., 0x9C);  [0x4C] = ...(0x0068D9C8, .., 0x9D);  [0x50] = ...(0x0068D9AC, .., 0x9E);  [0x52] = ...(0x0068D994, .., 0x9F);  [0x4E] = ...(0x0068D980, .., 0xA0);
//        engine = [0x006A8C64] -> +0x98 (the global and the field are RE-READ for every call); thiscall, 4 stack args (RET 16); only AX is stored (a WORD store)
//   [0x1B] = 0 (byte);  [0x1D] = 0 (byte);  return this;
// EAX AT THE RET: `mov eax,esi` -- the object pointer (single ret). Callee-EAX: no callee result reaches EAX (the 0x004206E0 results are truncated to AX and stored; 0x004206E0 and 0x00455100
// write EAX on every path: tools/audit_callee_eax.py leaky() says False for both).
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read 9 times, used unchecked); 0x00687EEC / 0x0068BD74 / 0x0068D954 / 0x0068DA04 / 0x0068D9F8 / 0x0068D9E0 / 0x0068D9C8 / 0x0068D9AC / 0x0068D994 /
// 0x0068D980 are passed by ADDRESS (h2::gaddr).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable). The guard compares against the address of the caller's argument slot are not reproduced (always true).
// Unchecked by the lab: an object that overlaps the caller's third-argument slot (the guards would then skip a redundant store of 0).
// Verified in the function lab (tests/lab/ZExplosive_ctor.cpp).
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
// engine = [g_pSysInterface] -> +0x98 (the global and the field are read afresh for every call)
inline uint16_t getSetting(uint32_t nameAddr, uint32_t a4) {
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, engine, G(nameAddr), 0u, G(0x0068D954), a4));
}
} // namespace

uint32_t __fastcall ZExplosive_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    wr<uint32_t>(self, 0x2E, 0u);
    wr<uint32_t>(self, 0x32, 0u);
    wr<uint32_t>(self, 0x00, 0x006571E0u);
    wr<uint8_t>(self, 0x18, 0u);
    wr<uint8_t>(self, 0x19, 0u);
    wr<uint8_t>(self, 0x1A, 1u);
    wr<uint32_t>(self, 0x1E, 0x447A0000u);
    wr<uint32_t>(self, 0x22, 0x42C80000u);
    wr<uint32_t>(self, 0x32, 0u);
    wr<uint32_t>(self, 0x26, 0u);
    wr<uint32_t>(self, 0x2A, 0u);
    wr<uint32_t>(self, 0x2E, 0u);
    wr<uint16_t>(self, 0x42, getSetting(0x00687EEC, 0x98u));
    wr<uint16_t>(self, 0x44, getSetting(0x0068BD74, 0x99u));
    wr<uint16_t>(self, 0x46, getSetting(0x0068DA04, 0x9Au));
    wr<uint16_t>(self, 0x48, getSetting(0x0068D9F8, 0x9Bu));
    wr<uint16_t>(self, 0x4A, getSetting(0x0068D9E0, 0x9Cu));
    wr<uint16_t>(self, 0x4C, getSetting(0x0068D9C8, 0x9Du));
    wr<uint16_t>(self, 0x50, getSetting(0x0068D9AC, 0x9Eu));
    wr<uint16_t>(self, 0x52, getSetting(0x0068D994, 0x9Fu));
    wr<uint16_t>(self, 0x4E, getSetting(0x0068D980, 0xA0u));
    wr<uint8_t>(self, 0x1B, 0u);
    wr<uint8_t>(self, 0x1D, 0u);
    return A(self);
}

} // namespace h2::impl

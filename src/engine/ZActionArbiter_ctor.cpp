// ZActionArbiter constructor -- 0x004611F0 -- base-class constructor, two embedded sub-objects, four word-sized settings read from the engine data base, and the field defaults.
//
//   ZActionArbiter* __thiscall ZActionArbiter_ctor(ZActionArbiter* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12; EAX = this
//
//   callThis(0x00444DA0, this, a1, a2, a3);                    // base constructor (RET 12, result ignored)
//   [0x2C] = 0;  callThis(0x005ADE50, this + 0x40, 0x10, 5);   // list sub-object constructor (RET 8): args (0x10, 5), the [0x2C] store comes BEFORE the call
//   callThis(0x005B2900, this + 0x68);                          // empty ZString (RET 0)
//   [0xE8] = 0;  [0x101] = 0;  [0x10D] = 0;  callThis(0x005B2900, this + 0x115);
//   [0x00] = 0x00647328;  [0x34] = 0;  [0x5C] = 0;  [0x101] = 0xFFFFFC00;  [0x10D] = 0xFFFFFC00;     // (the original guards the last two with `address != &local` compares against
//                                                                                                     // an address in its own stack frame: always true for a heap/arena object)
//   [0xFD] = 0;  [0x111] = 0;
//   [0x60] = (uint16_t) engine.vf4206E0(0x00686468, 0, 0x00686478, 0x23);        // engine = [0x006A8C64] -> +0x98 (RE-READ for each call); thiscall, 4 stack args (RET 16); only AX is stored (a WORD store)
//   [0x62] = (uint16_t) ...(0x00686458, 0, 0x00686478, 0x24);   [0x1A9] = 0;
//   [0x66] = (uint16_t) ...(0x0068644C, 0, 0x00686478, 0x27);
//   [0x64] = (uint16_t) ...(0x0068643C, 0, 0x00686478, 0x28);
//   [0x20] = [0x24] = [0x28] = [0x2C] = [0x30] = 0;  [0x6B3] = 0;  return this;
// EAX AT THE RET: `mov eax,esi` -- the object pointer (single ret). Callee-EAX: no callee result reaches EAX (the 0x004206E0 results are truncated to AX and stored).
// Globals: 0x006A8C64 (g_pSysInterface, pointer, read 4 times, used unchecked); 0x00686468 / 0x00686458 / 0x0068644C / 0x0068643C / 0x00686478 are passed by ADDRESS (h2::gaddr).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZActionArbiter_ctor.cpp).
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
    return static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, engine, G(nameAddr), 0u, G(0x00686478), a4));
}
} // namespace

uint32_t __fastcall ZActionArbiter_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00444DA0, self, a1, a2, a3);
    wr<uint32_t>(self, 0x2C, 0u);
    h2::callThis<uint32_t>(0x005ADE50, base + 0x40, 0x10u, 5u);
    h2::callThis<uint32_t>(0x005B2900, base + 0x68);
    wr<uint32_t>(self, 0xE8, 0u);
    wr<uint32_t>(self, 0x101, 0u);
    wr<uint32_t>(self, 0x10D, 0u);
    h2::callThis<uint32_t>(0x005B2900, base + 0x115);
    wr<uint32_t>(self, 0x00, 0x00647328u);
    wr<uint32_t>(self, 0x34, 0u);
    wr<uint32_t>(self, 0x5C, 0u);
    wr<uint32_t>(self, 0x101, 0xFFFFFC00u);
    wr<uint32_t>(self, 0x10D, 0xFFFFFC00u);
    wr<uint32_t>(self, 0xFD, 0u);
    wr<uint32_t>(self, 0x111, 0u);
    wr<uint16_t>(self, 0x60, getSetting(0x00686468, 0x23u));
    wr<uint16_t>(self, 0x62, getSetting(0x00686458, 0x24u));
    wr<uint32_t>(self, 0x1A9, 0u);
    wr<uint16_t>(self, 0x66, getSetting(0x0068644C, 0x27u));
    wr<uint16_t>(self, 0x64, getSetting(0x0068643C, 0x28u));
    wr<uint32_t>(self, 0x20, 0u);
    wr<uint32_t>(self, 0x24, 0u);
    wr<uint32_t>(self, 0x28, 0u);
    wr<uint32_t>(self, 0x2C, 0u);
    wr<uint32_t>(self, 0x30, 0u);
    wr<uint32_t>(self, 0x6B3, 0u);
    return A(self);
}

} // namespace h2::impl

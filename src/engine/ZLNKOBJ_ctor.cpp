// ZLNKOBJ constructor -- 0x0047BAD0 -- base constructor, vtable, many zeroed fields, two registered message ids (word stores), two 0x24-byte identity-matrix sub-objects.
//
//   ZLNKOBJ* __thiscall ZLNKOBJ_ctor(ZLNKOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12; EAX = this
//
//   callThis(0x00455100, this, a1, a2, a3);                    // base constructor (RET 12, result ignored)
//   [0x00] = 0x0064AAB8;  [0x71] = [0x75] = [0x5C] = [0x60] = [0x64] = [0x68] = [0x18] = 0;  byte [0x70] = 0;  [0x20] = [0x58] = [0x54] = [0xE9] = [0xED] = 0;     // all dword stores, some unaligned
//   engine = [g_pSysInterface 0x006A8C64] -> +0x98 (global and field re-read for each call);
//   [0xF5] = (uint16_t) engine.thiscall 0x004206E0(0x006877E0, 0, 0x006877F4, 0xB4);       // RET 16, only AX stored (a WORD store)
//   [0xF7] = (uint16_t) engine.thiscall 0x004206E0(0x006877D4, 0, 0x006877F4, 0xB5);
//   [0xF1] = 1;  [0xF9] = [0xFD] = [0x101] = 0;
//   callThis(0x005C2BE0, this + 0x24);  [0x48] = [0x4C] = [0x50] = 0;                      // matrix initialiser (plain RET, no args)
//   callThis(0x005C2BE0, this + 0x81);  [0xA5] = [0xA9] = [0xAD] = 0;
//   return this;
// EAX AT THE RET: `mov eax,esi` -- the object pointer (single ret). Callee-EAX: no callee result reaches EAX.
// Globals: 0x006A8C64 (pointer, read twice, used unchecked); 0x006877E0 / 0x006877D4 / 0x006877F4 are passed by ADDRESS (h2::gaddr).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ZLNKOBJ_ctor.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t G(uintptr_t addr) { return A(h2::gaddr(addr)); }
inline uint16_t getSetting(uint32_t nameAddr, uint32_t a4) {
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return static_cast<uint16_t>(h2::callThis<uint32_t>(0x004206E0, engine, G(nameAddr), 0u, G(0x006877F4), a4));
}
} // namespace

uint32_t __fastcall ZLNKOBJ_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    h2::wr<uint32_t>(self, 0x00, 0x0064AAB8u);
    h2::wr<uint32_t>(self, 0x71, 0u);
    h2::wr<uint32_t>(self, 0x75, 0u);
    h2::wr<uint32_t>(self, 0x5C, 0u);
    h2::wr<uint32_t>(self, 0x60, 0u);
    h2::wr<uint32_t>(self, 0x64, 0u);
    h2::wr<uint32_t>(self, 0x68, 0u);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint8_t>(self, 0x70, 0u);
    h2::wr<uint32_t>(self, 0x20, 0u);
    h2::wr<uint32_t>(self, 0x58, 0u);
    h2::wr<uint32_t>(self, 0x54, 0u);
    h2::wr<uint32_t>(self, 0xE9, 0u);
    h2::wr<uint32_t>(self, 0xED, 0u);
    h2::wr<uint16_t>(self, 0xF5, getSetting(0x006877E0, 0xB4u));
    h2::wr<uint16_t>(self, 0xF7, getSetting(0x006877D4, 0xB5u));
    h2::wr<uint32_t>(self, 0xF1, 1u);
    h2::wr<uint32_t>(self, 0xF9, 0u);
    h2::wr<uint32_t>(self, 0xFD, 0u);
    h2::wr<uint32_t>(self, 0x101, 0u);
    h2::callThis<uint32_t>(0x005C2BE0, base + 0x24);
    h2::wr<uint32_t>(self, 0x48, 0u);
    h2::wr<uint32_t>(self, 0x4C, 0u);
    h2::wr<uint32_t>(self, 0x50, 0u);
    h2::callThis<uint32_t>(0x005C2BE0, base + 0x81);
    h2::wr<uint32_t>(self, 0xA5, 0u);
    h2::wr<uint32_t>(self, 0xA9, 0u);
    h2::wr<uint32_t>(self, 0xAD, 0u);
    return A(self);
}

} // namespace h2::impl

// ZBulletMarks constructor -- 0x0044D490 -- run the base constructor (0x0044BFB0, three stack arguments), install the vtable 0x00645238, zero two tables and set up the table pointers/sizes.
//
//   ZBulletMarks* __thiscall ZBulletMarks_ctor(ZBulletMarks* this, uint32_t a, uint32_t b, uint32_t c);        // RET 12; EAX = this on the only path
//
// thiscall 0x0044BFB0(this, a, b, c);                      // a = [esp+4], b = [esp+8], c = [esp+0xC] of the constructor, pushed so that the callee sees the same order; result ignored
//                                                          // (EAX is overwritten by `xor eax,eax` right after, and `this` is kept in ESI across the call)
// [this+0x00] = 0x00645238;                                // vtable
// rep stosd (ECX = 0x80, EAX = 0, DF clear): zero 512 bytes at this+0x58;   rep stosd (ECX = 0x20): zero 128 bytes at this+0x8D8   (explicit forward dword loops through volatile pointers)
// [this+0x44] = this+0x258;  [this+0x40] = this+0x58;  [this+0x50] = this+0x6D8;  [this+0x54] = this+0x8D8;  [this+0x48] = this+0x2D8;  [this+0x4C] = this+0x4D8;
// [this+0x1C] = 0x80;  [this+0x20] = 0x20;  [this+0x18] = 0x60;                 // (stores in this order: nothing reads them in between)
// return this;                                             // mov eax,esi
// EAX AT THE RET: `this` in full (mov eax,esi): the base constructor's result is irrelevant, so no callee-EAX preload is needed.
// Unchecked by the lab: the real base constructor 0x0044BFB0 (mocked; it is the one that may touch fields this function later overwrites: the mock scribbles over every field written here, so the
// order callee -> vtable -> clears -> pointers is proven), the direction flag (assumed clear, as the C runtime guarantees at function entry). The original saves/restores EBX/ESI/EDI; ours
// leaves them as the compiler's ABI does.
// Verified in the function lab (tests/lab/ZBulletMarks_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::wr;

uint32_t __fastcall ZBulletMarks_ctor(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c) {
    h2::callThis<uint32_t>(0x0044BFB0, self, a, b, c);
    uint8_t* const p = static_cast<uint8_t*>(self);
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    wr<uint32_t>(p, 0x00, 0x00645238u);
    for (uint32_t i = 0; i < 0x80; ++i) *reinterpret_cast<volatile uint32_t*>(p + 0x58 + 4 * i) = 0;      // rep stosd x 0x80 from this+0x58
    for (uint32_t i = 0; i < 0x20; ++i) *reinterpret_cast<volatile uint32_t*>(p + 0x8D8 + 4 * i) = 0;    // rep stosd x 0x20 from this+0x8D8
    wr<uint32_t>(p, 0x44, base + 0x258);
    wr<uint32_t>(p, 0x40, base + 0x58);
    wr<uint32_t>(p, 0x50, base + 0x6D8);
    wr<uint32_t>(p, 0x54, base + 0x8D8);
    wr<uint32_t>(p, 0x48, base + 0x2D8);
    wr<uint32_t>(p, 0x4C, base + 0x4D8);
    wr<uint32_t>(p, 0x1C, 0x80u);
    wr<uint32_t>(p, 0x20, 0x20u);
    wr<uint32_t>(p, 0x18, 0x60u);
    return base;
}

} // namespace h2::impl

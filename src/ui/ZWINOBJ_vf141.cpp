// ZWINOBJ vtable slot 141 -- 0x004B9ED0 -- set the top byte of the dword at this+0x18 to `alpha` (also remembered in byte [this+0x94]), toggle flag bit 0 via vf136 and push it to every child.
//
//   uint32_t __thiscall ZWINOBJ_vf141(ZWINOBJ* this, uint32_t alpha);      // RET 4; EAX = see below
//
// f = [this+0x1c];                                                                             // read first, before anything else
// if (alpha == 0xFF) { if (f & 1) this.vf136(f & ~1, -1); }                                    // vtable +0x220, __thiscall, 2 stack args (RET 8 inferred: no cleanup in the caller)
// else               { if (!(f & 1)) this.vf136(f | 1, -1); }
// [this+0x94] = (byte)alpha;                                                                   // byte store of BL
// [this+0x18] = ([this+0x18] & 0xFFFFFF) | (alpha << 24);                                      // [this+0x18] re-read AFTER the virtual call
// if ([this+0x30] == 0) return 0;  if ([this+0x34] == 0) return 0;                             // EAX = the tested value = 0
// for (i = 0, off = 0; ; ) {                                                                   // do-while, unsigned compare (jc)
//     obj = [[g_pSysInterface 0x006A8C64] + 0x18A0] + 0x18;                                    // the global is RE-READ every iteration; used unchecked
//     obj.vf65([this+0x30] + off + 0x24, this + 0x18);                                         // vtable +0x104, __thiscall, 2 stack args (RET 8 inferred); [this+0x30] re-read each pass
//     cnt = [this+0x34]; ++i; off += 0x28; if (!(i < cnt)) break;
// }
// return cnt;                                                                                  // EAX = the last [this+0x34] read
// Callee-EAX: none (both virtual results are overwritten by the next `mov eax,[..]`).
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZWINOBJ_vf141.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINOBJ_vf141(void* self, void* /*edx*/, uint32_t alpha) {
    uint32_t f = h2::rd<uint32_t>(self, 0x1C);
    bool call = false;
    if (alpha == 0xFFu) {
        if ((f & 1u) != 0u) { f &= 0xFFFFFFFEu; call = true; }
    } else {
        if ((f & 1u) == 0u) { f |= 1u; call = true; }
    }
    if (call) h2::vcall<void>(self, 0x220 / 4, f, 0xFFFFFFFFu);
    uint32_t eax = h2::rd<uint32_t>(self, 0x18) & 0xFFFFFFu;
    h2::wr<uint8_t>(self, 0x94, static_cast<uint8_t>(alpha));
    eax |= alpha << 24;
    h2::wr<uint32_t>(self, 0x18, eax);
    eax = h2::rd<uint32_t>(self, 0x30);
    if (eax == 0u) return eax;
    eax = h2::rd<uint32_t>(self, 0x34);
    if (eax == 0u) return eax;
    uint32_t i = 0;
    uint32_t off = 0;
    do {
        void* const sys = h2::gp(0x006A8C64);
        void* const mgr = h2::rdp(sys, 0x18A0);
        void* const obj = h2::rdp(mgr, 0x18);
        const uint32_t base = h2::rd<uint32_t>(self, 0x30);
        h2::vcall<void>(obj, 0x104 / 4, base + off + 0x24u, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x18u);
        eax = h2::rd<uint32_t>(self, 0x34);
        ++i;
        off += 0x28u;
    } while (i < eax);
    return eax;
}

} // namespace h2::impl

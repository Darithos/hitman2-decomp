// ZWINOBJ vtable slot 139 -- 0x004B9E50 -- set the colour/alpha dword at this+0x18 (low 24 bits = colour, top byte = this+0x94) and push it to every child record.
//
//   uint32_t __thiscall ZWINOBJ_vf139(ZWINOBJ* this, uint32_t color);      // RET 4; EAX = see below (never the caller's EAX: `mov eax,[esp+4]` runs first)
//
// if (((this+0x18) ^ color) & 0xFFFFFF) == 0  return color;                                   // nothing changes; EAX = the argument
// [this+0x18] = (byte[this+0x94] << 24) | color;                                               // stored BEFORE the child tests
// n = [this+0x30]; if (n == 0) return 0;                                                       // EAX = [this+0x30] = 0
// cnt = [this+0x34]; if (cnt == 0) return 0;                                                   // `jbe` (unsigned <= 0); EAX = [this+0x34] = 0
// for (i = 0, off = 0; ; ) {                                                                   // do-while, unsigned compare (jc)
//     obj = [[g_pSysInterface 0x006A8C64] + 0x18A0] + 0x18;                                    // global pointer, RE-READ every iteration (mov eax,[g]) with both fields; used unchecked
//     obj.vf65([this+0x30] + off + 0x24, this + 0x18);                                         // vtable +0x104, __thiscall, 2 stack args (RET 8 inferred: the caller never cleans the stack); [this+0x30] re-read each pass
//     cnt = [this+0x34]; ++i; off += 0x28; if (!(i < cnt)) break;                              // [this+0x34] is re-read after every call
// }
// return cnt;                                                                                  // EAX = the last [this+0x34] read
// Callee-EAX: none (the virtual call's result is overwritten by the `mov eax,[esi+0x34]` that follows it).
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZWINOBJ_vf139.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINOBJ_vf139(void* self, void* /*edx*/, uint32_t color) {
    if (((h2::rd<uint32_t>(self, 0x18) ^ color) & 0xFFFFFFu) == 0u) return color;
    const uint32_t v = (static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x94)) << 24) | color;
    uint32_t eax = h2::rd<uint32_t>(self, 0x30);
    h2::wr<uint32_t>(self, 0x18, v);
    if (eax == 0u) return eax;
    eax = h2::rd<uint32_t>(self, 0x34);
    if (eax == 0u) return eax;
    uint32_t i = 0;
    uint32_t off = 0;
    do {
        void* const sys = h2::gp(0x006A8C64);
        void* const mgr = h2::rdp(sys, 0x18A0);
        const uint32_t base = h2::rd<uint32_t>(self, 0x30);
        void* const obj = h2::rdp(mgr, 0x18);
        h2::vcall<void>(obj, 0x104 / 4, base + off + 0x24u, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x18u);
        eax = h2::rd<uint32_t>(self, 0x34);
        ++i;
        off += 0x28u;
    } while (i < eax);
    return eax;
}

} // namespace h2::impl

// FUN_005477f0 -- 0x005477F0 -- invdetails.cpp: copy a few fields of the system interface object (g_pSysInterface, 0x006A8C64) and of the object this[0x5F] points at into this+4..0x1C.
//
//   uint32_t __thiscall FUN_005477f0(void* this);   // plain RET, no stack argument; EAX = the last dword loaded: dword [ [this+0x5F] + 8 ]->[+8]  (see below)
//
//   this[1] = 0;                                         // `lea eax,[ecx+4] ; lea edx,[esp] ; cmp eax,edx ; jz skip` compares this+4 with the address of the pushed ECX slot: a stack slot
//                                                        // below every caller frame, so this+4 can never equal it (the skip is dead) and the store always happens
//   if (this+8 != sys+0x28) this[2] = *(uint32_t*)(sys+0x28);   // sys = g_pSysInterface, read once for this part
//   this[3] = sys->[0x7E4];                              // g_pSysInterface RE-READ (`mov edx,[0x006A8C64]`)
//   v = sys->[0x7E8];                                    // g_pSysInterface re-read again
//   p = this[0x5F]  (unaligned dword at this+0x5F); this[4] = v;   // p is read AFTER the sys read, BEFORE the store to this+0x10
//   q = *(uint32_t**)(p + 8);  this[5] = q[0]; this[6] = q[1]; eax = q[2]; this[7] = eax;
//   return eax;
//
// Returns the dword q[2] left in EAX (a plain load, no callee involved). Convention from the asm: ECX read first, plain RET and no stack argument. Verified in tests/lab/FUN_005477f0.cpp. Not hooked.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005477f0(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 4, 0u);
    void* const sys0 = h2::gp(0x006A8C64);
    const uintptr_t src28 = reinterpret_cast<uintptr_t>(sys0) + 0x28;
    const uintptr_t dst8 = reinterpret_cast<uintptr_t>(self) + 8;
    if (dst8 != src28) h2::wr<uint32_t>(self, 8, *reinterpret_cast<volatile uint32_t*>(src28));
    h2::wr<uint32_t>(self, 0xC, h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x7E4));
    const uint32_t v = h2::rd<uint32_t>(h2::gp(0x006A8C64), 0x7E8);
    void* const p = h2::rdp(self, 0x5F);
    h2::wr<uint32_t>(self, 0x10, v);
    void* const q = h2::rdp(p, 8);
    h2::wr<uint32_t>(self, 0x14, h2::rd<uint32_t>(q, 0));
    h2::wr<uint32_t>(self, 0x18, h2::rd<uint32_t>(q, 4));
    const uint32_t last = h2::rd<uint32_t>(q, 8);
    h2::wr<uint32_t>(self, 0x1C, last);
    return last;
}

} // namespace h2::impl

// FUN_0040af40 -- 0x0040AF40 -- actions.cpp: constructor of an action node from a parsed record (the sibling of FUN_0040ae30): clears the node, installs the vtable 0x0063B834, runs 0x0040B360 for the key a1,
// copies the record's name string into a freshly allocated buffer and applies the record's flags and sub-records.
//   this: [+4] = 0, [+8] = this, [+0xC] = name copy, [+0x10] = 0, dwords +0x2D / +0x31 / +0x35 / +0x39 / +0x3D = 0, byte [+0x42] flags, dword +0x45, dword +0x4E = 0.
//
//   uint32_t __thiscall FUN_0040af40(void* this, uint32_t a1, void* a2);   // RET 8; a2 = the record (EBP)
//
//   [this+8] = this+4 (overwritten below);  [this+4] = [this+0xC] = [this+0x10] = 0;  dwords +0x2D .. +0x3D = 0;  al = [this+0x42] | 2;  [this] = 0x0063B834;  [this+8] = this;  [this+0x42] = al
//   0x0040B360(this, a1)  (thiscall RET 4)
//   if (s = 0x005B3060(a2) (thiscall RET 0: the dword [a2], the name string)) {
//       n = strlen(0x005B3060(a2)) + 1 ;  [this+0xC] = 0x004DFA10(n)  (cdecl, 1 arg, RET 0: allocator) ;  src = 0x005B3060(a2) ;  dst = [this+0xC] ;  copy src to dst including the NUL (byte loop)
//   }
//   if ([a2+0x80] == -1 && [a2+0x90] == -1 && [a2+0xA7] == 0 && [a2+0xAB] == 0) al = [this+0x42] | 4 else al = [this+0x42] & 0xFB;   [this+0x42] = al;  [this+0x42] = al & 0xF7
//   [this+0x45] = [a2+0xA1] ;  [this+0x4E] = 0
//   if (p = [a2+0xA7]) 0x0040B2A0(this, p, 1) ;  if (p = [a2+0xAB]) 0x0040B2A0(this, p, 0) ;  if ([a2+0x80] != -1) 0x0040B880(this, a2+0x80, 1) ;  if ([a2+0x90] != -1) 0x0040B880(this, a2+0x90, 0)    (all thiscall RET 8)
//   return this
//
// EAX AT THE RET: this (`mov eax,esi`) on every path. No globals. Direct calls via h2::callThis / callCdecl (0x005B3060 reads ECX, 0x004DFA10 reads its stack; the original's EDX holds a1 at the start and is
// reloaded / unused afterwards, never live across a call). The two `repne scasb` ([a2]'s string length) and the byte copy loop are C++ loops (DF clear).
// pad 0x0040AFBD (3 bytes `lea ecx,[ecx]` before the copy loop label) is not reproduced (skipped; executed once on the way into the loop).
// The allocator result is used unchecked (the original stores through it); the dword compares at the unaligned +0xA7 / +0xAB go through h2::rd.
// Verified in the function lab (tests/lab/FUN_0040af40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040af40(void* self, void* /*edx*/, uint32_t a1, void* a2) {
    h2::wr<uint32_t>(self, 0x08, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 4u);
    h2::wr<uint32_t>(self, 0x04, 0);
    h2::wr<uint32_t>(self, 0x0C, 0);
    h2::wr<uint32_t>(self, 0x10, 0);
    h2::wr<uint32_t>(self, 0x2D, 0);
    h2::wr<uint32_t>(self, 0x31, 0);
    h2::wr<uint32_t>(self, 0x35, 0);
    h2::wr<uint32_t>(self, 0x39, 0);
    h2::wr<uint32_t>(self, 0x3D, 0);
    uint8_t al = static_cast<uint8_t>(h2::rd<uint8_t>(self, 0x42) | 0x02);
    h2::wr<uint32_t>(self, 0x00, 0x0063B834u);
    h2::wr<uint32_t>(self, 0x08, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    h2::wr<uint8_t>(self, 0x42, al);
    h2::callThis<uint32_t>(0x0040B360, self, a1);
    if (h2::callThis<uint32_t>(0x005B3060, a2) != 0) {
        const char* const s = reinterpret_cast<const char*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x005B3060, a2)));
        uint32_t n = 0;
        while (s[n] != 0) ++n;
        const uint32_t buf = h2::callCdecl<uint32_t>(0x004DFA10, n + 1u);
        h2::wr<uint32_t>(self, 0x0C, buf);
        const uint8_t* src = reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x005B3060, a2)));
        uint8_t* dst = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 0x0C)));
        uint8_t cl;
        do {
            cl = *src++;
            *dst++ = cl;
        } while (cl != 0);
    }
    const uint32_t e80 = h2::rd<uint32_t>(a2, 0x80);
    if (e80 == 0xFFFFFFFFu && h2::rd<uint32_t>(a2, 0x90) == 0xFFFFFFFFu && h2::rd<uint32_t>(a2, 0xA7) == 0 && h2::rd<uint32_t>(a2, 0xAB) == 0) {
        al = static_cast<uint8_t>(h2::rd<uint8_t>(self, 0x42) | 0x04);
    } else {
        al = static_cast<uint8_t>(h2::rd<uint8_t>(self, 0x42) & 0xFB);
    }
    uint8_t dl = al;
    h2::wr<uint8_t>(self, 0x42, al);
    dl = static_cast<uint8_t>(dl & 0xF7);
    h2::wr<uint8_t>(self, 0x42, dl);
    h2::wr<uint32_t>(self, 0x45, h2::rd<uint32_t>(a2, 0xA1));
    h2::wr<uint32_t>(self, 0x4E, 0);
    uint32_t p = h2::rd<uint32_t>(a2, 0xA7);
    if (p != 0) h2::callThis<uint32_t>(0x0040B2A0, self, p, 1u);
    p = h2::rd<uint32_t>(a2, 0xAB);
    if (p != 0) h2::callThis<uint32_t>(0x0040B2A0, self, p, 0u);
    const uint8_t* const r80 = static_cast<const uint8_t*>(a2) + 0x80;
    if (h2::rd<uint32_t>(r80, 0) != 0xFFFFFFFFu) h2::callThis<uint32_t>(0x0040B880, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(r80)), 1u);
    if (h2::rd<uint32_t>(a2, 0x90) != 0xFFFFFFFFu) h2::callThis<uint32_t>(0x0040B880, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(static_cast<const uint8_t*>(a2) + 0x90)), 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl

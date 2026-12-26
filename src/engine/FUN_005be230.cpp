// FUN_005be230 -- 0x005BE230 -- zbasegeom.cpp: geometry method (no arguments): when the object is flagged ([this+0x3C] byte != 0) walks up the parent chain to a node that can take over and notifies it; then, if [this+0x3C] bit 0x4000
// is set, refreshes the object (0x005BEA80) and clears the field +0x18 of the entry that the system interface's table finds for the word [this+0x5C].
//   if (byte [this+0x3C]) {
//       p = [this+0x50];  if (p) p = [p+0x54];   q = [p+8];   (p, q are dereferenced unchecked)    s = [q+0x54];
//       flags = s ? [[s+0xC]+0x23] : 0x200002;
//       if (!(flags & 0x100000)) { q2 = [q+0x50];  if (!q2) goto done;  s = [q2+0x54] }
//       while (s) { if (s->vf115(0x100020) (+0x1CC, 1 arg, AL)) { if (s->vf188() (+0x2F0, AL)) { s->vf192(this) (+0x300, 1 arg);  break }   if (s->vf189() (+0x2F4, AL)) break }   s = s->vf9() (+0x24) }
//   }
//   done:  eax = dword [this+0x3C];   if (eax & 0x4000) { 0x005BEA80(this) (thiscall, no args, RET 0);  eax = word [this+0x5C];
//             if (eax) { o = [[[ *[0x006643D8] ]+0x98]+4];  r = o->vf23(eax) (+0x5C, 1 arg);  eax = r;  if (r) [r+0x18] = 0 } }   return eax
//
//   uint32_t __thiscall FUN_005be230(void* this);   // plain RET
//   EAX AT THE RET: dword [this+0x3C] (bit 0x4000 clear), 0 (word [this+0x5C] == 0), or the vf23 result: all 32 bits exact (no partial EAX).
//   Globals: g_pSysInterface 0x006A8C64 via the .rdata dword 0x006643D8 (read on the 0x4000 path); [this+0x50] null faults in the original (`mov eax,[eax+8]` with eax = 0) and so does this version (not driven).
//   receiver unknown slots 115 / 188 / 189 / 9 / 192 / 23. Direct call 0x005BEA80 via h2::callThis (it reads ECX, never EDX, on entry; EDX is not read after it in the original before being rewritten).
// Verified in the function lab (tests/lab/FUN_005be230.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005be230(void* self, void* /*edx*/) {
    if (h2::rd<uint8_t>(self, 0x3C) != 0) {
        void* p = h2::rdp(self, 0x50);
        if (p != nullptr) p = h2::rdp(p, 0x54);
        void* const q = h2::rdp(p, 0x8);
        void* s = h2::rdp(q, 0x54);
        uint32_t flags;
        if (s != nullptr) flags = h2::rd<uint32_t>(h2::rdp(s, 0xC), 0x23);
        else flags = 0x200002u;
        bool search = true;
        if ((flags & 0x100000u) == 0) {
            void* const q2 = h2::rdp(q, 0x50);
            if (q2 == nullptr) search = false;
            else s = h2::rdp(q2, 0x54);
        }
        while (search && s != nullptr) {
            if (h2::vcall<uint8_t>(s, 115, 0x100020u) != 0) {
                if (h2::vcall<uint8_t>(s, 188) != 0) { h2::vcall<uint32_t>(s, 192, self); break; }
                if (h2::vcall<uint8_t>(s, 189) != 0) break;
            }
            s = h2::vcall<void*>(s, 9);
        }
    }
    uint32_t eax = h2::rd<uint32_t>(self, 0x3C);
    if ((eax & 0x4000u) != 0) {
        h2::callThis<uint32_t>(0x005BEA80, self);
        eax = h2::rd<uint16_t>(self, 0x5C);
        if (eax != 0) {
            const uint32_t cell = h2::g<uint32_t>(0x006643D8);
            void* const sys = h2::rdp(reinterpret_cast<void*>(static_cast<uintptr_t>(cell)), 0);
            void* const eng = h2::rdp(sys, 0x98);
            void* const o = h2::rdp(eng, 0x4);
            void* const r = h2::vcall<void*>(o, 23, eax);
            eax = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(r));
            if (r != nullptr) h2::wr<uint32_t>(r, 0x18, 0);
        }
    }
    return eax;
}

} // namespace h2::impl

// ZBaseGeom_GetOwner -- 0x005BF0F0 -- zbasegeom.cpp: find the OWNER of a geometry object by walking its parent chain. A method of ZBaseGeom.
//
//   uint32_t __thiscall ZBaseGeom_GetOwner(void* this, uint8_t stopAtFlagged);     // RET 4 (the byte is read as `mov cl,[esp+8]`); EAX = a pointer or 0 / a masked pointer, ALWAYS full EAX (see below)
//
//   if ([this+0x3C] & 0x40000)  return [ [ [0x006643D8] ] + 0x98 ] + 0xAD8 ;       // g_pSysInterface (0x006A8C64) -> engine object (+0x98) -> its field at +0xAD8
//   a = [this+0x50];
//   if (a == 0) {                                                                // no parent link: the answer is `this` or 0 depending on the type flags of [this+0x54]
//       b = [this+0x54];
//       if (b == 0) return 0;                                                   // `mov eax,0x200002 ; and eax,0x100000 ; neg ; sbb eax,eax ; and eax,ecx` = 0
//       return ([ [b+0xC] + 0x23 ] & 0x100000) ? (uint32_t)this : 0;              // neg / sbb builds the 0 / 0xFFFFFFFF mask, `and eax,ecx` (ECX = this)
//   }
//   for (n = [a+0x54]; n != 0; ) {                                               // walk up the chain of owners
//       if ([ [n+0xC] + 0x23 ] == 0x100021) return n;                             // dword at +0x23 (unaligned)
//       if (stopAtFlagged_low_byte != 0 && ([n+0x30] & 0x4000000)) return n;      // `test cl,cl ; test [eax+0x30],edx`
//       a = [ [n+8] + 0x50 ];  if (a == 0) return 0;  n = [a+0x54];
//   }
//   return 0;
//
// Every exit writes all of EAX. The `byte` argument is read with `mov cl,byte ptr [esp+8]` (only its low byte). Global read: g_pSysInterface 0x006A8C64 through the .rdata pointer 0x006643D8 (declared
// in the lab test through the SysIf fixture). No virtual calls.
// Verified in the function lab (tests/lab/ZBaseGeom_GetOwner.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZBaseGeom_GetOwner(void* self, void* /*edx*/, uint32_t flag) {
    if (h2::rd<uint32_t>(self, 0x3C) & 0x40000u) {
        void* sys = h2::gp(h2::g<uint32_t>(0x006643D8));
        void* eng = h2::rdp(sys, 0x98);
        return h2::rd<uint32_t>(eng, 0xAD8);
    }
    void* a = h2::rdp(self, 0x50);
    if (a == nullptr) {
        void* b = h2::rdp(self, 0x54);
        if (b == nullptr) return 0u;
        void* t = h2::rdp(b, 0x0C);
        const uint32_t v = h2::rd<uint32_t>(t, 0x23) & 0x100000u;
        return v ? static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) : 0u;
    }
    void* n = h2::rdp(a, 0x54);
    while (n != nullptr) {
        void* t = h2::rdp(n, 0x0C);
        if (h2::rd<uint32_t>(t, 0x23) == 0x100021u) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(n));
        if ((flag & 0xFFu) != 0u && (h2::rd<uint32_t>(n, 0x30) & 0x4000000u) != 0u) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(n));
        void* o = h2::rdp(n, 0x08);
        a = h2::rdp(o, 0x50);
        if (a == nullptr) return 0u;
        n = h2::rdp(a, 0x54);
    }
    return 0u;
}

} // namespace h2::impl

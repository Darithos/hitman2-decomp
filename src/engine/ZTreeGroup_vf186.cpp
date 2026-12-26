// ZTreeGroup vtable slot 186 -- 0x004568B0 -- set/clear the "active" flag byte at this+0x76 (only for the engine's current tree group) and replay the group's item list into the helper object.
//
//   uint32_t __thiscall ZTreeGroup_vf186(ZTreeGroup* this, uint8_t flag);    // RET 4 (the argument is read as a BYTE: `mov al,[esp+0x14]`); EAX see below
//
//   sys = [0x006A8C64]; if (this != [[sys+0x98]+0xAD8]) return sys;           // EAX = sys (the global's pointer)
//   if (this->0x76 == flag) return (sys & 0xFFFFFF00) | flag;                  // `mov al,..` leaves EAX bits 8..31 = sys bits 8..31
//   if (flag) {                                                                 // `test al,al; mov edx,[esi]` (the vtable is read BEFORE the store)
//       this->0x76 = 1;
//       r = this->slot189();                                                    // 0x2F4; `mov al,[ecx+0x5c]; ret` -> only AL is written (EAX bits 8..31 = entry EAX = (sys & ~0xFF) | flag)
//       if (r & 0xFF) return r;
//       g = this->slot9(); if (!g) return 0;                                    // 0x24, the result is tested as a full EAX
//       h = 0x005BDA60(this->slot9()->0x08);  if (!h) return 0;                  // second slot-9 call (vtable RE-READ), `mov ecx,[eax+8]`
//       0x00455C00(h, this);
//       list = this->0x7B (unaligned dword); if (!list) return 0;
//       if (*(uint16_t*)(list+2) == 0) return list;
//       for (i = 0; i != *(uint16_t*)(list+2); ++i) { 0x00455CF0(h, list->0x404[i]); list = this->0x7B; }    // list RE-READ after every call
//       return list;
//   } else {                                                                    // same shape, the two helper calls swapped
//       this->0x76 = 0;  this->slot198();   // 0x318, result ignored
//       r = this->slot189(); (entry EAX = the vtable pointer: `mov eax,[esi]`)  if (r & 0xFF) return r;
//       ... identical to the above with 0x00455CF0(h, this) first and 0x00455C00(h, list->0x404[i]) in the loop
//   }
//
// EAX AT THE RET: sys / (sys & ~0xFF) | flag / slot189's EAX (PARTIAL: AL only, so the entry EAX passes through: the helper CallV below preloads ECX, EAX and EDX like the
// original) / 0 / the last value read from this->0x7B. The results of 0x00455C00 / 0x00455CF0 / slot 198 are overwritten or ignored.
// CALLEE-EAX: slot 189 (0x00456A00, `mov al,[ecx+0x5c]`) is the only partial writer (checked: slot 9 = 0x0043EDE0 -> 0x005BDA20 or xor eax; slot 198 = 0x00456F80 ignored; 0x005BDA60
// writes all of EAX on every path). ZROOM (the only subclass) shares all three slots. ARITY: slot 189 RET 0, slot 9 RET 0, slot 198 RET 0, 0x00455C00/0x00455CF0 RET 4, 0x005BDA60 RET 0.
// Globals: 0x006A8C64 (g_pSysInterface), read once as a pointer.
// Verified in the function lab (tests/lab/ZTreeGroup_vf186.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; call fn   -- an original __thiscall callee without stack arguments.
__declspec(naked) uint32_t __stdcall ZTreeGroup_vf186_CallV(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        call dword ptr [esp + 4]
        ret  16
    }
}
inline void* PP(uint32_t p) { return reinterpret_cast<void*>(static_cast<uintptr_t>(p)); }
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZTreeGroup_vf186(void* self, void* /*edx*/, uint32_t flagArg) {
    const uint32_t sys = h2::g<uint32_t>(0x006A8C64);
    const void* const eng = h2::rdp(PP(sys), 0x98);
    if (P(self) != h2::rd<uint32_t>(eng, 0xAD8)) return sys;
    const uint32_t al = flagArg & 0xFFu;
    const uint32_t e0 = (sys & 0xFFFFFF00u) | al;
    if (h2::rd<uint8_t>(self, 0x76) == al) return e0;
    const uint32_t vt0 = h2::rd<uint32_t>(self, 0);
    const bool setIt = (al != 0u);
    uint32_t r;
    if (setIt) {
        h2::wr<uint8_t>(self, 0x76, 1u);
        r = ZTreeGroup_vf186_CallV(h2::rd<uint32_t>(PP(vt0), 0x2F4), P(self), e0, vt0);
    } else {
        h2::wr<uint8_t>(self, 0x76, 0u);
        h2::vcall<uint32_t>(self, 198);
        const uint32_t vt1 = h2::rd<uint32_t>(self, 0);
        r = ZTreeGroup_vf186_CallV(h2::rd<uint32_t>(PP(vt1), 0x2F4), P(self), vt1, vt1);
    }
    if ((r & 0xFFu) != 0u) return r;
    const uint32_t g = h2::vcall<uint32_t>(self, 9);
    if (g == 0u) return g;
    const uint32_t g2 = h2::vcall<uint32_t>(self, 9);
    const uint32_t h = h2::callThis<uint32_t>(0x005BDA60, PP(h2::rd<uint32_t>(PP(g2), 8)));
    if (h == 0u) return h;
    h2::callThis<uint32_t>(setIt ? 0x00455C00 : 0x00455CF0, PP(h), P(self));
    uint32_t list = h2::rd<uint32_t>(self, 0x7B);
    if (list == 0u) return list;
    if (h2::rd<uint16_t>(PP(list), 2) == 0u) return list;
    uint32_t i = 0;
    uint32_t off = 0x404u;
    uint32_t cnt;
    do {
        const uint32_t item = h2::rd<uint32_t>(PP(list), off);
        h2::callThis<uint32_t>(setIt ? 0x00455CF0 : 0x00455C00, PP(h), item);
        list = h2::rd<uint32_t>(self, 0x7B);
        cnt = h2::rd<uint16_t>(PP(list), 2);
        ++i;
        off += 4u;
    } while (i != cnt);
    return list;
}

} // namespace h2::impl

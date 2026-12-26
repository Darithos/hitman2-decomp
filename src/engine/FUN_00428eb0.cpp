// FUN_00428eb0 -- 0x00428EB0 -- geombuffer.cpp: look an entry up by the byte p[+0x59]: find the table slot of that kind in this+0x40, search its entries (8 bytes each, from [this+0x44]) for the
// value in the global 0x006A844C, bump the entry's counter, clear p[+0x59] and notify through virtual slot 6.
//
//   uint32_t __thiscall FUN_00428eb0(void* this, void* p);   // RET 4; entryEax: the first return writes only AL (EAX = caller's EAX with AL = 0)
//
//   al = p[0x59];  if (al == 0) return (entryEax & 0xFFFFFF00);                   // `mov al,[ebx+0x59] ; test al,al ; jz` (AL written, bits 8..31 = the CALLER's EAX)
//   eax = al * 3;  d = [this+0x40] + eax*4 - 0xC;  if (d == 0) return eax;        // `movzx eax,al ; lea eax,[eax+eax*2] ; lea edx,[edx+eax*4-0xc]`
//   eax = [d+4];  esi = [this+0x44];  n = [d+8];  key = [0x006A844C];  eax = esi + eax*8;  if (n == 0) return eax;
//   for (i = 0; ; ) { if ([eax] == key) break; eax += 8; i++; if (i == n) return eax; }       // linear search; exhausted: EAX = the advanced pointer
//   ([the `cmp esi,edx ; jz` after the hit never fires: i < n there])
//   [eax+4] += 1;  p[0x59] = 0;  return this->vf6(p);                              // call [[this]+0x18], ONE stack argument (pushed ebx), EAX at the call = the entry pointer; result = EAX
//
// Virtual call: slot 6 (= 0x18/4) of `this` (receiver = this object's own class, vtable not visible here: receiver unknown slot 6; the original pushes 1 argument and fixes nothing up). Its
// result is EAX, so it goes through a naked preload thunk (EAX = the entry pointer, EDX = vtable, ECX = this). Global: 0x006A844C (read, 4 bytes, a value not a pointer).
// Verified in the function lab (tests/lab/FUN_00428eb0.cpp) through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](this) ; mov eax,[esp+8](entry pointer) ; mov edx,[ecx] ; push [esp+12](p) ; call [edx+0x18] ; ret 12
__declspec(naked) uint32_t __stdcall F8EB0_V6(void* /*self*/, uint32_t /*eaxIn*/, void* /*p*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 12]
        call dword ptr [edx + 18h]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_00428eb0(void* self, uint32_t entryEax, void* p) {
    const uint8_t al = h2::rd<uint8_t>(p, 0x59);
    if (al == 0) return entryEax & 0xFFFFFF00u;
    uint32_t eax = static_cast<uint32_t>(al) * 3u;
    uint32_t d = h2::rd<uint32_t>(self, 0x40) + eax * 4u - 0xCu;
    if (d == 0u) return eax;
    void* const dp = reinterpret_cast<void*>(static_cast<uintptr_t>(d));
    eax = h2::rd<uint32_t>(dp, 4);
    const uint32_t tab = h2::rd<uint32_t>(self, 0x44);
    const uint32_t n = h2::rd<uint32_t>(dp, 8);
    const uint32_t key = h2::g<uint32_t>(0x006A844C);
    eax = tab + eax * 8u;
    uint32_t i = 0;
    if (n == 0u) return eax;
    for (;;) {
        if (h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(eax)), 0) == key) break;
        eax += 8u;
        ++i;
        if (i == n) return eax;
    }
    if (i == n) return eax;                                            // never taken (i < n after a hit); kept as in the original
    void* const ent = reinterpret_cast<void*>(static_cast<uintptr_t>(eax));
    h2::wr<uint32_t>(ent, 4, h2::rd<uint32_t>(ent, 4) + 1u);
    h2::wr<uint8_t>(p, 0x59, 0);
    return F8EB0_V6(self, eax, p);
}

} // namespace h2::impl

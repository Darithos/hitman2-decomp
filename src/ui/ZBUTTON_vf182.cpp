// ZBUTTON vtable slot 182 -- 0x004BECE0 -- do nothing when the button is in state 1 (+0xA4) or its flags dword (+0x70) is 0x20 or 2; else tail-jump to the bare `ret` at 0x00404C80.
//
//   uint32_t __thiscall ZBUTTON_vf182(ZBUTTON* this);                       // RET; EAX = see below (entryEax: caller's EAX is returned on one path)
//
// if (this->0xA4 == 1) return;                    -- EAX untouched: the caller's EAX (entryEax)
// eax = this->0x70;  if (eax == 0x20 || eax == 2) return;   -- EAX = this->0x70 (0x20 or 2)
// tail jump 0x00404C80 (a bare `ret`, no stack args, it does not touch EAX): the function returns EAX = this->0x70
//
// The callee 0x00404C80 never writes EAX, so it is called through a naked thunk that loads ECX and EAX (= this->0x70) first (CallEax0). `entryEax` is the caller's EAX
// (the hook stub copies it into EDX for functions whose 2nd parameter is named so).
// Verified in the function lab (tests/lab/ZBUTTON_vf182.cpp), full EAX compared with a random entry EAX.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZBUTTON_vf182_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZBUTTON_vf182(void* self, uint32_t entryEax) {
    if (rd<uint32_t>(self, 0xA4) == 1u) return entryEax;
    const uint32_t v = rd<uint32_t>(self, 0x70);
    if (v == 0x20u || v == 2u) return v;
    return ZBUTTON_vf182_CallEax0(h2::resolveCall(0x00404C80), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), v);
}

} // namespace h2::impl

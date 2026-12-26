// ZCONTROL vtable slot 196 (also ZBUTTON / ZScrollbar / ZScrollArea / CHM2Button / CHM2ButtonCustom) -- 0x004BFBE0 -- map the four message codes 0x100..0x103 to a vf190 query,
// and if it answers, tell the parent object (vf170) about it (its vf180).
//
//   uint32_t __thiscall ZCONTROL_vf196(ZCONTROL* this, uint32_t a1);     // RET 4; EAX = (that last result) & 0xFFFFFF00, i.e. AL cleared (`xor al,al`)
//
//   k = a1 - 0x100;                                               // `add eax,0xFFFFFF00`
//   if (k > 3 /* unsigned */) return k & 0xFFFFFF00;              // `ja`: EAX = k, then `xor al,al`
//   r = this.vf190({4,3,1,2}[k]);                                 // jump table 0x004BFC48: k=0 -> 4, 1 -> 3, 2 -> 1, 3 -> 2; slot 190 (+0x2F8), RET 4 (0x004BF6D0)
//   if (r == 0) return 0;                                         // EAX = r = 0 (tested in full: `mov edi,eax; test edi,edi; jz`), then `xor al,al`
//   o = this.vf170();                                             // slot 170 (+0x2A8), RET 0 (0x004B9180): the parent object; EAX at the call = r
//   return o.vf180(r) & 0xFFFFFF00;                               // slot 180 (+0x2D0), RET 4 (0x004BF930 / 0x004C3750 ...): EAX at the call = o (callee-EAX): result with AL cleared
//
// EAX AT EACH CALL (callee-EAX rule: a target that returns without writing EAX hands this value back, and the original's value differs per table path): k=0 / k=3: the vtable pointer
// (`mov eax,[esi]`), k=1 / k=2: the index k (EAX is only `add eax,-0x100`); slot 170: r; slot 180: o. The three calls go through naked thunks that preload ECX/EAX/EDX like the original; the
// lab mocks (naked pass-through) sometimes return their entry EAX unchanged. All targets seen in the ZCONTROL family write EAX first, but the receivers of slot 180 are loaded pointers.
// Unchecked: the class of the object returned by slot 170 for the slot-180 RET count (4 in ZWINDOWS / ZCONTROL targets). No globals.
// Verified in the function lab (tests/lab/ZCONTROL_vf196.cpp): every table target executes. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = self ; eax = eaxIn ; edx = [ecx] ; push arg ; call [edx+0x2F8] ; ret 12        (vf190, RET 4)
__declspec(naked) uint32_t __stdcall ZCONTROL_vf196_Call190(void* /*self*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [edx + 0x2F8]
        ret  12
    }
}
// ecx = self ; eax = eaxIn ; edx = [ecx] ; call [edx+0x2A8] ; ret 8                      (vf170, RET 0)
__declspec(naked) uint32_t __stdcall ZCONTROL_vf196_Call170(void* /*self*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 0x2A8]
        ret  8
    }
}
// eax = ecx = obj ; edx = [eax] ; push arg ; call [edx+0x2D0] ; ret 8                    (vf180, RET 4)
__declspec(naked) uint32_t __stdcall ZCONTROL_vf196_Call180(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  edx, [eax]
        mov  ecx, eax
        push dword ptr [esp + 8]
        call dword ptr [edx + 0x2D0]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZCONTROL_vf196(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t k = a1 - 0x100u;
    if (k > 3u) return k & 0xFFFFFF00u;
    uint32_t r;
    switch (k) {
        case 0:  r = ZCONTROL_vf196_Call190(self, h2::rd<uint32_t>(self, 0), 4u); break;
        case 1:  r = ZCONTROL_vf196_Call190(self, 1u, 3u); break;
        case 2:  r = ZCONTROL_vf196_Call190(self, 2u, 1u); break;
        default: r = ZCONTROL_vf196_Call190(self, h2::rd<uint32_t>(self, 0), 2u); break;
    }
    if (r == 0) return 0u;
    const uint32_t o = ZCONTROL_vf196_Call170(self, r);
    const uint32_t res = ZCONTROL_vf196_Call180(reinterpret_cast<void*>(static_cast<uintptr_t>(o)), r);
    return res & 0xFFFFFF00u;
}

} // namespace h2::impl

// ZHM2BaseCamera_GetFocalPos -- 0x004EA640 -- (hm2basecamera.cpp; no direct caller, vtable slot) write the focal position (3 floats) to `out`: the camera's own copy at this+0x10E when `useOwn`
// is non-zero, else zeros; then forward `out` to a method of the camera object returned by 0x004EA330 (chosen by a class-info test on it).
//
//   uint32_t __thiscall ZHM2BaseCamera_GetFocalPos(void* this, void* out, uint8_t useOwn);     // RET 8 (the flag is a BYTE read: only the low byte of the 2nd stack dword counts)
//
//   out[0..2] = useOwn ? this[0x10E], this[0x112], this[0x116] : 0,0,0;          (`xor eax,eax ; cmp cl,al ; jz` -> three stores of EAX = 0)
//   cam = 0x004EA330(this);                                                       __thiscall, no stack argument, RET; returns the camera object
//   if (cam.vf115(0x00200027) & 0xFF) { cam2 = 0x004EA330(this); return cam2.vf213(out); }     // slot 0x1CC/4 = 115, ONE stack argument (class-info id), only AL tested; slot 0x354/4 = 213
//   else                              { cam3 = 0x004EA330(this); return cam3.vf34(out);  }     // slot 0x88/4 = 34
//
// EAX = the result of the last virtual call; at that call EAX = the camera object (0x004EA330's result, `mov ecx,eax` follows). The slot may leave EAX untouched, so both calls go through naked
// preload thunks that enter the callee with EAX = ECX = camera; the lab mocks are naked pass-throughs. Slots are read at the call sites (receiver class unknown: `receiver unknown slot 115/213/34`;
// every call pushes exactly one dword and no later call or the epilogue relies on a leftover, so the one-pop reading is the only one that balances).
// Verified in the function lab (tests/lab/ZHM2BaseCamera_GetFocalPos.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,ecx ; push arg ; mov edx,[ecx] ; call [edx+0x354] ; ret 8
__declspec(naked) uint32_t __stdcall A640_Vf213(void* /*obj*/, void* /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        push dword ptr [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 354h]
        ret  8
    }
}
// same with slot 0x88 = 34
__declspec(naked) uint32_t __stdcall A640_Vf34(void* /*obj*/, void* /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, ecx
        push dword ptr [esp + 8]
        mov  edx, [ecx]
        call dword ptr [edx + 88h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall ZHM2BaseCamera_GetFocalPos(void* self, void* /*edx*/, void* out, uint32_t useOwn) {
    if ((useOwn & 0xFFu) != 0u) {
        h2::wr<uint32_t>(out, 0, h2::rd<uint32_t>(self, 0x10E));
        h2::wr<uint32_t>(out, 4, h2::rd<uint32_t>(self, 0x112));
        h2::wr<uint32_t>(out, 8, h2::rd<uint32_t>(self, 0x116));
    } else {
        h2::wr<uint32_t>(out, 8, 0u);
        h2::wr<uint32_t>(out, 4, 0u);
        h2::wr<uint32_t>(out, 0, 0u);
    }
    void* const cam = h2::callThis<void*>(0x004EA330, self);
    const uint32_t r = h2::vcall<uint32_t>(cam, 115, 0x00200027u);
    if ((r & 0xFFu) != 0u) {
        void* const cam2 = h2::callThis<void*>(0x004EA330, self);
        return A640_Vf213(cam2, out);
    }
    void* const cam3 = h2::callThis<void*>(0x004EA330, self);
    return A640_Vf34(cam3, out);
}

} // namespace h2::impl

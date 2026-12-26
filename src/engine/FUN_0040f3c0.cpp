// FUN_0040f3c0 -- 0x0040F3C0 -- zgroup.cpp: writes a3 bytes from buffer a2 to the file named a1, first through the object's own file layer, else through the C runtime.
//   if ((a5 & 0xFF) == 0) {                                   // only the low byte of the 5th argument is tested (`mov al,[esp+0x14]; test al,al`)
//       id = this->vf70(a1);  p = this->vf26(id);              // +0x118 / +0x68, 1 arg each
//       if (p != 0) { r = p->vf7(id, a2, a3, a4);  if (r != -1) return r; }      // +0x1C, 4 args
//   }
//   if (a4 != 0) {                                             // CRT path with a seek offset: fopen / fseek / fwrite / fclose (cdecl, caller cleans)
//       f = 0x005A1C68(a1, 0x00683520);  if (!f) return -1;
//       0x005A1BBC(f, a4, 0);  r = 0x005A1AD4(a2, 1, a3, f);  0x005A1A7E(f);  return r;
//   }
//   h = this->vf2(a1);  if (!h) return -1;                      // +8, 1 arg
//   r = this->vf16(h, a2, a3);  this->vf7(h);  return r;       // +0x40 (3 args), +0x1C (1 arg)
//
//   uint32_t __thiscall FUN_0040f3c0(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x14
//   EAX: always a full write: -1, the CRT result 0x005A1AD4 (fwrite), p->vf7's result (entered with EAX = p) or this->vf16's result (entered with EAX = a2): the two virtual results that reach
//   EAX go through naked preload thunks (callee-EAX rule) and the lab mocks are naked pass-throughs. Results of vf70 / vf26 / vf2 are only used as values/pointers (not preloaded).
//   Slots from the vtable the object carries (receiver class not identified: `receiver unknown slot 70 / 26 / 7 / 2 / 16`; slot 7 is used on two different receivers, p and this).
//   0x005A1C68 / 0x005A1BBC / 0x005A1AD4 / 0x005A1A7E are the CRT fopen / fseek / fwrite / fclose, cdecl (RET), mocked in the lab (no real file is ever opened).
// Verified in the function lab (tests/lab/FUN_0040f3c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// p->vf7(id, a2, a3, a4): entered with EAX = p (the original still has the vf26 result in EAX), 4 stack args.
__declspec(naked) uint32_t __stdcall FUN_0040f3c0_Vf7P(void* /*p*/, uint32_t /*id*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, ecx
        mov  edx, dword ptr [eax]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [edx + 0x1c]
        ret  20
    }
}
// this->vf16(h, a2, a3): entered with EAX = a2 (the original has just loaded it), 3 stack args.
__declspec(naked) uint32_t __stdcall FUN_0040f3c0_Vf16(void* /*self*/, uint32_t /*h*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 12]
        mov  edx, dword ptr [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [edx + 0x40]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_0040f3c0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    if ((a5 & 0xFFu) == 0) {
        const uint32_t id = h2::vcall<uint32_t>(self, 70, a1);
        void* const p = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 26, id)));
        if (p != nullptr) {
            const uint32_t r = FUN_0040f3c0_Vf7P(p, id, a2, a3, a4);
            if (r != 0xFFFFFFFFu) return r;
        }
    }
    if (a4 != 0) {
        const uint32_t f = h2::callCdecl<uint32_t>(0x005A1C68, a1, 0x00683520u);
        if (f == 0) return 0xFFFFFFFFu;
        h2::callCdecl<uint32_t>(0x005A1BBC, f, a4, 0u);
        const uint32_t r = h2::callCdecl<uint32_t>(0x005A1AD4, a2, 1u, a3, f);
        h2::callCdecl<uint32_t>(0x005A1A7E, f);
        return r;
    }
    const uint32_t h = h2::vcall<uint32_t>(self, 2, a1);
    if (h == 0) return 0xFFFFFFFFu;
    const uint32_t r = FUN_0040f3c0_Vf16(self, h, a2, a3);
    h2::vcall<uint32_t>(self, 7, h);
    return r;
}

} // namespace h2::impl

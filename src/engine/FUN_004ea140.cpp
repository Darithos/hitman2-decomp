// FUN_004ea140 -- 0x004EA140 -- (hm2basecamera.cpp; vtable slot of the base camera, called through the tail jump of ZHM2BaseCamera_FrameUpdate) look up an id on the camera's geometry and forward it
// to the owner object stored at this+0x6E (virtual slot 157).
//
//   uint32_t __thiscall FUN_004ea140(void* this);       // plain RET, no stack argument; EAX = the result of the owner's slot-157 call
//
//   id  = 0;
//   cam = 0x004EA330(this);                                                     __thiscall, no stack argument, RET
//   if ((uint8_t)cam.vf115(0x80200014)) {                                       slot 0x1CC/4 = 115, ONE stack argument, only AL tested
//       p = cam.vf9();                                                          slot 0x24/4 = 9, no stack argument (result dereferenced: [p+8])
//       if (p[+8] != 0) { q = 0x005BB0F0(p[+8]); if (q != 0 && (uint8_t)q[+0x1C] != 0) id = q[0]; }   // 0x005BB0F0: __thiscall, no stack argument, RET
//   }
//   return this[0x6E].vf157(id);                                                slot 0x274/4 = 157, ONE stack argument; EAX at the call = the owner's vtable pointer (`mov eax,[ecx]`)
//
// cov_waiver +0x53..+0x54 (`xor edi,edi` at 0x004EA193): unreachable, the only jump to it is the `jbe` at 0x004EA17F, which directly follows `test cl,cl ; jz`: after the `test` CF = 0 and the
// jz not taken means ZF = 0, so `jbe` (CF=1 or ZF=1) is never taken; the code is not reproduced (edi is 0 there anyway only on the other paths).
// The slot-157 result is the function's EAX and the callee may leave EAX untouched: the call goes through a naked preload thunk (EAX = the vtable pointer, as the original), the lab mock is a naked
// pass-through. Slots read at the call sites; receiver classes unknown (`receiver unknown slot 115/9/157`): every call pushes exactly what the slot pops (the original relies on nothing else).
// Verified in the function lab (tests/lab/FUN_004ea140.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push arg ; call [eax+0x274] ; ret 8
__declspec(naked) uint32_t __stdcall F140_Vf157(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 274h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_004ea140(void* self, void* /*edx*/) {
    uint32_t id = 0u;
    void* const cam = h2::callThis<void*>(0x004EA330, self);
    const uint32_t ok = h2::vcall<uint32_t>(cam, 115, 0x80200014u);
    if ((ok & 0xFFu) != 0u) {
        void* const p = h2::vcall<void*>(cam, 9);
        void* const inner = h2::rdp(p, 8);
        if (inner != nullptr) {
            void* const q = h2::callThis<void*>(0x005BB0F0, inner);
            if (q != nullptr && h2::rd<uint8_t>(q, 0x1C) != 0u) id = h2::rd<uint32_t>(q, 0);
        }
    }
    return F140_Vf157(h2::rdp(self, 0x6E), id);
}

} // namespace h2::impl

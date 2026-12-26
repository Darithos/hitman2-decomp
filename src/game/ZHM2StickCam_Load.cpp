// ZHM2StickCam_Load -- 0x004F5370 -- ZHM2StickCam::Load (hm2stickcam.cpp; no direct caller, vtable slot): load the base camera state, three dwords of this from the stream, then re-initialise.
//
//   uint32_t __thiscall ZHM2StickCam_Load(void* this, void* ar);     // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the slot-41 call (`pop edi ; mov al,1 ; pop esi ; ret 4`)
//
//   0x004EAC60(this, ar);                  // base Load, __thiscall, ONE stack argument (RET 4); result dead
//   0x0042BDE0(ar, &this[0x1A1]);          // operator>>(ZLoadGame*, int*): __thiscall ECX = ar, ONE stack argument (RET 4): the ADDRESS of the field; result dead
//   0x0042BDE0(ar, &this[0x1A5]);
//   0x0042BDE0(ar, &this[0x1A9]);
//   r = this.vf41();                       // `mov eax,[esi] ; mov ecx,esi ; call [eax+0xA4]`, NO stack argument
//   return (r & 0xFFFFFF00) | 1;
//
// Slot 41 = (0x004F5370's table: the vtable run that holds this method at 0x00654BFC (slot 3) starts at 0x00654BF0, the ZHM2StickCam table): slot 41 = 0x004F52F0 (ZHM2StickCam_InitData, plain RET, pops 0);
// the receiver is `this` (ZHM2StickCam) so the pop count 0 is the class's own (the wide set over every vtable says [0..] only through other classes). R1 + callee-EAX: the slot returns through
// `ret` of a function that may leave EAX untouched or write only part of it, and EAX at the call is the vtable pointer (`mov eax,[esi]`), so the call goes through a naked thunk that loads ECX
// and EAX like the original; the lab mock is a naked pass-through that sometimes returns its entry EAX. 0x004EAC60 and 0x0042BDE0 results are dead.
// Verified in the function lab (tests/lab/ZHM2StickCam_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4] ; mov eax,[ecx] ; call [eax+0xA4]    (EAX = the vtable pointer at the call, ECX = this, no stack argument)
__declspec(naked) uint32_t __stdcall F5370_CallVf41(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0xA4]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZHM2StickCam_Load(void* self, void* /*edx*/, void* ar) {
    h2::callThis<uint32_t>(0x004EAC60, self, ar);
    h2::callThis<uint32_t>(0x0042BDE0, ar, static_cast<uint8_t*>(self) + 0x1A1);
    h2::callThis<uint32_t>(0x0042BDE0, ar, static_cast<uint8_t*>(self) + 0x1A5);
    h2::callThis<uint32_t>(0x0042BDE0, ar, static_cast<uint8_t*>(self) + 0x1A9);
    const uint32_t r = F5370_CallVf41(self);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

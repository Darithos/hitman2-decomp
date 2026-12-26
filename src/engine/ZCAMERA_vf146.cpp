// ZCAMERA vtable slot 146 -- 0x00435210 -- run the camera "update" sequence against an object (stream/target) and restore the camera's flag dword afterwards.
//
//   uint32_t __thiscall ZCAMERA_vf146(ZCAMERA* this, ZObj* obj);                       // RET 4; EAX = the result of the LAST call (obj.vf11), see below
//
// saved = this->0x44;                                                                 (EBX; restored at the very end)
// obj.vf10(this, 0);                                                                  (vcall slot 10 = [vtable+0x28], 2 stack args; result unused: 0x00430070 overwrites EAX)
// if (this->0x44 & 0x10000) {                                                         (re-read AFTER the vcall; dword test)
//     this->0x18 = 0;
//     0x00434840(this, obj);                                                          (__thiscall, RET 4; result unused)
// } else {
//     0x004349F0(this, obj);                                                          (__thiscall, RET 4; result unused)
// }
// r = 0x00430070(this, obj);                                                          (__thiscall, RET 4; always writes EAX: `mov eax,[this+0x28]`, so r is a defined full EAX)
// e = obj.vf11();                                                                     (vcall slot 11 = [vtable+0x2c], no stack args; vtable re-read after 0x00430070)
// this->0x44 = saved;
// return e;
//
// EAX AT THE RET: the result of the vf11 call, passed straight through. The target of that virtual call is not known (obj is an arbitrary object) and the original has `r`
// (the EAX of 0x00430070) in EAX when it calls it, so a vf11 that returns without writing EAX would hand `r` back to the caller. A C++ call cannot choose EAX: the call goes
// through a naked preload thunk that loads ECX and EAX (= r) first (CallThisEax0). The results of vf10, 0x00434840 and 0x004349F0 never reach EAX (0x00430070 overwrites it
// before reading it), so those are plain calls.
// Verified in the function lab (tests/lab/ZCAMERA_vf146.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for a __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZCAMERA_vf146_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZCAMERA_vf146(void* self, void* /*edx*/, void* obj) {
    const uint32_t saved = rd<uint32_t>(self, 0x44);
    h2::vcall<void>(obj, 10, self, 0u);
    if (rd<uint32_t>(self, 0x44) & 0x10000u) {
        wr<uint32_t>(self, 0x18, 0u);
        h2::callThis<void>(0x00434840, self, obj);
    } else {
        h2::callThis<void>(0x004349F0, self, obj);
    }
    const uint32_t r = h2::callThis<uint32_t>(0x00430070, self, obj);
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(obj, 0)));
    const uint32_t e = ZCAMERA_vf146_CallThisEax0(reinterpret_cast<uintptr_t>(vt[11]), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)), r);
    wr<uint32_t>(self, 0x44, saved);
    return e;
}

} // namespace h2::impl

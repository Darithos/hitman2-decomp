// ZBoidIf::addMethodDefinitions(OpaqueMethodList_t&) -- 0x00564310 (boid_if.cpp) -- registers the 31 script call methods of the boid interface with
// registerCallMethod 0x005642D0, one after the other, as long as the byte list->0x0C is non-zero (re-read before every call), then clears that byte and chains to
// the base class's addMethodDefinitions 0x0058A680(this, list) (thiscall RET 4).
// Near sibling of ZMoveOnSplineIf_addMethodDefinitions (0x0058E3D0, 25 methods), written separately: this one has 31 methods.
//
//   uint32_t __thiscall ZBoidIf_addMethodDefinitions(ZBoidIf* this, OpaqueMethodList_t* list);   // RET 4; ECX = this (kept in EDI; the first call gets it
//   unchanged in ECX)
//
// EAX at return (R1): 0x0058A680's EAX. That callee begins with `mov al,[list+0xc] ; test al,al ; je ret` and the byte was just set to 0, so it normally returns the EAX
// it was ENTERED with. The original enters it with EAX = the last registerCallMethod result (after the 31st call there is no re-test), or that result with AL = the
// flag byte when a test fails, or the CALLER's EAX with AL = the flag when the very first test fails: hence `entryEax`, and the base-class call goes through a naked
// preload thunk that enters it with that EAX (callee-EAX rule).
// registerCallMethod (0x005642D0, RET 4) writes all of EAX on every path (`mov eax,[0x006B56E0]` first); it reads ECX (= this) only on its overflow path.
// Verified in the function lab (tests/lab/ZBoidIf_addMethodDefinitions.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t ZBoidIf_addMethodDefinitions_tgt;
// __fastcall(self, eaxIn, list): enter the (resolved) 0x0058A680 with ECX = self, EAX = eaxIn and the one stack argument; it pops it and returns to our caller.
__declspec(naked) uint32_t __fastcall ZBoidIf_addMethodDefinitions_BaseEax(void* /*self*/, uint32_t /*eaxIn*/, void* /*list*/) {
    __asm {
        mov  eax, edx
        jmp  dword ptr [ZBoidIf_addMethodDefinitions_tgt]
    }
}
} // namespace

uint32_t __fastcall ZBoidIf_addMethodDefinitions(void* self, uint32_t entryEax, void* list) {
    static const uint32_t kMethods[31] = {
        0x005646B0u, 0x00564710u, 0x005647C0u, 0x00564870u, 0x005649F0u, 0x00564AF0u, 0x00564D40u, 0x005648E0u,
        0x00564C00u, 0x00564E10u, 0x00564E80u, 0x00564EF0u, 0x00564F00u, 0x00564690u, 0x005646A0u, 0x00564620u,
        0x005656E0u, 0x00565810u, 0x005658D0u, 0x00565990u, 0x00564F70u, 0x00564F80u, 0x00565060u, 0x00565200u,
        0x005652B0u, 0x00565310u, 0x00565370u, 0x005654C0u, 0x00565550u, 0x00565C30u, 0x00565CA0u,
    };
    uint32_t eax = entryEax;
    for (int i = 0; i < 31; ++i) {
        const uint8_t enabled = h2::rd<uint8_t>(list, 0x0C);
        eax = (eax & 0xFFFFFF00u) | enabled;
        if (enabled == 0) break;
        eax = h2::callThis<uint32_t>(0x005642D0, self, kMethods[i]);   // registerCallMethod(fn)
    }
    h2::wr<uint8_t>(list, 0x0C, 0);
    ZBoidIf_addMethodDefinitions_tgt = static_cast<uint32_t>(h2::resolveCall(0x0058A680));
    return ZBoidIf_addMethodDefinitions_BaseEax(self, eax, list);
}

} // namespace h2::impl

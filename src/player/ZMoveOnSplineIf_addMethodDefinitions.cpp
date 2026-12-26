// ZMoveOnSplineIf::addMethodDefinitions(OpaqueMethodList_t&) -- 0x0058E3D0 (moveonspline_if.cpp) -- registers the 25 script call methods of the move-on-spline
// interface with registerCallMethod 0x0058E390, one after the other, as long as the byte list->0x0C is non-zero (re-read before every call), then clears that byte
// and chains to the base class's addMethodDefinitions 0x0058A680(this, list) (thiscall RET 4).
// Near sibling of ZScriptItemInterface_t_addMethodDefinitions (0x0057DDF0), written separately: this one has 25 methods and ends in the base-class call.
//
//   uint32_t __thiscall ZMoveOnSplineIf_addMethodDefinitions(ZMoveOnSplineIf* this, OpaqueMethodList_t* list);   // RET 4; ECX = this (kept in EDI; the first call
//   also gets it, ECX is never changed before it)
//
// EAX at return (R1): 0x0058A680's EAX. That callee begins with `mov al,[list+0xc] ; test al,al ; je ret` and the byte was just set to 0, so it normally returns the EAX
// it was ENTERED with (AL = 0). The original enters it with EAX = the last registerCallMethod result with AL = the flag byte, or the CALLER's EAX with AL = the flag when
// the very first test fails: hence `entryEax`, and the base-class call goes through a naked preload thunk that enters it with that EAX (callee-EAX rule).
// registerCallMethod (0x0058E390, RET 4) writes all of EAX on every path (`mov eax,[0x006B6518]` first); it reads ECX (= this) only on its overflow path.
// Verified in the function lab (tests/lab/ZMoveOnSplineIf_addMethodDefinitions.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t ZMoveOnSplineIf_addMethodDefinitions_tgt;
// __fastcall(self, eaxIn, list): enter the (resolved) 0x0058A680 with ECX = self, EAX = eaxIn and the one stack argument; it pops it and returns to our caller.
__declspec(naked) uint32_t __fastcall ZMoveOnSplineIf_addMethodDefinitions_BaseEax(void* /*self*/, uint32_t /*eaxIn*/, void* /*list*/) {
    __asm {
        mov  eax, edx
        jmp  dword ptr [ZMoveOnSplineIf_addMethodDefinitions_tgt]
    }
}
} // namespace

uint32_t __fastcall ZMoveOnSplineIf_addMethodDefinitions(void* self, uint32_t entryEax, void* list) {
    static const uint32_t kMethods[25] = {
        0x0058E650u, 0x0058E730u, 0x0058E780u, 0x0058E890u, 0x0058E980u, 0x0058E9F0u, 0x0058EA60u, 0x0058EAF0u, 0x0058EB80u,
        0x0058EC00u, 0x0058EC80u, 0x0058ED20u, 0x0058ED70u, 0x0058EDE0u, 0x0058EE80u, 0x0058EED0u, 0x0058EF40u, 0x0058EFB0u,
        0x0058F020u, 0x0058F0A0u, 0x0058F120u, 0x0058F190u, 0x0058F200u, 0x0058F210u, 0x0058F220u,
    };
    uint32_t eax = entryEax;
    for (int i = 0; i < 25; ++i) {
        const uint8_t enabled = h2::rd<uint8_t>(list, 0x0C);
        eax = (eax & 0xFFFFFF00u) | enabled;
        if (enabled == 0) break;
        eax = h2::callThis<uint32_t>(0x0058E390, self, kMethods[i]);   // registerCallMethod(fn)
    }
    h2::wr<uint8_t>(list, 0x0C, 0);
    ZMoveOnSplineIf_addMethodDefinitions_tgt = static_cast<uint32_t>(h2::resolveCall(0x0058A680));
    return ZMoveOnSplineIf_addMethodDefinitions_BaseEax(self, eax, list);
}

} // namespace h2::impl

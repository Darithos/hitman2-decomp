// ZActorIf::addMethodDefinitions(OpaqueMethodList_t&) -- 0x00584DB0 (actor_if.cpp) -- registers the 37 script call methods of the actor interface with
// registerCallMethod 0x00584D70, one after the other, as long as the byte list->0x0C is non-zero (re-read before every call), then clears that byte and chains to
// the base class's addMethodDefinitions 0x00588C70(this, list) (thiscall RET 4).
// Near sibling of ZBoidIf_addMethodDefinitions (0x00564310, 31 methods), written separately: this one has 37 methods and its own callees.
//
//   uint32_t __thiscall ZActorIf_addMethodDefinitions(ZActorIf* this, OpaqueMethodList_t* list);   // RET 4; ECX = this (kept in EDI; the first call gets it
//   unchanged in ECX)
//
// EAX at return (R1): 0x00588C70's EAX. That callee begins with `mov al,[list+0xc] ; test al,al ; je ...` and the byte was just set to 0, so what it returns
// depends on the EAX it was ENTERED with. The original enters it with EAX = the last registerCallMethod result (after the 37th call there is no re-test), or that
// result with AL = the flag byte when a test fails, or the CALLER's EAX with AL = the flag when the very first test fails: hence `entryEax`, and the base-class call
// goes through a naked preload thunk that enters it with that EAX (callee-EAX rule).
// registerCallMethod (0x00584D70, RET 4) writes all of EAX on every path (`mov eax,[0x006B6000]` first); it reads ECX (= this) only on its overflow path.
// Verified in the function lab (tests/lab/ZActorIf_addMethodDefinitions.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t ZActorIf_addMethodDefinitions_tgt;
// __fastcall(self, eaxIn, list): enter the (resolved) 0x00588C70 with ECX = self, EAX = eaxIn and the one stack argument; it pops it and returns to our caller.
__declspec(naked) uint32_t __fastcall ZActorIf_addMethodDefinitions_BaseEax(void* /*self*/, uint32_t /*eaxIn*/, void* /*list*/) {
    __asm {
        mov  eax, edx
        jmp  dword ptr [ZActorIf_addMethodDefinitions_tgt]
    }
}
} // namespace

uint32_t __fastcall ZActorIf_addMethodDefinitions(void* self, uint32_t entryEax, void* list) {
    static const uint32_t kMethods[37] = {
        0x00585580u, 0x005855F0u, 0x00586390u, 0x00586440u, 0x005865F0u, 0x00482D70u, 0x00585140u, 0x00585300u,
        0x00585650u, 0x00585740u, 0x005858C0u, 0x00585A20u, 0x00585D30u, 0x00585E00u, 0x00585F60u, 0x00586020u,
        0x00586070u, 0x005860C0u, 0x00586110u, 0x00586190u, 0x00586200u, 0x005862E0u, 0x00586270u, 0x00586340u,
        0x005866D0u, 0x005866F0u, 0x005861B0u, 0x00586A70u, 0x00586AE0u, 0x00586B50u, 0x00585380u, 0x00585420u,
        0x005854D0u, 0x00586710u, 0x005868B0u, 0x005863A0u, 0x00586600u,
    };
    uint32_t eax = entryEax;
    for (int i = 0; i < 37; ++i) {
        const uint8_t enabled = h2::rd<uint8_t>(list, 0x0C);
        eax = (eax & 0xFFFFFF00u) | enabled;
        if (enabled == 0) break;
        eax = h2::callThis<uint32_t>(0x00584D70, self, kMethods[i]);   // registerCallMethod(fn)
    }
    h2::wr<uint8_t>(list, 0x0C, 0);
    ZActorIf_addMethodDefinitions_tgt = static_cast<uint32_t>(h2::resolveCall(0x00588C70));
    return ZActorIf_addMethodDefinitions_BaseEax(self, eax, list);
}

} // namespace h2::impl

// FUN_005dd240 -- 0x005DD240 -- free the buffer a script container owns: `return operator_delete([this])` (0x005F4400: allocator vf3, else the CRT free). The same bytes as FUN_005dd0b0.
//
//   uint32_t __thiscall FUN_005dd240(void* this);     // plain RET, no stack argument (reached only by `mov ecx,[ebp-0x10] ; add ecx,0x24 ; jmp 0x005DD240` in the SEH unwind funclets 0x00638AC6 / 0x00638C7E)
//
//   p = [this] ; return 0x005F4400(p) ;               // __cdecl, ONE stack argument (`push eax ; call ; pop ecx ; ret`); the original returns the callee's EAX
// EAX AT THE RET (R1, callee-EAX): 0x005F4400 writes EAX first thing (`mov eax,[0x006643CC]`) and then returns the allocator slot's / the CRT free's result, so its entry EAX is irrelevant
// and a plain call returns exactly the original's EAX. Verified in the function lab (tests/lab/FUN_005dd240.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dd240(void* self, void* /*edx*/) {
    return h2::callCdecl<uint32_t>(0x005F4400, h2::rd<uint32_t>(self, 0));
}

} // namespace h2::impl

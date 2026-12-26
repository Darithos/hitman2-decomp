// FUN_00614b70 -- 0x00614B70 -- ask this.vf3(a1) for a record; return 0 if the word at record+2 is set, else the dword at record+0x34.
//
//   uint32_t __thiscall FUN_00614b70(void* this, uint32_t a1);        // RET 4; EAX = 0 or [rec+0x34]
//
//   rec = this.vf3(a1);                  // `call [vt+0xC]`: slot 0xC/4 = 3 counted from the pointer stored at [this+0] (the receiver is g_pSysInterface->0x18A0->0x18, a renderer-side
//                                        // class that is not in data/vtables_raw.json, so its stored vtable address and slot target are unknown); one stack argument, ECX = this
//   if (*(uint16_t*)(rec + 2) != 0) return 0;     // `xor eax,eax`
//   return [rec + 0x34];                           // `mov eax,[eax+0x34]`
//
// EAX AT THE RET: written in full on both paths (`xor eax,eax` / `mov eax,[eax+0x34]`); the virtual callee's result is only dereferenced (a pointer), never returned, so no
// callee-EAX preload is needed (a callee that returned without writing EAX would hand rec = the caller's EAX to the deref in the original too: the call is made as in the original).
// ARITY of the slot target: one push, nothing after the call pops: RET 4 is the callee's (inferred from the push count and the stack balance of the function: this function's own RET 4
// is the caller's cleanup of ITS argument).
// Caller: FUN_004cd0b0 (0x004CD0EF): `mov ecx,[[g_pSysInterface]+0x18A0]+0x18 ; push edi ; call` then tests AL.
// Verified in the function lab (tests/lab/FUN_00614b70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00614b70(void* self, void* /*edx*/, uint32_t a1) {
    const void* const rec = reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(self, 3, a1)));
    if (h2::rd<uint16_t>(rec, 2) != 0) return 0u;
    return h2::rd<uint32_t>(rec, 0x34);
}

} // namespace h2::impl

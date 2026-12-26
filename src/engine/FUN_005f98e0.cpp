// FUN_005f98e0 -- 0x005F98E0 -- soundgraph.cpp: allocate an array of [this+0x805D] dwords (stored at this+0x803D) and fill it with the results of this->vf15() (one call per element).
//
//   uint32_t __thiscall FUN_005f98e0(void* this);       // plain RET, no stack argument; ECX read (ESI = this)
//
//   n = [this+0x805D] ; [this+0x803D] = 0x005D4FD0(n << 2) ;          // __cdecl, one stack argument, plain RET (ECX not read)
//   n = [this+0x805D] (RE-READ) ; for (i = 0; i < n (signed); ) { v = this->vf15() ; [[this+0x803D] + i*4] = v ; (array pointer RE-READ after the call) ; n = [this+0x805D] (RE-READ) ; ++i ; }
//   return n ;                                                          // EAX = the last count read (nothing else writes EAX after the last call)
//
// EAX AT THE RET: the last value read from [this+0x805D]. The virtual call [vt+0x3C] (no stack argument) is entered with EAX = that count (`mov eax,[esi+0x805D]` before the loop and at its bottom): preload
// thunk (EAX = count, ECX = this, EDX = the vtable pointer as in the original), because a slot that leaves EAX untouched stores the count into the array. Slot 15 on `this`: receiver unknown slot 15
// (class of the sound-graph object not named; no push). Reads/writes are in the original's order.
// Verified in the function lab (tests/lab/FUN_005f98e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ECX = obj, EAX = eaxIn, EDX = [obj], call [edx+0x3C].
__declspec(naked) uint32_t __cdecl FUN_005f98e0_Vf15(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 3Ch]
        ret
    }
}
} // namespace

uint32_t __fastcall FUN_005f98e0(void* self, void* /*edx*/) {
    uint32_t n = h2::rd<uint32_t>(self, 0x805D);
    const uint32_t arr = h2::callCdecl<uint32_t>(0x005D4FD0, n << 2);
    h2::wr<uint32_t>(self, 0x803D, arr);
    n = h2::rd<uint32_t>(self, 0x805D);
    int32_t i = 0;
    if ((int32_t)n > 0) {
        do {
            const uint32_t v = FUN_005f98e0_Vf15(self, n);
            h2::wr<uint32_t>((void*)(uintptr_t)h2::rd<uint32_t>(self, 0x803D), (uintptr_t)i * 4u, v);
            n = h2::rd<uint32_t>(self, 0x805D);
            ++i;
        } while (i < (int32_t)n);
    }
    return n;
}

} // namespace h2::impl

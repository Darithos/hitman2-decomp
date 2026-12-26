// FUN_005dd950 -- 0x005DD950 -- free a script container's element array: `return 0x005C93B0([this], 0x1D)` -- the deallocator wrapper called with the buffer pointer and a byte count of 0x1D (29).
//
//   uint32_t __thiscall FUN_005dd950(void* this);      // plain RET, no stack argument (reached only by `mov ecx,[ebp-0x10] ; jmp 0x005DD950` in the SEH unwind funclets 0x00638B50 / 0x00638B9C ...)
//
//   p = [this] ; return 0x005C93B0(p, 0x1D) ;          // __stdcall-like, TWO stack arguments, RET 8 (pushes 0x1D, then p: p is the first argument); ECX is not an input of it
// EAX AT THE RET (R1, callee-EAX): 0x005C93B0 writes EAX first thing (`mov eax,[0x006643CC]`) and returns the allocator slot's / the CRT free's result (verified as FUN_005c93b0), so its entry EAX is
// irrelevant and a plain call returns exactly the original's EAX. Verified in the function lab (tests/lab/FUN_005dd950.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dd950(void* self, void* /*edx*/) {
    return h2::callStd<uint32_t>(0x005C93B0, h2::rd<uint32_t>(self, 0), 0x1Du);
}

} // namespace h2::impl

// CheckAndMakeStaticContainer (second copy) -- 0x004423E0 -- a single `jmp 0x00425D50` (which itself is `jmp 0x00404C80`, a bare RET).
//
//   uint32_t __thiscall CheckAndMakeStaticContainer_004423E0(ZGEOM* this);      // RET; callers read EAX: see below
//
// return 0x00425D50(this);                // TAIL CALL: ECX = this unchanged, no stack arguments
//
// EAX AT THE RET (ENTRY-EAX): the whole chain (0x004423E0 -> 0x00425D50 -> 0x00404C80, a bare RET) never writes EAX, so the original returns the CALLER's EAX
// unchanged: `entryEax` (the hook stub copies the caller's EAX into EDX for functions whose second parameter is so named). It is loaded into EAX by a naked thunk
// before the call (CheckAndMakeStaticContainer_004423E0_CallEax0), exactly as the original reaches the callee.
// Verified in the function lab (tests/lab/CheckAndMakeStaticContainer_004423E0.cpp), full EAX compared against the original called through lab::EaxThunk.
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments that returns without writing EAX.
__declspec(naked) uint32_t __stdcall CheckAndMakeStaticContainer_004423E0_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall CheckAndMakeStaticContainer_004423E0(void* self, uint32_t entryEax) {
    return CheckAndMakeStaticContainer_004423E0_CallEax0(h2::resolveCall(0x00425D50), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), entryEax);
}

} // namespace h2::impl

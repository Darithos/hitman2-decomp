// GetDefaultDLCFiles -- 0x0044B5C0 -- a single `jmp 0x0047E340` (the common empty virtual method: `ret 4`).
//
//   uint32_t __thiscall GetDefaultDLCFiles(ZGEOM* this, STRREFTAB* param_1);    // callee RET 4: 1 stack argument; callers read EAX: see below
//
// return 0x0047E340(this, param_1);       // TAIL CALL: ECX = this and the stack argument pass through; 0x0047E340 is one `ret 4`
//
// EAX AT THE RET (ENTRY-EAX): neither this function nor 0x0047E340 (a bare `ret 4`) ever writes EAX, so the original returns the CALLER's EAX unchanged:
// `entryEax` (the hook stub copies the caller's EAX into EDX for functions whose second parameter is so named). It is loaded into EAX by a naked thunk before
// the call (GetDefaultDLCFiles_CallEax1), exactly as the original reaches the callee.
// Verified in the function lab (tests/lab/GetDefaultDLCFiles.cpp), full EAX compared against the original called through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a0 ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it) that returns without writing EAX.
__declspec(naked) uint32_t __stdcall GetDefaultDLCFiles_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall GetDefaultDLCFiles(void* self, uint32_t entryEax, void* param1) {
    return GetDefaultDLCFiles_CallEax1(h2::resolveCall(0x0047E340), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), entryEax,
                                       static_cast<uint32_t>(reinterpret_cast<uintptr_t>(param1)));
}

} // namespace h2::impl

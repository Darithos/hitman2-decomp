// FUN_00555a40 -- 0x00555A40 (saveinv.cpp, CSaveVector-style array holder, unnamed) -- free the array pointer at this+8: `mov eax,[ecx+8] ; push eax ; call 0x004029D0 ; pop ecx ; ret`
// (an SEH unwind handler target: the two Unwind@ thunks that call it do so with ECX = the object).
//
//   uint32_t __thiscall FUN_00555a40(void* this);      // plain RET, no stack argument; EAX = whatever 0x004029D0 leaves in EAX (see below)
//
//   p = this->0x08;
//   return 0x004029D0(p);                         // operator_delete / free: __cdecl, one stack argument (the `pop ecx` removes it)
//
// EAX AT THE RET (callee-EAX rule): 0x004029D0 ends in a virtual call through [g_6A8C58] slot 3 or in a tail jump to 0x005A0D12, both of which can return without writing EAX
// (0x005A0D12 returns at once for a null pointer), so the original's EAX at the call (= p, `mov eax,[ecx+8]` is still in EAX) can come back. A plain callCdecl would return compiler junk
// in that case: the call goes through a naked thunk that loads EAX = p like the original (and the lab mocks 0x004029D0 with a naked pass-through that sometimes returns its entry EAX).
// Verified in the function lab (tests/lab/FUN_00555a40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,eaxIn ; push arg ; call fn ; add esp,4   (a __cdecl callee with one stack argument; `fn` = the lab-resolvable address)
__declspec(naked) uint32_t __stdcall FUN_00555a40_CdeclEax(uintptr_t /*fn*/, uint32_t /*eaxIn*/, void* /*arg*/) {
    __asm {
        mov edx, [esp + 4]
        mov eax, [esp + 8]
        push dword ptr [esp + 12]
        call edx
        add esp, 4
        ret 12
    }
}
} // namespace

uint32_t __fastcall FUN_00555a40(void* self, void* /*edx*/) {
    void* const p = h2::rdp(self, 0x08);
    return FUN_00555a40_CdeclEax(h2::resolveCall(0x004029D0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)), p);
}

} // namespace h2::impl

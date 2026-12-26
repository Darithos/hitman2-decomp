// ZSaveGame destructor -- 0x0042ACD0 -- reset the vtable pointer to the ZSaveGame vtable, then TAIL-JUMP to FreeAll (0x0042ACE0).
//
//   uint32_t __thiscall ZSaveGame_dtor(ZSaveGame* this);                      // RET (the FreeAll's RET); callers read EAX: see below
//
// this->vtable = 0x0063B6C4;
// return ZSaveGame::FreeAll(this);        // `jmp 0x0042ACE0`: ECX = this, no stack arguments, plain RET
//
// EAX AT THE RET (ENTRY-EAX): the dtor never writes EAX, and ZSaveGame::FreeAll can return without writing it either (when this->8 is null and this->4 is null the
// only code run writes no EAX), so the original then returns the CALLER's EAX unchanged (and on the other paths EAX is the result of the last virtual call). The
// original's EAX at the jump is therefore the caller's EAX: `entryEax` (the hook stub copies the caller's EAX into EDX for such functions) is loaded into EAX
// by a small naked thunk before the call (ZSaveGame_dtor_CallEax0), exactly as the original reaches FreeAll.
// Verified in the function lab (tests/lab/ZSaveGame_dtor.cpp), full EAX compared against the original called through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZSaveGame_dtor_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZSaveGame_dtor(void* self, uint32_t entryEax) {
    wr<uint32_t>(self, 0, 0x0063B6C4u);
    return ZSaveGame_dtor_CallEax0(h2::resolveCall(0x0042ACE0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), entryEax);
}

} // namespace h2::impl

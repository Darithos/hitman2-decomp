// FUN_004bbfe0 -- 0x004BBFE0 -- reset the vtable pointer to the ZWinGfxHandler vtable, then TAIL-JUMP to the base destructor body 0x0043F030 (wingfx.cpp).
//
//   uint32_t __thiscall FUN_004bbfe0(void* this);                      // plain RET (0x0043F030's RET); callers read EAX: see below
//
// this->vtable = 0x0064F928;                   // `mov dword ptr [ecx],0x64F928`: the vtable that the constructor 0x004BBF90 stores into [this] (ZWinGfxHandler, data\vtables_raw.json)
// return 0x0043F030(this);                     // `jmp 0x0043F030`: ECX = this, no stack arguments, plain RET (RET 0, reads ECX first)
//
// EAX AT THE RET (ENTRY-EAX): this function never writes EAX and 0x0043F030 (an SEH-frame destructor body, `retn` after `mov ecx,[esp+0xc]`...) is not proven to write all of EAX on every path,
// so the original's EAX at the jump is the CALLER's EAX: `entryEax` (the hook stub copies the caller's EAX into EDX for such functions) is loaded into EAX by a small naked thunk
// before the call (FUN_004bbfe0_CallEax0), exactly as the original reaches the callee.
// Same shape as ZSaveGame_dtor. Verified in the function lab (tests/lab/FUN_004bbfe0.cpp), full EAX compared against the original called through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::wr;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall FUN_004bbfe0_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_004bbfe0(void* self, uint32_t entryEax) {
    wr<uint32_t>(self, 0, 0x0064F928u);
    return FUN_004bbfe0_CallEax0(h2::resolveCall(0x0043F030), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), entryEax);
}

} // namespace h2::impl

// FUN_005888a0 -- 0x005888A0 -- destructor body of the List script interface: store the class vtable 0x0065DB08 into [this], then TAIL-JUMP to the base destructor body 0x00567410.
//
//   uint32_t __thiscall FUN_005888a0(ZListIf* this);        // plain RET (the base body's RET), no stack argument; callers: FUN_00588880 (0x00588883), FUN_005849C0 (0x005849C6), two unwind funclets
//
// [this] = 0x0065DB08;
// return FUN_00567410(this);              // `jmp 0x00567410`: ECX = this, plain RET
//
// EAX AT THE RET (ENTRY-EAX): neither this function nor the base body (`mov [ecx],0x0065D648 ; ret`) ever writes EAX, so the original returns the CALLER's EAX unchanged:
// `entryEax` (the hook stub copies the caller's EAX into EDX for such functions) is loaded back into EAX by a small naked thunk before the call, as in src/game/ZSaveGame_dtor.cpp.
// Verified in the function lab (tests/lab/FUN_005888a0.cpp), full EAX compared against the original called through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::wr;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an original __thiscall callee without stack arguments that never writes EAX.
__declspec(naked) uint32_t __stdcall FUN_005888a0_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005888a0(void* self, uint32_t entryEax) {
    wr<uint32_t>(self, 0, 0x0065DB08u);
    return FUN_005888a0_CallEax0(h2::resolveCall(0x00567410), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), entryEax);
}

} // namespace h2::impl

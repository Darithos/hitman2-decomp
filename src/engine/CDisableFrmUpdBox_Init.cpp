// CDisableFrmUpdBox_Init -- 0x00503090 -- CDisableFrmUpdBox::Init(first, second) (vtable data reference 0x00656AD0): run the setup 0x00503240 with the SECOND argument, then clear the byte this+0x7F.
//
//   uint32_t __thiscall CDisableFrmUpdBox_Init(void* this, uint32_t first, uint32_t second);    // RET 8; EAX = the setup's EAX (all 32 bits); `first` is not used
//
//   r = 0x00503240(this, second);              // __thiscall, one stack argument (RET 4); entered with EAX = second (`mov eax,[esp+8]` is the last write before the call)
//   this->byte[0x7F] = 0;
//   return r;                                  // the byte store does not touch EAX
//
// EAX (R1): 0x00503240 ends `... call 0x005AE5C0 ... ret 4`: its EAX is whatever that last callee leaves, which may be the EAX the setup was entered with, so it is called through a naked
// preload thunk with EAX = second. No `entryEax` (the original overwrites EAX with `second` before the call).
// Verified in the function lab (tests/lab/CDisableFrmUpdBox_Init.cpp): the callee is a naked EAX pass-through mock. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; push a ; mov eax,eaxIn ; call edx   -- an original __thiscall callee with ONE stack argument that may return without writing all of EAX
__declspec(naked) uint32_t __stdcall CDFUBInit_CallThisEax1(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*a*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 12]
        mov  eax, [esp + 20]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall CDisableFrmUpdBox_Init(void* self, void* /*edx*/, uint32_t /*first*/, uint32_t second) {
    const uint32_t r = CDFUBInit_CallThisEax1(h2::resolveCall(0x00503240), self, second, second);
    h2::wr<uint8_t>(self, 0x7F, 0u);
    return r;
}

} // namespace h2::impl

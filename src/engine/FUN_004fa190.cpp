// FUN_004fa190 -- 0x004FA190 -- Load(stream) of CLevelControl02 (c0_2.cpp; same shape as CLevelControl01_Load): run the base load 0x005069F0; when it reports success (AL != 0) read the byte
// this+0x267 (0x0042BE20), the sub-objects this+0x26E and this+0x31A (0x0042C010) and the byte this+0x255 (0x0042BE20) from the stream, call CLevelControl02_LoadInit (0x004FA1F0, no
// argument) and return 1 in AL, else return the base load's EAX.
//
//   uint32_t __thiscall FUN_004fa190(void* this, void* stream);    // RET 4; second parameter is `entryEax` (the hook stub passes the caller's EAX in EDX)
//
//   r = 0x005069F0(this, stream);   if ((uint8_t)r == 0) return r;                                  // callee entered with the caller's EAX, writes only AL on some paths
//   0x0042BE20(stream, this+0x267);  0x0042C010(stream, this+0x26E);  0x0042C010(stream, this+0x31A);  0x0042BE20(stream, this+0x255);   // __thiscall on the stream, RET 4 each
//   r2 = 0x004FA1F0(this);                                                                          // __thiscall, no stack argument, plain RET; writes all of EAX (its own first instruction)
//   return (r2 & 0xFFFFFF00) | 1;
//
// Verified in tests/lab/FUN_004fa190.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
__declspec(naked) uint32_t __stdcall F4fa190_CallThisEax1(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*a*/, uint32_t /*eaxIn*/) {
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

uint32_t __fastcall FUN_004fa190(void* self, uint32_t entryEax, void* stream) {
    const uint32_t r = F4fa190_CallThisEax1(h2::resolveCall(0x005069F0), self, reinterpret_cast<uint32_t>(stream), entryEax);
    if ((r & 0xFFu) == 0u) return r;
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x267);
    h2::callThis<uint32_t>(0x0042C010, stream, p + 0x26E);
    h2::callThis<uint32_t>(0x0042C010, stream, p + 0x31A);
    h2::callThis<uint32_t>(0x0042BE20, stream, p + 0x255);
    const uint32_t r2 = h2::callThis<uint32_t>(0x004FA1F0, self);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

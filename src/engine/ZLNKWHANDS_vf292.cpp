// ZLNKWHANDS vtable slot 292 -- 0x004845C0 -- if the flag byte of the sub-object at +0x293 is non-zero, set bit 0x400000 in the dword at +0x105.
//
//   uint32_t __thiscall ZLNKWHANDS_vf292(ZLNKWHANDS* this);                 // plain RET; EAX = (caller's EAX & 0xFFFFFF00) | the flag byte, see below (callers may read it)
//
// r = callThis(0x0046FE10, this + 0x293)             -- `mov al,[ecx] ; ret`: __thiscall, no stack args, writes ONLY AL
// if (r & 0xFF) *(uint32_t*)(this + 0x105) |= 0x400000;                                 // `or dword ptr [esi+0x105],0x400000` (unaligned read-modify-write)
// return r;
//
// EAX AT THE RET (callee-EAX rule + entry EAX): 0x0046FE10 writes only AL, so the original returns the CALLER's EAX at function entry with AL replaced by the flag byte (nothing in between
// writes EAX). The function therefore takes `uint32_t entryEax` as its second parameter (the hook stub copies the caller's EAX into it) and calls 0x0046FE10 through a naked thunk that
// preloads ECX and EAX = entryEax (ZLNKWHANDS_vf292_CallEax0); the thunk's result is the return value.
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf292.cpp), full EAX compared (lab::EaxThunk supplies the caller's EAX; the real 0x0046FE10 runs). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall callee, no stack arguments, that may return without writing all of EAX.
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf292_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf292(void* self, uint32_t entryEax) {
    const uint32_t r = ZLNKWHANDS_vf292_CallEax0(h2::resolveCall(0x0046FE10),
                                                 static_cast<uint32_t>(reinterpret_cast<uintptr_t>(static_cast<uint8_t*>(self) + 0x293)), entryEax);
    if ((r & 0xFFu) != 0u) wr<uint32_t>(self, 0x105, rd<uint32_t>(self, 0x105) | 0x400000u);
    return r;
}

} // namespace h2::impl

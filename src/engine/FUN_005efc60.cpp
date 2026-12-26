// FUN_005efc60 -- 0x005EFC60 -- sound-engine object vtable slot 126 (vtables 0x00661420 / 0x00661810: 0x00661618 / 0x00661A08; no direct caller): "the room of `a`": 0x004355C0(a) (CurrentRoom),
// or the engine object's default room when `a` is null.
//
//   uint32_t __stdcall FUN_005efc60(void* a);        // RET 4; ECX is NOT an input (`mov ecx,[esp+4]` is the first access) and EDX is unused: a __stdcall function in the
//                                                    //   __fastcall(ecx, edx, args) form; EAX = the full value below
//
//   if (a == 0) { cell = [0x006643D8]; sys = [cell]; eng = [sys + 0x98]; return [eng + 0xAD8]; }     // .rdata cell holding 0x006A8C64 (&g_pSysInterface); unchecked loads
//   return 0x004355C0(a);                                  // `call` with ECX = a: __thiscall, no stack argument, plain RET; EAX = its result in full
//
// Callee-EAX: 0x004355C0 (`mov eax,[ecx+0x18] ; test ; jnz ret ; mov eax,[0x006A8C64] ; mov ecx,[eax+0x98] ; mov eax,[ecx+0xAD8] ; ret`) writes EAX as its FIRST instruction on every path, so
// a plain call returns the full result (checked in its asm). Globals: g_pSysInterface 0x006A8C64 is read once on the null path; 0x006643D8 is .rdata (read with g<>).
// Convention decided from the asm (the first access is `mov ecx,[esp+4]`, RET 4).
// Verified in the function lab (tests/lab/FUN_005efc60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005efc60(void* /*ecx*/, void* /*edx*/, void* a) {
    if (a == nullptr) {
        const void* const sys = h2::gp(h2::g<uint32_t>(0x006643D8));
        const void* const eng = h2::rdp(sys, 0x98);
        return h2::rd<uint32_t>(eng, 0xAD8);
    }
    return h2::callThis<uint32_t>(0x004355C0, a);
}

} // namespace h2::impl

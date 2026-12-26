// FUN_00410c90 -- 0x00410C90 -- vtable method (slot 10 of the class with vtable 0x0063BBC8, and the same body in 0x0063BCC0 / 0x0063BCF4 / 0x0063BD64): stores 0 through its
// second argument and returns that pointer.
//
//   uint32_t* __thiscall FUN_00410c90(void* this /*ignored*/, uint32_t a1 /*ignored*/, uint32_t* out);   // RET 8; EAX = out (`mov eax,[esp+8]`; `mov [eax],0`)
//
// The original loads `out` into EAX, writes a dword 0 through it and returns with EAX = out (a pointer, all of EAX). ECX and the first stack argument are never read.
// Verified in the function lab (tests/lab/FUN_00410c90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t* __fastcall FUN_00410c90(void* /*self*/, void* /*edx*/, uint32_t /*a1*/, uint32_t* out) {
    h2::wr<uint32_t>(out, 0, 0u);
    return out;
}

} // namespace h2::impl

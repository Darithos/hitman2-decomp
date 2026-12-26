// FUN_005ca430 -- 0x005CA430 -- zanimfile: LOAD-side twin of FUN_005ca3e0: reads five fields from a stream into this through global function pointers.
//
//   uint32_t __thiscall FUN_005ca430(void* this, void* stream);   // RET 4; ECX read (ESI = this)
//
//   r_a = *(fn*)0x00664400 (EBX, read at entry), r_b = *(fn*)0x006643FC (EBP, read after the first call); each a __thiscall(stream, ptr) RET 4 function.
//   r_a(stream, this) ; r_b(stream, this+0xC) ; r_a(stream, this+0x10) ; r_a(stream, this+0x1C) ; return r_b(stream, this+0x28) ;
// EAX AT THE RET: the result of the last call (pointer dwords are .rdata constants, no callee-EAX preload; limit noted in the lab test).
// Verified in the function lab (tests/lab/FUN_005ca430.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ca430(void* self, void* /*edx*/, void* stream) {
    const uintptr_t rA = h2::g<uint32_t>(0x00664400);
    h2::callThis<uint32_t>(rA, stream, (uint32_t)(uintptr_t)self);
    const uintptr_t rB = h2::g<uint32_t>(0x006643FC);
    h2::callThis<uint32_t>(rB, stream, (uint32_t)((uintptr_t)self + 0xC));
    h2::callThis<uint32_t>(rA, stream, (uint32_t)((uintptr_t)self + 0x10));
    h2::callThis<uint32_t>(rA, stream, (uint32_t)((uintptr_t)self + 0x1C));
    return h2::callThis<uint32_t>(rB, stream, (uint32_t)((uintptr_t)self + 0x28));
}

} // namespace h2::impl

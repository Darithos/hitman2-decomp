// FUN_00598400 -- 0x00598400 -- movealongpath.cpp: save 14 consecutive dwords (this+0 .. this+0x34) to a save stream (counterpart of FUN_005984b0, which loads them).
//
//   uint32_t __thiscall FUN_00598400(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the last stream call (`mov al,1` writes only AL)
//
//   for (i = 0; i < 14; ++i) 0x0042BDC0(stream, [this + 4*i]);   // ZSaveGame::operator<<(int): __thiscall, 1 stack argument (the VALUE), RET 4; returns the stream (ESI) in EAX on its only path
//   return true;
//
// The original is unrolled (14 `mov r,[esi+off] ; push r ; mov ecx,edi ; call 0x0042BDC0`); each value is read from memory right before its call, in the original's order (the mock of the
// callee may change memory, but not this object). Callee-EAX: 0x0042BDC0 writes all of EAX (EAX = ECX) on its only path, so the plain call result is returned.
// Verified in the function lab (tests/lab/FUN_00598400.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00598400(void* self, void* /*edx*/, void* stream) {
    uint32_t r = 0;
    for (uint32_t off = 0; off < 0x38u; off += 4u) {
        const uint32_t v = h2::rd<uint32_t>(self, off);
        r = h2::callThis<uint32_t>(0x0042BDC0, stream, v);
    }
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

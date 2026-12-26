// ZSoundClock_Save -- 0x004A6200 -- (vtable slot at 0x0064D570, no direct caller) clear bit 6 of the flag dword at this+8 and write three dwords of the clock to the save stream.
//
//   uint32_t __thiscall ZSoundClock_Save(void* this, void* stream);   // RET 4; EAX = (r3 & 0xFFFFFF00) | 1, r3 = the result of the last stream call (`mov al,1` writes only AL)
//
//   [this+8] &= ~0x40;
//   r1 = 0x0042BDC0(stream, [this+0x1D2]);    // ZSaveGame::operator<<(int): __thiscall, ONE stack argument (RET 4), returns the stream (`mov eax,esi`, all of EAX on its only path)
//   r2 = 0x0042BDC0(r1,     [this+0x1F2]);    // chained: ECX = the previous result
//   r3 = 0x0042BDC0(r2,     [this+0x1EE]);
//   return (r3 & 0xFFFFFF00) | 1;
//
// The original loads [this+0x1F2], [this+0x1EE] and [this+0x1D2] BEFORE the first call (so the call order of the stores does not matter) and pushes them in the order 1EE, 1F2, 1D2.
// 0x0042BDC0 (operator<<(ZSaveGame*, int)) writes EAX on its single path (read: `mov eax,esi ; pop esi ; ret 4`), so the results can be chained and returned without a preload thunk.
// No direct caller (vtable slot only): the convention comes from the asm (`mov ecx,[esp+8]` after one push = the first stack argument, `ret 4`).
// Verified in the function lab (tests/lab/ZSoundClock_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZSoundClock_Save(void* self, void* /*edx*/, void* stream) {
    const uint32_t flags = h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu;
    const uint32_t v1F2 = h2::rd<uint32_t>(self, 0x1F2);
    h2::wr<uint32_t>(self, 0x8, flags);
    const uint32_t v1EE = h2::rd<uint32_t>(self, 0x1EE);
    const uint32_t v1D2 = h2::rd<uint32_t>(self, 0x1D2);
    const uint32_t r1 = h2::callThis<uint32_t>(0x0042BDC0, stream, v1D2);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDC0, reinterpret_cast<const void*>(static_cast<uintptr_t>(r1)), v1F2);
    const uint32_t r3 = h2::callThis<uint32_t>(0x0042BDC0, reinterpret_cast<const void*>(static_cast<uintptr_t>(r2)), v1EE);
    return (r3 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

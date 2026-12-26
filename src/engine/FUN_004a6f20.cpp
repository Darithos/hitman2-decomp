// FUN_004a6f20 -- 0x004A6F20 -- vtable slot (data reference 0x0064DF54): clear flag 0x40 in the dword at this+8, then read a 12-byte float vector from the load stream into this+0x72 (`stream >> (float*)(this+0x72)`).
//
//   uint32_t __thiscall FUN_004a6f20(void* this, void* stream);   // RET 4; ECX read first (this); EAX = (result of 0x0042BEA0 & 0xFFFFFF00) | 1   (`mov al,1` after the call: ONLY AL is written)
//
//   [this+8] &= 0xFFFFFFBF;
//   0x0042BEA0(stream, this + 0x72);   // ZLoadGame::operator>> : __thiscall (ECX = stream, read from [esp+8] after the `push ecx`), one stack argument (RET 4); returns the stream pointer in all of EAX
//                                      // (`mov eax,esi ; pop esi ; ret 4`: it writes EAX on every path, so the call result is what bits 8..31 hold; it calls [vtable+0x18](this+0x72, 12))
//   return (callResult & 0xFFFFFF00) | 1;
//
// Verified in the function lab (tests/lab/FUN_004a6f20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004a6f20(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BEA0, stream, (uint32_t)(uintptr_t)self + 0x72u);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

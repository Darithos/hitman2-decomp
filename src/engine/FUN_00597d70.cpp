// FUN_00597d70 -- 0x00597D70 -- movealongpath.cpp: load the path-follow state from a load stream: a vector, a dword, a byte, four dwords, then three sub-records (this+0x21, +0x4D, +0x85).
//
//   uint32_t __thiscall FUN_00597d70(void* this, void* stream);   // RET 4; EAX = (r & 0xFFFFFF00) | 1, r = the result of the last call 0x00598890 (`mov al,1` writes only AL)
//
//   0x0042BEA0(stream, this);                    // ZLoadGame::operator>>(float*)  __thiscall, 1 stack arg (pointer), RET 4
//   0x0042BDE0(stream, this+0x0C);               // operator>>(int*)               __thiscall, 1 stack arg (pointer), RET 4
//   0x0042BE20(stream, this+0x10);               // operator>>(bool*)              __thiscall, 1 stack arg (pointer), RET 4
//   0x0042BDE0(stream, this+0x11); (this+0x15); (this+0x19); (this+0x1D);
//   0x00598820(this+0x21, stream);               // __thiscall, 1 stack arg, RET 4
//   0x005984B0(this+0x4D, stream);  0x005984B0(this+0x85, stream);          // FUN_005984b0 (14 dwords each), __thiscall, 1 stack arg, RET 4
//   r = 0x00598890(this+0x21, this+0x4D, this+0x85);   // __thiscall, 2 stack args (C order: first = this+0x4D), RET 8; it writes [ecx+0x24],[ecx+0x28] and returns its first argument in EAX
//   return (r & 0xFFFFFF00) | 1;
//
// Callee-EAX: 0x00598890 writes all of EAX on its only path (`mov eax,[esp+4]`), so the plain result is returned (the stream callees write EAX = ECX). Arities from the callees' own RET n.
// Verified in the function lab (tests/lab/FUN_00597d70.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00597d70(void* self, void* /*edx*/, void* stream) {
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    h2::callThis<uint32_t>(0x0042BEA0, stream, base);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x0Cu);
    h2::callThis<uint32_t>(0x0042BE20, stream, base + 0x10u);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x11u);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x15u);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x19u);
    h2::callThis<uint32_t>(0x0042BDE0, stream, base + 0x1Du);
    void* const sub21 = reinterpret_cast<void*>(static_cast<uintptr_t>(base + 0x21u));
    void* const sub4d = reinterpret_cast<void*>(static_cast<uintptr_t>(base + 0x4Du));
    void* const sub85 = reinterpret_cast<void*>(static_cast<uintptr_t>(base + 0x85u));
    h2::callThis<uint32_t>(0x00598820, sub21, stream);
    h2::callThis<uint32_t>(0x005984B0, sub4d, stream);
    h2::callThis<uint32_t>(0x005984B0, sub85, stream);
    const uint32_t r = h2::callThis<uint32_t>(0x00598890, sub21, base + 0x4Du, base + 0x85u);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

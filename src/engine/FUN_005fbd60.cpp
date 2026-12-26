// FUN_005fbd60 -- 0x005FBD60 -- check whether the COM object at this+4 supports property 1 (both Get and Set): run 0x005FBC40 on it, then ask 0x005FBCD0(obj, 1).
//
//   uint32_t __thiscall FUN_005fbd60(void* this);         // plain RET, no stack argument. No direct caller (vtable slot 3 of three classes: 0x00662298, 0x006622AC, 0x006622D8)
//
//   o = [this+4];
//   if (!o) return (entryEax & 0xFFFFFF00);                // `xor al,al` only: EAX bits 8..31 are the CALLER's: `entryEax`
//   0x005FBC40(o);                                         // __thiscall, no stack argument, plain RET; its result is dead
//   r = 0x005FBCD0([this+4] /*re-read*/, 1);               // register convention: ECX = obj, EDX = 1 (plain RET, writes all of EAX with 0 or 1)
//   return (r & 0xFFFFFF00) | (r != 0);                    // `test eax,eax ; setnz al`
//
// EAX AT THE RET: 0x005FBCD0 writes ALL of EAX on both of its paths (read from its asm: `xor eax,eax` / `sbb eax,eax ; inc eax`), so the call needs no EAX preload; the SETNZ keeps r's
// upper bits (the test feeds random 32-bit results to show the formula).
// Verified in the function lab (tests/lab/FUN_005fbd60.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t Call5CD0(void* ecx, uint32_t edx) {      // original __fastcall(ECX, EDX): ECX / EDX are the two inputs
    return reinterpret_cast<uint32_t(__fastcall*)(void*, uint32_t)>(h2::resolveCall(0x005FBCD0))(ecx, edx);
}
} // namespace

uint32_t __fastcall FUN_005fbd60(void* self, uint32_t entryEax) {
    void* o = h2::rdp(self, 4);
    if (!o) return entryEax & 0xFFFFFF00u;
    h2::callThis<uint32_t>(0x005FBC40, o);
    const uint32_t r = Call5CD0(h2::rdp(self, 4), 1u);
    return (r & 0xFFFFFF00u) | (r != 0u ? 1u : 0u);
}

} // namespace h2::impl

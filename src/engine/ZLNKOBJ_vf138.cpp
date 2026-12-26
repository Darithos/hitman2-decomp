// ZLNKOBJ vtable slot 138 -- 0x0047EBE0 -- "does the current record's object NOT match this name?": true when the string matcher 0x005B2020 returns 0.
//
//   uint32_t __thiscall ZLNKOBJ_vf138(ZLNKOBJ* this, const char* name, uint32_t unused);   // RET 8 (the second argument is not used); callers read AL only
//
// rec = this->+0x1C;  if (!(byte at rec+4 & 1)) goto no;
// obj = dword at rec+0x14;  if (obj + 0x4C == 0) goto no;                                // i.e. obj == 0xFFFFFFB4 (a 32-bit wrap), NOT obj == 0
// r = 0x005B2020(ECX = obj+0x4C, EDX = name);                                             // register convention, plain RET; r is used in full (NEG)
// yes/no result: AL = (r == 0) ? 1 : 0.
//
// EAX AT THE RET (every path writes all of EAX, never the caller's):
//   flag bit clear:           `xor al,al` on EAX = rec                    -> rec & 0xFFFFFF00
//   obj + 0x4C == 0:          `xor al,al` on EAX = obj (0xFFFFFFB4)       -> 0xFFFFFF00
//   otherwise:                `neg eax; sbb al,al; inc al` on EAX = r     -> ((0 - r) & 0xFFFFFF00) | (r == 0 ? 1 : 0)
// The upper 24 bits are junk the caller ignores, but they are reproduced exactly (the lab compares the full EAX).
// Verified in the function lab (tests/lab/ZLNKOBJ_vf138.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf138(void* self, void* /*edx*/, uint32_t name, uint32_t /*unused*/) {
    const uint32_t rec = rd<uint32_t>(self, 0x1C);
    if ((rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(rec)), 0x04) & 1) == 0) return rec & 0xFFFFFF00u;
    const uint32_t obj = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(rec)), 0x14);
    const uint32_t target = obj + 0x4Cu;
    if (target == 0) return obj & 0xFFFFFF00u;
    const uint32_t r = reinterpret_cast<uint32_t(__fastcall*)(uint32_t, uint32_t)>(h2::resolveCall(0x005B2020))(target, name);
    return ((0u - r) & 0xFFFFFF00u) | (r == 0 ? 1u : 0u);
}

} // namespace h2::impl

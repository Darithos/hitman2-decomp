// FUN_005c9f10 -- 0x005C9F10 -- zanimfile: find a chunk by its key in a packed chunk list.
//
//   uint32_t __thiscall FUN_005c9f10(void* this, uint32_t key);   // RET 4; ECX read (this)
//
//   flags = [this+4]. If flags >= 0 (sign bit clear): return 0. Else the first chunk is at this+0x10, or at this+0x14+[this+0x10]*4 when flags has bit 0x40000000.
//   Walks [this+0xC] chunks (count, signed: <= 0 returns 0): a chunk whose dword 0 equals key is returned (its address); the next chunk is chunk + ([chunk+4] & 0x3FFFFFFF) bytes.
//   Returns the chunk address or 0. EAX is fully written on every path (XOR EAX,EAX / the chunk pointer).
// Dead code in the original (cov_waiver): the `xor ecx,ecx` at +0x29 (the second `test edx,edx ; jns` at +0x20 always sees edx negative);
// the `jz` at +0x1E (start pointer == 0) needs a 32-bit wraparound of this+idx*4+0x14 and is taken only by that wrap (it is executed, never taken).
// Verified in the function lab (tests/lab/FUN_005c9f10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005c9f10(void* self, void* /*edx*/, uint32_t key) {
    const int32_t flags = h2::rd<int32_t>(self, 0x4);
    if (flags >= 0) return 0u;
    uint32_t p;
    if (flags & 0x40000000) p = (uint32_t)(uintptr_t)self + h2::rd<uint32_t>(self, 0x10) * 4u + 0x14u;
    else                    p = (uint32_t)(uintptr_t)self + 0x10u;
    if (p == 0) return 0u;
    int32_t count = h2::rd<int32_t>(self, 0xC);
    if (count <= 0) return 0u;
    do {
        if (h2::rd<uint32_t>((void*)(uintptr_t)p, 0) == key) return p;
        p += h2::rd<uint32_t>((void*)(uintptr_t)p, 4) & 0x3FFFFFFFu;
        --count;
    } while (count > 0);
    return 0u;
}

} // namespace h2::impl

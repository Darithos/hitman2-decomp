// ZTTFONT vtable slot 152 -- 0x004C3CF0 -- look up a glyph record: binary search of a table by the key rol16(a) ^ b; returns the dword at +4 of the found record, or 0.
//
//   uint32_t __thiscall ZTTFONT_vf152(ZTTFONT* this, uint32_t a, uint32_t b);     // RET 8; EAX = the record's second dword, or 0 when not found
//
// 1. t = 0x004C3ED0(a, 0x10)                        (__fastcall-style: ECX = a, EDX = 0x10, plain RET; `rol ecx,cl` with the count masked to 5 bits = rotate left by 16)
// 2. key = t ^ b                                    (stored into the original's first argument slot, whose ADDRESS is passed as the key pointer: a 4-byte local here)
// 3. rec = 0x005A277A(&key, *(this+0xA4), *(*(this+0x9C) + 0x10), 8, 0x004C43A0)     (__cdecl bsearch(key, base, count, size, compare); the caller pops 0x14 bytes)
//    base = *(this+0xA4) and the count = *(*(this+0x9C)+0x10) are read AFTER step 1; the compare function compares the first dword of key and element
// 4. return rec ? *(uint32_t*)(rec + 4) : 0         (both paths write the full EAX: `mov eax,[eax+4]` / `xor eax,eax`)
// Verified in the function lab (tests/lab/ZTTFONT_vf152.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTTFONT_vf152(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    typedef uint32_t(__fastcall * RolFn)(uint32_t, uint32_t);
    const uint32_t t = reinterpret_cast<RolFn>(h2::resolveCall(0x004C3ED0))(a, 0x10u);
    uint32_t key = t ^ b;                                              // the original's arg slot: 4 bytes, the compare function reads only the first dword
    const uint32_t base = rd<uint32_t>(self, 0xA4);
    const uint32_t count = rd<uint32_t>(rdp(self, 0x9C), 0x10);
    const uint32_t rec = h2::callCdecl<uint32_t>(0x005A277A, &key, base, count, 8u, 0x004C43A0u);
    if (rec == 0) return 0u;
    return rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(rec)), 4);
}

} // namespace h2::impl

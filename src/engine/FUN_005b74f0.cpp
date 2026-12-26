// FUN_005b74f0 -- 0x005B74F0 -- iozip.cpp (module guess, census r1225; referenced only from data: a slot of the table at 0x0065F4B8, dword 0x0065F4D4;
// no direct caller): reads `size` bytes at `offset` of a named entry: e = 0x005B7580(this, name) (the entry lookup, __thiscall RET 4: its own bytes; ECX
// is this, handed on unchanged); no entry: -1. Else the entry's header h: [e+4] < 0 ? ([e+4] & 0x40000000 ? e + 0x14 + 4*[e+0x10] : e + 0x10) : 0;
// data = (([h+4] & 0xC0000000) != 0) ? h + [h+8] : h + 8; copy size bytes from data + offset to dst (rep movsd + rep movsb, forward); return size.
//
//   uint32_t __thiscall FUN_005b74f0(void* this, uint32_t name, void* dst, uint32_t size, uint32_t offset);   // RET 0x10
//   Convention: this function never touches ECX before the call, and the callee 0x005B7580 reads ECX first (`mov ebx,ecx`): ECX is an input
//   (thiscall); four stack arguments popped by `RET 0x10` (both exits).
//
// EAX AT THE RET: -1 (`or eax,-1`) when the lookup fails, else size (`mov eax,[esp+0xC]`, kept through the copy). All 32 bits.
// The [e+4] >= 0 path sets h = 0 and the original then reads [0+4] (page 0): it faults in the original; not driven (cov_waiver +0x31..+0x32, rule (be)).
// The copy is __movsd / __movsb (rep movsd / rep movsb), the original's forward order (an overlapping source / destination behaves the same).
// Size 131 (0x005B74F0..0x005B7572). Verified in the function lab (tests/lab/FUN_005b74f0.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b74f0(void* self, void* /*edx*/, uint32_t name, void* dst, uint32_t size, uint32_t offset) {
    uint8_t* e = (uint8_t*)(uintptr_t)h2::callThis<uint32_t>(0x005B7580, self, name);
    if (!e) return 0xFFFFFFFFu;
    const int32_t f = h2::rd<int32_t>(e, 4);
    uint8_t* h;
    if (f < 0) h = (f & 0x40000000) ? e + h2::rd<uint32_t>(e, 0x10) * 4u + 0x14 : e + 0x10;
    else h = nullptr;
    const uint32_t k = h2::rd<uint32_t>(h, 4) & 0xC0000000u;
    uint8_t* data = (k == 0x40000000u || k == 0x80000000u || k == 0xC0000000u) ? h + h2::rd<uint32_t>(h, 8) : h + 8;
    uint8_t* src = data + offset;
    __movsd((unsigned long*)dst, (const unsigned long*)src, size >> 2);
    __movsb((unsigned char*)dst + (size & ~3u), src + (size & ~3u), size & 3u);
    return size;
}

} // namespace h2::impl

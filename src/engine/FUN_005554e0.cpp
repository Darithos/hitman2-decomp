// FUN_005554e0 -- 0x005554E0 -- saveinv.cpp: write five counted record arrays of the saved inventory to a write stream (count+1 first, then the records).
//
//   uint32_t __thiscall FUN_005554e0(void* this, void* stream);     // RET 4; EAX = 0 when any write failed, else (last write result & 0xFFFFFF00) | 1
//
//   0x005529D0(stream)                         __thiscall, RET 0: reset the stream (two dword stores)
//   W(p, n) = 0x00552940(stream, p, n)         __thiscall, RET 8: copy n bytes into the stream buffer, returns 1 (fits) or 0 (more than 0x4800 bytes); only that value is tested here
//   for each (cnt, arr, size) in { (+4, +8, 0xB1), (+0x10, +0x14, 0x84), (+0x1C, +0x20, 0x84), (+0x28, +0x2C, 0xBC), (+0x34, +0x38, 0x88) }:
//       n = [this+cnt] + 1;   if (!W(&n, 4)) fail;   if (!W([this+arr], n * size)) fail;       // [this+arr] is read after the first write
//   success: EAX = `mov al,1` over the last W result; failure: `xor al,al` over a W result that was 0 -> EAX = 0.
//
// `n` lives in the function's own ARGUMENT slot in the original (it writes the incremented count into [esp+0x14]/[esp+0x10], which is its stream-argument slot, after the stream pointer was loaded into EDI):
// "writes own arg slot" (callee-pop RET 4, the plain stub leaves the caller's slot in place); here it is a local whose address goes to the first write of each pair (the lab logs the 4 bytes behind it).
// The callee 0x00552940 returns exactly 1 on success (`mov eax,1`) or 0 (`xor eax,eax`); the C++ keeps the last result like the original. Direct callees only.
// Verified in the function lab (tests/lab/FUN_005554e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005554e0(void* self, void* /*edx*/, void* stream) {
    uint32_t n = 0;                                            // the original's own argument slot
    uint32_t last = 0;
    h2::callThis<uint32_t>(0x005529D0, stream);
    auto W = [&](uint32_t p, uint32_t size) -> bool {
        last = h2::callThis<uint32_t>(0x00552940, stream, p, size);
        return last != 0;
    };
    auto slot = [&]() -> uint32_t { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&n)); };
    struct Part { uint32_t cnt, arr, size; };
    static const Part parts[5] = {{0x04, 0x08, 0xB1}, {0x10, 0x14, 0x84}, {0x1C, 0x20, 0x84}, {0x28, 0x2C, 0xBC}, {0x34, 0x38, 0x88}};
    for (const Part& pt : parts) {
        n = h2::rd<uint32_t>(self, pt.cnt) + 1u;
        if (!W(slot(), 4)) return last;
        const uint32_t arr = h2::rd<uint32_t>(self, pt.arr);
        if (!W(arr, n * pt.size)) return last;
    }
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

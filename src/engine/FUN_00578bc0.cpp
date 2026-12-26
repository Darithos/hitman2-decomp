// FUN_00578bc0 -- 0x00578BC0 -- tracklnk_hm2_if.cpp: the sift-up step of a binary heap of pointers (std::push_heap inner loop). `begin` = ECX = first element of an array of pointers to int-keyed records,
// `end` = EDX = one past the last element: the element just appended is the pointer [end-4]. It moves every ancestor whose key (first dword of the record, SIGNED compare) is smaller up one level
// and finally stores the appended pointer into the hole.
//
//   uint32_t __fastcall FUN_00578bc0(void* begin /*ECX*/, void* end /*EDX*/, uint32_t unused);   // true register convention (ECX, EDX inputs) + one stack argument the callee ignores, RET 4
//   convention read from the only caller (0x0057464B: `mov edx,[esi+4] ; xor ecx,ecx ; mov cl,[esi+0xC] ; push ecx ; mov ecx,[esi] ; call 0x00578BC0`).
//   EAX AT THE RET: the last parent index the loop computed (`(i-1) - ((i-1)>>31)) >> 1` of the last child index i, a signed halving that rounds toward zero); the original never sets EAX otherwise, the
//   caller does not read it, but it is reproduced in full anyway. EDX / EBX are scratch in the original (EBX saved); not reproduced (callers get them clobbered either way).
//
// pad 0x00578BDA(6 bytes, `lea ebx,[ebx]` alignment filler before the loop head, executed once on entry to the loop): not reproduced by this C++ version.
// No globals, no calls. Verified in tests/lab/FUN_00578bc0.cpp.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00578bc0(void* begin, void* end, uint32_t /*unused stack argument, popped by RET 4*/) {
    const uintptr_t b = reinterpret_cast<uintptr_t>(begin);
    const uintptr_t e = reinterpret_cast<uintptr_t>(end);
    const uint32_t value = h2::rd<uint32_t>(end, static_cast<uintptr_t>(0) - 4);          // the appended element: [end - 4]
    int32_t hole = ((int32_t)(e - b) >> 2) - 1;                                              // sub edx,ecx ; sar edx,2 ; dec edx
    int32_t t = hole - 1;
    int32_t parent = (t - (t >> 31)) >> 1;                                                   // cdq ; sub eax,edx ; sar eax,1
    if (hole > 0) {
        do {
            const uint32_t cand = h2::rd<uint32_t>(reinterpret_cast<const void*>(b), (uintptr_t)parent * 4);
            const int32_t key = h2::rd<int32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(cand)), 0);
            const int32_t mine = h2::rd<int32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(value)), 0);
            if (key >= mine) break;
            h2::wr<uint32_t>(reinterpret_cast<void*>(b), (uintptr_t)hole * 4, cand);
            hole = parent;
            t = parent - 1;
            parent = (t - (t >> 31)) >> 1;
        } while (hole > 0);
    }
    h2::wr<uint32_t>(reinterpret_cast<void*>(b), (uintptr_t)hole * 4, value);
    return (uint32_t)parent;
}

} // namespace h2::impl

// FUN_005c84e0 -- 0x005C84E0 -- quadtree.cpp: pop the smallest element of a 1-based binary min-heap of 9-byte records (float key at +0): the root is saved, the LAST element (index n) moves to the
// root, the heap is re-ordered by 0x005C8430, and the saved root is stored into the caller's output record.
//
//   uint32_t __fastcall FUN_005c84e0(void* heap /*ECX*/, uint32_t n /*EDX*/, void* out /*stack*/);        // true register convention: ECX = heap base AND EDX = element count are inputs; one stack
//                                                                                                       // argument, RET 4; callers push `out`, load ECX / EDX
//   rec[i] = heap + 9*i (record i = dword, dword, byte) ;   (the heap is addressed 1-based from heap-9: rec[1] is the root at heap+0)
//   saved = *(record*) heap ;                                       // dword [0], dword [4], byte [8] kept in ESI, EDI and a stack slot
//   *(record*) heap = *(record*)(heap + 9*n - 9) ;                  // `lea eax,[ecx+edx*8] ; lea eax,[edx+eax-9]`: copy the element n to the root
//   0x005C8430(heap - 9, n - 1, 1) ;                                // __thiscall-like: ECX = base, EDX = n - 1 (inputs), ONE stack argument (RET 4), result dead: sift the new root down
//   *(record*) out = saved ;  return out ;                          // EAX = out (`mov eax,[esp+0x20]` after the call), the callee's EAX is overwritten
// The order of the first copy is dword 0, dword 4, byte 8 (aliasing when n == 1 is the same as in the original). Nothing is re-read from the heap after the call.
// Verified in the function lab (tests/lab/FUN_005c84e0.cpp; 0x005C8430 is mocked: it reads EDX, so the mock logs both registers). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005c84e0(void* heap, uint32_t n, void* out) {
    const uint32_t d0 = h2::rd<uint32_t>(heap, 0);
    const uint32_t d1 = h2::rd<uint32_t>(heap, 4);
    const uint8_t b = h2::rd<uint8_t>(heap, 8);
    const uint8_t* const src = static_cast<const uint8_t*>(heap) + n * 9u - 9u;
    h2::wr<uint32_t>(heap, 0, h2::rd<uint32_t>(src, 0));
    h2::wr<uint32_t>(heap, 4, h2::rd<uint32_t>(src, 4));
    const uint8_t sb = h2::rd<uint8_t>(src, 8);
    h2::wr<uint8_t>(heap, 8, sb);
    reinterpret_cast<uint32_t(__fastcall*)(void*, uint32_t, uint32_t)>(h2::resolveCall(0x005C8430))(static_cast<uint8_t*>(heap) - 9, n - 1u, 1u);
    h2::wr<uint32_t>(out, 0, d0);
    h2::wr<uint32_t>(out, 4, d1);
    h2::wr<uint8_t>(out, 8, b);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
}

} // namespace h2::impl

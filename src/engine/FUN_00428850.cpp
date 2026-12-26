// FUN_00428850 -- 0x00428850 -- geombuffer.cpp: remove the range [lo, hi] of type `kind` from a chain of pair blocks (the counterpart of FUN_004286a0's insert).
//
//   uint32_t __thiscall FUN_00428850(void* this, uint32_t head, uint32_t lo, uint32_t hi, uint32_t kind);   // RET 0x10
//   EAX: 0 when head == 0; FUN_004286a0's result on the split path; else head (or, when the last block of the chain became empty and it was the head, the new head:
//        head's link or 0; that value lives in the original's own argument slot).
//
// Block layout (see FUN_004286a0): +0..+7 one counter byte per type, +8 used dword count n, +9 capacity, +0xC n dwords: when n is odd the first is the link to the
// next block, then (a, b) pairs, a = start | type, b = end | type.
//   P = lo | kind, Q = hi | kind; for each block (prev = previous block), for each pair with (a & 7) == kind and a <= P and Q <= b:
//     a == P, Q == b  -> exact: counter[kind] -= 1, n -= 2; pair not last: memmove (0x005A1EF0, cdecl) the rest down over it, return head;
//                        last: n >= 2: return head; else unlink: prev ? prev->[0xC] : head = (n == 1 ? the block's link : 0), and free the block
//                        (0x005B06D0 = ZOffsetAlloc::Free on this->[0]: __thiscall (block - this->[4], (capacity*4 + 0x1B) & ~0xF), RET 8), return head
//     a == P, Q <  b  -> a = Q + 0x70 (cut the front), return head
//     a <  P, Q == b  -> b = P - 0x70 (cut the back), return head
//     a <  P, Q <  b  -> b = P - 0x70, return FUN_004286a0(this, head, (Q & ~7) + 0x70, b & ~7, kind, 8) (__thiscall RET 0x14: the tail part re-inserted; it writes all of EAX)
//   no pair matched in the last block: the null handler [0x006A8C88] is called (`call eax`, EAX = the handler) or, when it is 0, INT3; then return head.
//
// The original keeps the block pointer and the block end in its own argument slots (lo / hi, [esp+0x20] / [esp+0x24]) and the new head in the head slot:
// writes own arg slot (RET 0x10, callee-pop). The handler is entered through a naked thunk with EAX = the handler pointer as in the original (ECX / EDX junk not reproduced).
// cov_waiver +0x8C..+0x8D and +0x9E..+0xAB: unreachable: `cmp edi,eax ; ja` at 0x004288CA lets only Q <= b through, so the je / jb pairs at 0x004288D4 / 0x004288D6
// and 0x004288E2 / 0x004288E8 always branch: `cmp ecx,ebp` at 0x004288DC and the in-loop null-handler block 0x004288EE..0x004288FB (with its INT3) never run.
// cov_waiver +0x1D5: the INT3 of the after-loop null-handler hook (0x00428A25), not driven (the handler global is always non-null in the test).
// Verified in the function lab (tests/lab/FUN_00428850.cpp). Not hooked into the game.
#include <cstdint>
#include <intrin.h>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t Ld(uint32_t a) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), 0); }
inline uint8_t Ld8(uint32_t a) { return h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), 0); }
inline void St(uint32_t a, uint32_t v) { h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(a)), 0, v); }
inline void St8(uint32_t a, uint8_t v) { h2::wr<uint8_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(a)), 0, v); }
// mov eax,h ; call eax   (the null handler: no arguments, entered with EAX = its own address as the original's `call eax`)
__declspec(naked) void __stdcall FUN_00428850_CallHandler(uint32_t /*h*/) {
    __asm {
        mov  eax, [esp + 4]
        call eax
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_00428850(void* self, void* /*edx*/, uint32_t head, uint32_t lo, uint32_t hi, uint32_t kind) {
    if (head == 0) return 0u;
    const uint32_t P = lo | kind;
    const uint32_t Q = hi | kind;
    uint32_t prev = 0;
    uint32_t blk = head;
    for (;;) {
        const uint8_t n = Ld8(blk + 8);
        const uint32_t end = blk + 0xC + static_cast<uint32_t>(n) * 4;
        uint32_t p = blk + 0xC;
        uint32_t next = 0;
        if (n & 1u) { next = Ld(p); p += 4; }
        while (p != end) {
            const uint32_t a = Ld(p);
            const uint32_t b = Ld(p + 4);
            p += 8;
            if ((a & 7u) != kind || a > P || Q > b) continue;
            if (a == P) {
                if (Q != b) {                                            // cut the front
                    St(p - 8, Q + 0x70u);
                    return head;
                }
                St8(blk + kind, static_cast<uint8_t>(Ld8(blk + kind) - 1));   // exact match: remove the pair
                const uint8_t nn = static_cast<uint8_t>(Ld8(blk + 8) - 2);
                St8(blk + 8, nn);
                if (p != end) {
                    h2::callCdecl<uint32_t>(0x005A1EF0, p - 8, p, end - p);
                    return head;
                }
                if (nn >= 2) return head;
                const uint32_t v = (nn == 1) ? Ld(blk + 0xC) : 0u;
                if (prev != 0) St(prev + 0xC, v);
                else head = v;
                const uint32_t size = (static_cast<uint32_t>(Ld8(blk + 9)) * 4 + 0x1Bu) & 0xFFFFFFF0u;
                const uint32_t base = h2::rd<uint32_t>(self, 4);
                h2::callThis<uint32_t>(0x005B06D0, h2::rdp(self, 0), blk - base, size);
                return head;
            }
            St(p - 4, P - 0x70u);                                        // cut the back
            if (Q == b) return head;
            return h2::callThis<uint32_t>(0x004286A0, self, head, (Q & 0xFFFFFFF8u) + 0x70u, b & 0xFFFFFFF8u, kind, 8u);
        }
        if (next == 0) {
            const uint32_t h = h2::g<uint32_t>(0x006A8C88);
            if (h != 0) FUN_00428850_CallHandler(h);
            else __debugbreak();
            return head;
        }
        prev = blk;
        blk = next;
    }
}

} // namespace h2::impl

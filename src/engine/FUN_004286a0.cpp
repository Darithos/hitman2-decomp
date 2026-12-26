// FUN_004286a0 -- 0x004286A0 (geombuffer.cpp) -- add the pair (P = a2 | a4, Q = a3 | a4) to a chain of small pair blocks, unless an
// existing pair of the same type and key already matches one half (then that half is updated in place).
//
//   uint32_t __thiscall FUN_004286a0(void* this, uint8_t* head, uint8_t* a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x14
//   EAX = head, or the newly allocated block when a block had to be allocated.
//
// Block layout: +0x00..+0x07 one counter byte per type (0..7), +0x08 used dword count n (byte), +0x09 capacity (byte), +0x0C n dwords:
// when n is odd the first one is the link to the next block, the rest are (key|type, value) pairs.
//   1. key = *(a2+0x50). If head and head.n > 1: walk the chain (head, then the links); for each pair (c, s) with (c & 7) == a4 and
//      *((c & ~7)+0x50) == key: if c == Q + 0x70 then c = P, return head; else if s == P - 0x70 then s = Q, return head.
//   2. Find a block with capacity - n >= 2: head itself, else along the links while n is odd. If none (or no head):
//      r = this->[0]->0x005B07F0((sz*4 + 0x18) & ~0xF, 1) (sz = (a5 + 7) & ~7; __thiscall, RET 8), block = this[+4] + r,
//      counters 0..7 = 0, capacity = (uint8_t)sz, n = head ? 1 (link = head) : 0.
//   3. Append P, Q at +0x0C + 4n, n += 2, counter[P & 7] += 1.
// The original writes its own argument slots (a2, a3, a4, a5) as scratch: writes own arg slot (callee-pop, RET 0x14).
// The callee 0x005B07F0's EAX does not reach this function's EAX (EAX = head or block).
//
// Verified in the function lab (tests/lab/FUN_004286a0.cpp), full EAX compared.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004286a0(void* self, void* /*edx*/, uint8_t* head, uint8_t* a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    const uint32_t sz = (a5 + 7u) & 0xFFFFFFF8u;
    const uint32_t key = h2::rd<uint32_t>(a2, 0x50);
    const uint32_t P = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a2)) | a4;
    const uint32_t Q = a3 | a4;

    if (head && h2::rd<uint8_t>(head, 8) > 1) {
        uint8_t* node = head;
        do {
            const uint32_t n = h2::rd<uint8_t>(node, 8);
            uint8_t* end = node + n * 4u + 0xC;
            uint8_t* p = node + 0xC;
            uint8_t* next = nullptr;
            if (h2::rd<uint8_t>(node, 8) & 1) {
                next = static_cast<uint8_t*>(h2::rdp(p, 0));
                p += 4;
            }
            while (p != end) {
                const uint32_t c = h2::rd<uint32_t>(p, 0);
                const uint32_t s = h2::rd<uint32_t>(p, 4);
                p += 8;
                if ((c & 7u) == a4 && h2::rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(c & 0xFFFFFFF8u)), 0x50) == key) {
                    if (Q + 0x70u == c) {
                        h2::wr<uint32_t>(p - 8, 0, P);
                        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(head));
                    }
                    if (P - 0x70u == s) {
                        h2::wr<uint32_t>(p - 4, 0, Q);
                        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(head));
                    }
                }
            }
            node = next;
        } while (node);
    }

    uint32_t ret = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(head));
    uint8_t* ins = nullptr;
    if (head) {
        for (uint8_t* c = head; c; c = static_cast<uint8_t*>(h2::rdp(c, 0xC))) {
            const uint8_t n = h2::rd<uint8_t>(c, 8);
            if (static_cast<int>(h2::rd<uint8_t>(c, 9)) - static_cast<int>(n) >= 2) {
                ins = c;
                break;
            }
            if (!(n & 1)) break;
        }
    }
    if (!ins) {
        const uint32_t r = h2::callThis<uint32_t>(0x005B07F0, h2::rdp(self, 0), (sz * 4u + 0x18u) & 0xFFFFFFF0u, 1u);
        uint8_t* blk = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(h2::rd<uint32_t>(self, 4) + r));
        h2::wr<uint8_t>(blk, 9, static_cast<uint8_t>(sz));
        h2::wr<uint32_t>(blk, 0, 0u);
        h2::wr<uint32_t>(blk, 4, 0u);
        if (head) {
            h2::wr<uint8_t>(blk, 8, 1);
            h2::wr<uint32_t>(blk, 0xC, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(head)));
        } else {
            h2::wr<uint8_t>(blk, 8, 0);
        }
        ins = blk;
        ret = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(blk));
    }
    const uint32_t n = h2::rd<uint8_t>(ins, 8);
    h2::wr<uint32_t>(ins, 0xC + n * 4u, P);
    h2::wr<uint32_t>(ins, 0x10 + n * 4u, Q);
    h2::wr<uint8_t>(ins, 8, static_cast<uint8_t>(h2::rd<uint8_t>(ins, 8) + 2));
    h2::wr<uint8_t>(ins, P & 7u, static_cast<uint8_t>(h2::rd<uint8_t>(ins, P & 7u) + 1));
    return ret;
}

} // namespace h2::impl

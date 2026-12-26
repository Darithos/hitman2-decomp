// FUN_005b9100 -- 0x005B9100 -- iozip.cpp: indexed lookup in a lazily rebuilt pointer table of a linked list (nodes chained through [node+8], list head at this+0x18); returns field +0x10 of
// the node at index `idx`, or 0. Twin of FUN_005b9010 (same code, returns field +0xC).
//
//   uint32_t __thiscall FUN_005b9100(void* this, int32_t idx);     // RET 4; EAX = node[0x10] / 0, a full dword on every path
//
//   if (idx >= this[0x10]) {                                        // signed compare: the cached table (this[0x14], this[0x10] entries) is too small
//       free(this[0x14]) if non-null;                               // operator_delete inlined: allocator = [[0x006643CC]]; non-null: alloc->vf3(p) (call [vtable+0xC], one argument, RET 4); null: CRT free 0x005A0D12(p) (cdecl)
//       this[0x10] = this->vf11();                                  // `call [vtable+0x2C]`, no arguments: the number of nodes
//       this[0x14] = operator_new(this[0x10] * 4);                  // alloc->vf1(n) (`call [vtable+4]`, one argument, RET 4) or CRT malloc 0x005A0D7B(n & 0x1FFFFFFF)
//       fill this[0x14][k] with the nodes of the list (head this[0x18], next node[8]);
//       if (idx >= this[0x10]) return 0;                            // signed compare again
//   }
//   node = this[0x14][idx];  return node ? node[0x10] : 0;
//
// Convention from the asm: ECX read first (`mov esi,ecx`), one stack argument, `ret 4`. Receivers: slot 11 (own `this`, pushes nothing: the pop count must be 0 for the original to balance;
// `receiver unknown slot 11`), allocator slots 1 / 3 (class unknown, one popped argument each, the original does not rebalance). The 3-byte filler `lea ecx,[ecx]` at 0x005B916D (inside the
// size) is not reproduced: pad 005B916D(3 bytes, skipped). Globals: 0x006A8C58 read (pointer fixture in the test). Verified in the function lab (tests/lab/FUN_005b9100.cpp). Not hooked.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* FUN_005b9100_P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall FUN_005b9100(void* self, void* /*edx*/, int32_t idx) {
    uint32_t table = h2::rd<uint32_t>(self, 0x14);
    if (idx >= h2::rd<int32_t>(self, 0x10)) {
        if (table != 0u) {
            void* const a = h2::gp(h2::g<uint32_t>(0x006643CC));
            if (a != nullptr) h2::vcall<uint32_t>(a, 3, table);
            else h2::callCdecl<uint32_t>(0x005A0D12, table);
        }
        const uint32_t n = h2::vcall<uint32_t>(self, 11);
        h2::wr<uint32_t>(self, 0x10, n);
        uint32_t buf;
        {
            void* const a = h2::gp(h2::g<uint32_t>(0x006643CC));
            if (a != nullptr) buf = h2::vcall<uint32_t>(a, 1, n << 2);
            else buf = h2::callCdecl<uint32_t>(0x005A0D7B, (n << 2) & 0x1FFFFFFFu);
        }
        h2::wr<uint32_t>(self, 0x14, buf);
        uint32_t node = h2::rd<uint32_t>(self, 0x18);
        if (node != 0u) {
            uint32_t off = 0u;
            do {
                const uint32_t t = h2::rd<uint32_t>(self, 0x14);
                h2::wr<uint32_t>(FUN_005b9100_P(t), off, node);
                node = h2::rd<uint32_t>(FUN_005b9100_P(node), 8);
                off += 4u;
            } while (node != 0u);
        }
        if (idx >= h2::rd<int32_t>(self, 0x10)) return 0u;
        table = h2::rd<uint32_t>(self, 0x14);
    }
    const uint32_t node = h2::rd<uint32_t>(FUN_005b9100_P(table), static_cast<uint32_t>(idx) * 4u);
    if (node == 0u) return 0u;
    return h2::rd<uint32_t>(FUN_005b9100_P(node), 0x10);
}

} // namespace h2::impl

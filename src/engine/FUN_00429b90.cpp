// FUN_00429b90 -- 0x00429B90 -- geombuffer.cpp: append `n` dwords from a source array to chunk `idx` of a chain of 16-byte nodes (each node holds 3 payload dwords and a next pointer), growing the chain from an allocator.
//
//   uint32_t __fastcall FUN_00429b90(void* self /*ECX*/, void* /*edx*/, uint32_t idx, const uint32_t* src, uint32_t n);   // __thiscall(idx, src, n), RET 12; EDX is not read (overwritten at entry)
//
//   table = *(uint32_t*)(self + 0x1D)  (an UNALIGNED dword read);  node = table[idx];
//   alloc() = 0x005C1BA0 with ECX = self + 4  (__thiscall, no stack argument, plain RET: returns a node pointer or 0);  a fresh node is zeroed (4 dwords).
//   node == 0 : p = alloc(); 0 -> return 0;  table[idx] = p; zero p; node = p.
//   else      : walk node->next (+0xC) to the last node; if node[+8] != 0 (full): p = alloc(); node->next = p (stored BEFORE the null test); 0 -> return 0; zero p; node = p.
//   u = (node[+4] != 0) ? 2 : (node[+0] != 0) ? 1 : 0;   (the number of payload slots already in use, as the original derives it)
//   n == 0 -> return 0.   Copy loop (from the END of src towards the start): while n and u < 3: node[u++] = src[n-1]; n--.   n == 0 -> return the original n.
//   otherwise (node full): p = alloc(); node->next = p; 0 -> return (original n) - (remaining n); else zero p, node = p, u = 0 and continue.
//
// Written as C++ (loops). EAX = the return value on every path (fully written). The callee 0x005C1BA0 reads ECX first and always writes EAX; EDX is read by it only after being written (verified by the lab's
// EDX-live audit). receiver: direct callee, no vtable.
// Verified in the function lab (tests/lab/FUN_00429b90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00429b90(void* self, void* /*edx*/, uint32_t idx, const uint32_t* src, uint32_t n) {
    uint8_t* const base = static_cast<uint8_t*>(self);
    const uint32_t table = h2::rd<uint32_t>(self, 0x1D);
    const uintptr_t slot = static_cast<uintptr_t>(table) + 4u * idx;
    uint8_t* node = static_cast<uint8_t*>(h2::rdp(reinterpret_cast<void*>(slot), 0));
    if (node == nullptr) {
        uint8_t* p = h2::callThis<uint8_t*>(0x005C1BA0, base + 4);
        if (p == nullptr) return 0u;
        h2::wr<uint32_t>(reinterpret_cast<void*>(slot), 0, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)));
        for (unsigned k = 0; k < 16; k += 4) h2::wr<uint32_t>(p, k, 0u);
        node = p;
    } else {
        for (;;) {
            uint8_t* nx = static_cast<uint8_t*>(h2::rdp(node, 0xC));
            if (nx == nullptr) break;
            node = nx;
        }
        if (h2::rd<uint32_t>(node, 8) != 0u) {
            uint8_t* p = h2::callThis<uint8_t*>(0x005C1BA0, base + 4);
            h2::wr<uint32_t>(node, 0xC, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)));
            if (p == nullptr) return 0u;
            for (unsigned k = 0; k < 16; k += 4) h2::wr<uint32_t>(p, k, 0u);
            node = p;
        }
    }
    uint32_t u = 2u;
    if (h2::rd<uint32_t>(node, 4) == 0u) u = (h2::rd<uint32_t>(node, 0) != 0u) ? 1u : 0u;
    if (n == 0u) return 0u;
    uint32_t cnt = n;
    for (;;) {
        if (u < 3u) {
            for (;;) {
                const uint32_t v = h2::rd<uint32_t>(src, 4u * cnt - 4u);
                --cnt;
                h2::wr<uint32_t>(node, 4u * u, v);
                if (cnt == 0u) break;
                ++u;
                if (static_cast<int32_t>(u) >= 3) break;
            }
        }
        if (cnt == 0u) return n;
        uint8_t* p = h2::callThis<uint8_t*>(0x005C1BA0, base + 4);
        h2::wr<uint32_t>(node, 0xC, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)));
        if (p == nullptr) return n - cnt;
        for (unsigned k = 0; k < 16; k += 4) h2::wr<uint32_t>(p, k, 0u);
        node = p;
        u = 0u;
    }
}

} // namespace h2::impl

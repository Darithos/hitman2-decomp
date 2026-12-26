// FUN_00429c90 -- 0x00429C90 -- geombuffer.cpp: find (and optionally remove) a key in a hash-bucket chain of 3-entry nodes.
//
//   uint32_t __thiscall FUN_00429c90(void* this, uint32_t bucket, uint32_t key, uint32_t remove /*only the low byte is read*/);   // RET 12
//   returns 1 when the key was not found (bucket empty or chain exhausted), 0 when it was found (`xor eax,eax`; EAX is fully written on every path).
//
//   table = [this+0x1D] (a packed field, odd offset); slot = table + bucket*4; node = *slot; prev = 0;
//   node layout: dword e[3] (the entries), dword next at +0xC.
//   while (node) { if e[0]==key i=0; else if e[1]==key i=1; else if e[2]==key i=2; else { prev = node; node = node->next; continue; } found }
//   if the low byte of `remove` is 0: return 0.
//   remove: e[i] = 0, then every following entry of this node and of the following nodes is shifted down by one slot (the next node's entries
//   are copied into the previous node's last slot(s); the walk advances node/prev as it goes, so afterwards `node` is the LAST node of the chain and
//   `prev` its predecessor), the final slot is cleared; when the last node is now all zeros it is unlinked (prev->next = 0, or *slot = 0 when it was
//   the head: `mov [ecx],ebp` with EBP = 0) and handed to 0x005C1C00 (__thiscall, ECX = this+4, one stack argument, RET 4: the node free list). Returns 0.
//
// pad 00429CBA(6 bytes, skipped: alignment filler `lea ebx,[ebx]`), 00429D1E(2, skipped: `mov edi,edi`), 00429D2C(4, skipped: `lea esp,[esp]`).
// The `cmp esi,3 ; jge` at 0x00429D20 is never taken (esi is 0, 1 or 2 there) and `jz 0x00429D4E` at 0x00429D1C never either (eax is non-zero there); both are
// written as the straight loop. The call result of 0x005C1C00 is not used (EAX is overwritten by `xor eax,eax`).
// Verified in the function lab (tests/lab/FUN_00429c90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t Ld(uint32_t addr) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(addr)), 0); }
inline void St(uint32_t addr, uint32_t v) { h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(addr)), 0, v); }
} // namespace

uint32_t __fastcall FUN_00429c90(void* self, void* /*edx*/, uint32_t bucket, uint32_t key, uint32_t remove) {
    const uint32_t slot = h2::rd<uint32_t>(self, 0x1D) + bucket * 4;
    uint32_t node = Ld(slot);
    uint32_t prev = 0;
    uint32_t idx;
    for (;;) {
        if (node == 0) return 1u;                                    // not found
        if (Ld(node) == key) { idx = 0; break; }
        if (Ld(node + 4) == key) { idx = 1; break; }
        if (Ld(node + 8) == key) { idx = 2; break; }
        prev = node;
        node = Ld(node + 0xC);
    }
    if ((remove & 0xFFu) == 0) return 0u;

    uint32_t dst = node + idx * 4;
    St(dst, 0);
    uint32_t src;
    uint32_t done = 0;                                               // esi: entries of the current node already moved
    if (idx < 2) {
        src = dst + 4;
        done = idx + 1;
    } else {
        src = Ld(node + 0xC);
        if (src != 0) { prev = node; node = src; }
    }
    while (src != 0) {
        for (uint32_t n = 3 - done; n != 0; --n) {                   // shift the remaining entries of this node down one slot
            St(dst, Ld(src));
            dst = src;
            src += 4;
        }
        src = Ld(src);                                               // the node's next pointer
        done = 0;
        if (src == 0) break;
        prev = node;
        node = src;
    }
    St(dst, 0);
    if (Ld(node) == 0 && Ld(node + 4) == 0 && Ld(node + 8) == 0) {   // the last node is empty now: unlink and free it
        if (prev == 0) St(slot, 0);
        else St(prev + 0xC, 0);
        h2::callThis<uint32_t>(0x005C1C00, static_cast<uint8_t*>(self) + 4, node);
    }
    return 0u;
}

} // namespace h2::impl

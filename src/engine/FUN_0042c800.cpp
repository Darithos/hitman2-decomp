// FUN_0042c800 -- 0x0042C800 -- classinfo.h (inline): unlinks a node from the global doubly linked list whose head is 0x006A8C6C and tail 0x006A8C70
// (node: +0x10 = prev, +0x14 = next) and clears the node's two links. Reached by the tail jump of 0x0042C7F0 (`mov ecx,0x006A8C8C ; jmp`, the list's
// static node) and by no other reference in the census.
//
//   uint32_t __thiscall FUN_0042c800(void* node);    // plain RET, no stack argument
//
//   if (node->prev) node->prev->next = node->next; else head = node->next;
//   if (node->next) { node->next->prev = node->prev; node->next = 0; node->prev = 0; return node->next (old); }
//   tail = node->prev; node->next = 0; node->prev = 0; return node->prev (old);
//
// Every link is RE-READ from the node after the first store, as the original does (the first store may alias the node: prev == node).
// EAX: the (re-read) next node, or the (re-read) prev node on the tail path, all 32 bits. EDX = 0 at the RET in the original (a scratch register, not kept).
// Convention from the bytes: ECX read first (`mov eax,[ecx+0x10]`), plain RET, no stack read. Globals written: 0x006A8C6C, 0x006A8C70.
// No call, no SEH frame, no x87. Verified in the function lab (tests/lab/FUN_0042c800.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0042c800(void* node, void* /*edx*/) {
    void* const prev = h2::rdp(node, 0x10);
    if (prev) h2::wr<uint32_t>(prev, 0x14, h2::rd<uint32_t>(node, 0x14));
    else h2::gset<uint32_t>(0x006A8C6C, h2::rd<uint32_t>(node, 0x14));
    void* const next = h2::rdp(node, 0x14);
    if (next) {
        h2::wr<uint32_t>(next, 0x10, h2::rd<uint32_t>(node, 0x10));
        h2::wr<uint32_t>(node, 0x14, 0u);
        h2::wr<uint32_t>(node, 0x10, 0u);
        return (uint32_t)(uintptr_t)next;
    }
    const uint32_t p2 = h2::rd<uint32_t>(node, 0x10);
    h2::gset<uint32_t>(0x006A8C70, p2);
    h2::wr<uint32_t>(node, 0x14, 0u);
    h2::wr<uint32_t>(node, 0x10, 0u);
    return p2;
}

} // namespace h2::impl

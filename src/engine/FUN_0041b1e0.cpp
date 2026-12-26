// FUN_0041b1e0 -- 0x0041B1E0 -- vtable slot 54 of the heap-wrapper classes (0x0063C150 / 0x0063C230): push a node on the singly linked list headed at [this+0x2C]
// (the node's own link is its dword at +4).
//
//   void* __thiscall FUN_0041b1e0(void* this, void* node);             // RET 4; EAX = node (the argument, `mov eax,[esp+4]`)
//
//   old = [this+0x2C];  [node+4] = old;  [this+0x2C] = node;  return node;
// The two stores keep their order (the node may alias the object). Convention: vtable-only (ECX = this).
// Verified in the function lab (tests/lab/FUN_0041b1e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall FUN_0041b1e0(void* self, void* /*edx*/, void* node) {
    const uint32_t old = rd<uint32_t>(self, 0x2C);
    wr<uint32_t>(node, 0x4, old);
    wr<uint32_t>(self, 0x2C, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(node)));
    return node;
}

} // namespace h2::impl

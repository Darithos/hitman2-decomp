// ZWINOBJSPRITEHOLDER vtable slot 27 -- 0x0041BB80 -- (re)insert a node into the sorted, doubly linked list headed at this+0xA04: store the new sort key in the node, find
// the first list node that sorts after it, unlink the node (0x0041BCB0) and link it in before that position (0x0041BC20).
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf027(ZWINOBJSPRITEHOLDER* this, void* node, int32_t key);     // RET 8; EAX = the result of the 0x0041BC20 call (callers read it)
//
// node->0x08 = key                                                    (the original compares the node field's address with the address of its own stack argument first and skips the
//                                                                      store when they are equal: then the store would write the value to itself, so it is unconditional here)
// pos = this->0xA04                                                   (list head; node layout: +0x04 secondary key, +0x08 primary key, +0x0C prev, +0x10 next)
// while (pos != 0 && (key > pos->8 || (key == pos->8 && node->4 >= pos->4)))  pos = pos->0x10;       (signed compares; node->4 is re-read every round)
// callThis(0x0041BCB0, this, node);                                   // __thiscall, RET 4  (unlink the node)
// return callThis(0x0041BC20, this, pos, node);                       // __thiscall, RET 8; the last instruction before the RET, so its EAX is the function's EAX
//
// The search runs BEFORE the unlink (the node may already be in the list and is then compared with itself like any other node). Verified in the function lab
// (tests/lab/ZWINOBJSPRITEHOLDER_vf027.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf027(void* self, void* /*edx*/, void* node, int32_t key) {
    wr<int32_t>(node, 0x8, key);
    void* pos = rdp(self, 0xA04);
    while (pos != nullptr) {
        const int32_t posKey = rd<int32_t>(pos, 0x8);
        if (key <= posKey) {
            if (key != posKey) break;                                                  // key < pos->8: the node sorts before pos
            if (rd<int32_t>(node, 0x4) < rd<int32_t>(pos, 0x4)) break;                 // equal primary key: secondary key decides
        }
        pos = rdp(pos, 0x10);
    }
    h2::callThis<uint32_t>(0x0041BCB0, self, node);
    return h2::callThis<uint32_t>(0x0041BC20, self, pos, node);
}

} // namespace h2::impl

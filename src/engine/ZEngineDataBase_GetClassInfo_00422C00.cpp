// ZEngineDataBase::GetClassInfo (the overload taking a name and a kind) -- 0x00422C00 -- find a class-info node in the global list by its name.
//
//   ZCLASSINFO* __thiscall GetClassInfo(ZEngineDataBase* this, const char* name, int kind);    // RET 8; `this` is not used; EAX = the node or 0 (full EAX on every path)
//
// node = [0x006A8C6C];                                           // head of a singly linked list (a global POINTER; null is tested)
// while (node) {
//     if (node->0x04 == kind) {
//         if (strcmp-like 0x00619070(node->0x00, name) == 0) return node;          // cdecl, 2 args (the caller pops them); only EAX == 0 matters
//         if (kind == 1 && 0x00619070(node->0x1F /*unaligned dword*/, name) == 0) return node;
//     }
//     node = node->0x14;
// }
// return 0;
// Global read: 0x006A8C6C (pointer to the first node). Verified in the function lab (tests/lab/ZEngineDataBase_GetClassInfo_00422C00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZEngineDataBase_GetClassInfo_00422C00(void* /*self*/, void* /*edx*/, const void* name, int kind) {
    void* node = h2::gp(0x006A8C6C);
    while (node) {
        if (h2::rd<int>(node, 0x04) == kind) {
            if (h2::callCdecl<uint32_t>(0x00619070, h2::rd<uint32_t>(node, 0x00), name) == 0) return node;
            if (kind == 1) {
                if (h2::callCdecl<uint32_t>(0x00619070, h2::rd<uint32_t>(node, 0x1F), name) == 0) return node;
            }
        }
        node = h2::rdp(node, 0x14);
    }
    return nullptr;
}

} // namespace h2::impl

// ZEngineDataBase::GetClassInfo (the overload taking an id) -- 0x00422BD0 -- find a class-info node in the global list by its id.
//
//   ZGEOMCLASSINFO* __thiscall ZEngineDataBase_GetClassInfo(ZEngineDataBase* this, uint32_t id);    // RET 4; `this` is not used; EAX = the node or 0 (full EAX on every path)
//
// node = [0x006A8C6C];                                   // the head of a singly linked list (a global POINTER)
// while (node) { if (node->0x04 == 0 && node->0x23 == id) return node;  node = node->0x14; }     // the id is an UNALIGNED dword at +0x23
// return 0;
// Global read: 0x006A8C6C (a pointer to the first node; the lab test gives it a chain of mock nodes: Scene::globalPtr). A null head returns 0 without touching memory.
// Verified in the function lab (tests/lab/ZEngineDataBase_GetClassInfo.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall ZEngineDataBase_GetClassInfo(void* /*self*/, void* /*edx*/, uint32_t id) {
    void* node = h2::gp(0x006A8C6C);
    while (node) {
        if (h2::rd<uint32_t>(node, 0x04) == 0 && h2::rd<uint32_t>(node, 0x23) == id) return node;
        node = h2::rdp(node, 0x14);
    }
    return nullptr;
}

} // namespace h2::impl

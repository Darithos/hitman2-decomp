// ZEngineDataBase::ClearSaveLoadFlags -- 0x0041CE30 -- walk the linked list whose head is g_pSysInterface->0x98->0xAD8->+8: clear bit 0x00100000 of
// every node's +0x3C word and advance through the node the virtual slot 0x54 of the object 0xAD8 writes into a local.
//
//   void __thiscall ZEngineDataBase_ClearSaveLoadFlags(ZEngineDataBase* this);     // RET; `this` is not used
//
// node = g_pSysInterface->0x98->0xAD8->0x8;               // the local is the original's [esp] (4 bytes)
// while (node != 0) {
//     node->0x3C &= 0xFFEFFFFF;
//     obj = g_pSysInterface->0x98->0xAD8;                 // the global and both loads are repeated per iteration
//     obj->vf21(&node);                                   // `call [edx+0x54]`, __thiscall, one stack argument: the callee updates the local
// }
// return 0;                                               // EAX is 0 on every path (the zero-node exit, and the loop exit tests the local)
//
// The local is 4 bytes (`push ecx` in the original): the callee writes it through the pointer, so it is passed as a 4-byte local. Verified in the function lab
// (tests/lab/ZEngineDataBase_ClearSaveLoadFlags.cpp). The virtual callee's EAX is not used (the function re-loads EAX from the local). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZEngineDataBase_ClearSaveLoadFlags(void* /*self*/, void* /*edx*/) {
    uint32_t node;
    const void* const engine0 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const obj0 = h2::rdp(engine0, 0xAD8);
    node = h2::rd<uint32_t>(obj0, 0x8);
    if (node != 0) {
        do {
            void* const cur = reinterpret_cast<void*>(static_cast<uintptr_t>(node));
            h2::wr<uint32_t>(cur, 0x3C, h2::rd<uint32_t>(cur, 0x3C) & 0xFFEFFFFFu);
            const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
            const void* const obj = h2::rdp(engine, 0xAD8);
            h2::vcall<void>(obj, 0x54 / 4, static_cast<void*>(&node));
        } while (node != 0);
    }
    return 0u;
}

} // namespace h2::impl

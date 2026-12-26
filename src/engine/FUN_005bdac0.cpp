// FUN_005bdac0 -- 0x005BDAC0 -- (zbasegeom.cpp) walk a chain of geometry nodes starting at a child node and return the first node that satisfies a flag test, or 0.
//
//   void* __thiscall FUN_005bdac0(void* this);     // plain RET, no stack argument (a thiscall method without arguments); EAX = the found node pointer or 0 (xor eax,eax), full EAX
//
//   node = [this+0x54];
//   flags = node ? [[node+0xC]+0x23] : 0x200002;
//   if (!(flags & 0x100000)) { p = [this+0x50]; if (!p) return 0; node = [p+0x54]; }
//   while (node) {
//       if ((uint8_t)node.vf115(0x100020)) {                       // call [vt+0x1CC], 1 stack argument; only AL is tested
//           if ((uint8_t)node.vf188()) return node;                // call [vt+0x2F0]
//           if ((uint8_t)node.vf189()) return 0;                   // call [vt+0x2F4]
//       }
//       node = node.vf9();                                          // call [vt+0x24]: the result goes to ESI; EAX at the call = the vtable pointer, so it is called
//   }                                                               // through a naked preload thunk (callee-EAX rule); the loop ends on a null result
//   return 0;
//
// Slots (receiver = the node object loaded from this+0x54 / [this+0x50]+0x54, class unknown, no vtable stored here): 0x1CC/4 = 115, 0x2F0/4 = 188, 0x2F4/4 = 189, 0x24/4 = 9;
// receiver unknown slot 115 / 9 (wide mixed-pop sets, the central audit decides). The original keeps a `lea ebx,[ebx]` alignment filler (6 bytes at 0x005BDAEA) before the loop head:
// pad 005BDAEA(6 bytes, skipped here). Note the original never saves EBX and does not use it.
// Verified in the function lab (tests/lab/FUN_005bdac0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax,[esi] ; mov ecx,esi ; call [eax+0x24]   -- ECX = node, EAX = its vtable pointer at the call; the result of the call is returned untouched
__declspec(naked) void* __fastcall FUN_005bdac0_Call9(void* /*obj*/, void* /*vtable*/) {
    __asm {
        mov  eax, edx
        call dword ptr [edx + 0x24]
        ret
    }
}
} // namespace

void* __fastcall FUN_005bdac0(void* self, void* /*edx*/) {
    void* node = h2::rdp(self, 0x54);
    uint32_t flags;
    if (node) {
        flags = h2::rd<uint32_t>(h2::rdp(node, 0xC), 0x23);
    } else {
        flags = 0x200002u;
    }
    if (!(flags & 0x100000u)) {
        void* const parent = h2::rdp(self, 0x50);
        if (!parent) return nullptr;
        node = h2::rdp(parent, 0x54);
    }
    while (node) {
        if ((uint8_t)h2::vcall<uint32_t>(node, 0x1CC / 4, 0x100020u) != 0) {
            if ((uint8_t)h2::vcall<uint32_t>(node, 0x2F0 / 4) != 0) return node;
            if ((uint8_t)h2::vcall<uint32_t>(node, 0x2F4 / 4) != 0) return nullptr;
        }
        node = FUN_005bdac0_Call9(node, h2::rdp(node, 0));
    }
    return nullptr;
}

} // namespace h2::impl


// CMAINCAMERACONTROL_End -- 0x004C63E0 -- cameracontrol.cpp: when the cached object this+0x97 is 0 it is looked up once: obj = 0x00422270(g_pSysInterface->0x98) (thiscall, no stack
// argument, plain RET), local = 0, obj->vf34(0x006897D8, &local) (call [vtable+0x88], two stack arguments (a string constant address and the out pointer), the callee pops them), this+0x97 = local.
// Then, always: this->0x6E->vf137(this+0x78) (call [vtable+0x224], one stack argument) and 0x004C6FF0(this) (thiscall, plain RET).
//
//   uint32_t __thiscall CMAINCAMERACONTROL_End(void* this);        // plain RET, no stack argument
//   EAX AT THE RET: the result of 0x004C6FF0, which writes EAX on every path (`mov eax,[0x6A8C64]` first, `mov eax,[esp+0xC]` before its ret).
//
// Slots (receivers are loaded pointers): slot 34 = 0x88/4 on the object returned by 0x00422270, slot 137 = 0x224/4 on the object at this+0x6E; the original is balanced only if slot 34 pops 2
// dwords (`mov edx,[esp+4]` reads the local afterwards, the epilogue pops relative to ESP) and slot 137 pops 1; each call's pushes are all popped by that call (no leftover push), so rule (m)
// is not applied; the receiver classes are not named by this function (reply line: receiver unknown slots 34, 137). R2: the local is 4 bytes in the original (`push ecx`); 16 here.
// Global: g_pSysInterface 0x006A8C64 read once (only on the lookup path), unchecked pointer.
// Verified in the function lab (tests/lab/CMAINCAMERACONTROL_End.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CMAINCAMERACONTROL_End(void* self, void* /*edx*/) {
    if (h2::rd<uint32_t>(self, 0x97) == 0) {
        void* const obj = h2::callThis<void*>(0x00422270, h2::rdp(h2::gp(0x006A8C64), 0x98));
        volatile uint32_t local[4] = {0, 0, 0, 0};
        h2::vcall<uint32_t>(obj, 34, 0x006897D8u, const_cast<uint32_t*>(&local[0]));
        h2::wr<uint32_t>(self, 0x97, local[0]);
    }
    void* const cam = h2::rdp(self, 0x6E);
    h2::vcall<uint32_t>(cam, 137, static_cast<void*>(static_cast<uint8_t*>(self) + 0x78));
    return h2::callThis<uint32_t>(0x004C6FF0, self);
}

} // namespace h2::impl

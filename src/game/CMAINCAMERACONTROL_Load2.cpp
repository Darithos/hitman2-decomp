
// CMAINCAMERACONTROL_Load2 -- 0x004C6880 -- cameracontrol.cpp: geom = GeomRefToPtr(this+0xA1) (0x00424330 on g_pSysInterface->0x98, thiscall, 1 stack argument, RET 4); the geometry
// object's vtable is read ONCE (`mov ebx,[edi]`, before the next call); ref2 = GeomPtrToRef(this+0x6E) (0x00424310 on g_pSysInterface->0x98 re-read after the first call; thiscall, 1 stack
// argument, RET 4); then geom->vf70(word [this+0xA9], ref2, 0) (call [vtable+0x118], three stack arguments, popped by the callee; the leading `push 0` stays pushed across the 0x00424310
// call and is the third argument), and the function TAIL-JUMPS to 0x004C6FF0 with ECX = this.
//
//   uint32_t __thiscall CMAINCAMERACONTROL_Load2(void* this);    // plain RET (of 0x004C6FF0)
//   EAX AT THE RET: the result of 0x004C6FF0, which writes EAX on every path (`mov eax,[0x6A8C64]` first, `mov eax,[esp+0xC]` before its ret) -> no entry-EAX dependence; the vf70 result is dropped.
//
// tail jmp 0x004C6FF0 as call: target takes no stack args (plain RET, thiscall on `this`).
// Slot 70 of the geometry object's vtable: receiver = GeomRefToPtr's result (ZGEOM-family object); the wide pop set of slot 70 is {0,1,2,3,6}, this call needs 3 and all three pushes are popped
// by it (no leftover push; rule (m) not applied, receiver class not named: reply line). Globals: g_pSysInterface 0x006A8C64 is read twice (once per helper call), unchecked pointer.
// Verified in the function lab (tests/lab/CMAINCAMERACONTROL_Load2.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CMAINCAMERACONTROL_Load2(void* self, void* /*edx*/) {
    const uint32_t ref = h2::rd<uint32_t>(self, 0xA1);
    void* const geom = h2::callThis<void*>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
    const uint32_t ptrIn = h2::rd<uint32_t>(self, 0x6E);
    void** const vt = reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(geom, 0)));   // read before the second call, as `mov ebx,[edi]`
    const uint32_t ref2 = h2::callThis<uint32_t>(0x00424310, h2::rdp(h2::gp(0x006A8C64), 0x98), ptrIn);
    const uint32_t word = h2::rd<uint16_t>(self, 0xA9);
    reinterpret_cast<uint32_t(__thiscall*)(void*, uint32_t, uint32_t, uint32_t)>(vt[70])(geom, word, ref2, 0u);
    return h2::callThis<uint32_t>(0x004C6FF0, self);
}

} // namespace h2::impl

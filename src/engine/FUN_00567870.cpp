// FUN_00567870 -- 0x00567870 -- gui_if.cpp: looks up a game object by a fixed name and returns its pointer.
//   E = [g_pSysInterface + 0x98] (the engine object);  scene = 0x00422270(E)   (`lea eax,[ecx+0x1C4B]`, __thiscall, no stack argument, RET 0: the sub-object embedded in E)
//   id = 0;  scene.vf34(0x00686370 /*address of a name string in .data*/, &id);       (vtable slot 34 = +0x88, two stack arguments popped by the callee, RET 8: fills id)
//   return 0x00424330(E', id)             (GeomRefToPtr: __thiscall on the engine object re-read from the global, ONE stack argument, RET 4 via its tail jump to 0x00428470)
// Same lookup as the verified ZHitmanActionGuiDropItem_Execute (0x00527550) and ZActionArbiter_vf140 (second half).
//
//   uint32_t __thiscall FUN_00567870(void* this);        // plain RET, no stack argument; `this` (ECX) is never read, it is only saved by the leading `push ecx` that makes room for `id`
//   EAX AT THE RET: the result of 0x00424330 in full (0x00428470 writes EAX on every path).
//
// Globals: g_pSysInterface 0x006A8C64 is read TWICE (before the first call and again after the vtable call), as the original does. The local `id` is the 4-byte slot the original reserves with `push ecx`.
// Virtual call: receiver = the scene sub-object returned by 0x00422270 (a single embedded class, vtable not identified); slot 34 from the code's own displacement 0x88 (no vtable base needed:
// the receiver is a pointer the original loads, `mov edx,[eax]`). Its two pushes are popped by the call itself (the original is balanced only if the slot pops 8 bytes: `mov edx,[esp]` right after
// reads the local, and the final `pop ecx` removes it): `receiver unknown slot 34`, plain per-call wrapper applies. Verified in tests/lab/FUN_00567870.cpp.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00567870(void* /*self*/, void* /*edx*/) {
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t scene = h2::callThis<uint32_t>(0x00422270, engine);
    uint32_t id = 0;
    h2::vcall<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(scene)), 34, static_cast<uint32_t>(0x00686370), &id);
    void* const engine2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x00424330, engine2, id);
}

} // namespace h2::impl

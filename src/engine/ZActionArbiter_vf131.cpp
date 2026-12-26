// ZActionArbiter vtable slot 131 -- 0x00463420 -- pass one argument to the base handler, then forward it to virtual slot 15 of the embedded sub-object at +0x40.
//
//   uint32_t __thiscall ZActionArbiter_vf131(ZActionArbiter* this, uint32_t a);   // RET 4; EAX = the result of the virtual call (see below)
//
// 0x00445300(this, a)                  (__thiscall, RET 4; result ignored: it is overwritten below)
// sub = this + 0x40                    (the embedded sub-object; its vtable pointer is RE-READ after the call above: `mov eax,[esi+0x40]`)
// return sub->vtable[15](sub, a)       (`call [eax+0x3c]`, __thiscall with one stack argument; its EAX stays in EAX at the RET)
//
// EAX AT THE RET: the virtual call is the last thing that writes EAX. The sub-object is built by 0x005ADE50 with the vtable 0x0063B530 whose slot 15 is 0x005AE200
// (`mov eax,[ecx]; jmp [eax+0x40]`), which always writes EAX itself first, so the result never depends on the caller's EAX: a plain vcall<uint32_t> is exact.
// (Partial-EAX audit 2026-10-11: NO CHANGE NEEDED, the audit hit is a false positive. It looked at slot 15 of EVERY class, e.g. 0x004547D0, which is the slot-15 method of
// ZActionArbiter ITSELF, not of the sub-object this call goes to. The jump from 0x005AE200 lands in slot 16 of 0x0063B530 = 0x005AE210 (a contains-test that ends in
// `xor al,al` / `mov al,1`): it can only return its entry EAX on the `this == 0` path (`je 0x5AE258`), which is dead here because ECX = this+0x40; on every other path bits 8..31 come from
// calls made inside the sub-object's own code (never from the caller's EAX; at most a stack address of that code's own frame), so a plain call matches. The sub-object is built by
// 0x005ADE50 in the ctor 0x004611F0 (no other writer of its vtable pointer was looked for) and ZActionArbiter has no derived class.)
// Verified in the function lab (tests/lab/ZActionArbiter_vf131.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActionArbiter_vf131(void* self, void* /*edx*/, uint32_t a) {
    h2::callThis<uint32_t>(0x00445300, self, a);
    return h2::vcall<uint32_t>(static_cast<const uint8_t*>(self) + 0x40, 15, a);
}

} // namespace h2::impl

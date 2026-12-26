// FUN_00539010 -- 0x00539010 (guimain.cpp; direct callers FUN_00538040 at 0x005384C0 and FUN_00538890 at 0x00538AB3) -- take a record `rec` (a name string at rec+0x14, a handle at rec+0x10,
// a value at rec+0), resolve the handle with 0x0040D7D0 and hand everything to 0x005390C0 together with the receiver.
//
//   uint32_t __thiscall FUN_00539010(void* this, const void* rec);    // RET 4; EAX = the result of 0x005390C0 (all of EAX)
//
//   v   = rec[0];                                              // `mov eax,[esi]` -- pushed NOW, before the call below, and left on the stack as the LAST argument of 0x005390C0
//   h   = 0x0040D7D0(rec[0x10] /*ECX*/);                       // __thiscall, NO stack argument (plain RET; it reads no [esp+n]): the `push eax` above is not its argument
//   return 0x005390C0(this /*ECX*/, rec + 0x14, h, v);         // `push eax(h) ; push esi(rec+0x14) ; call` : __thiscall, 3 stack arguments (RET 0xC): (rec+0x14, h, v), first argument = the pointer
//
// Nested-argument check (tools/audit_nested_args.py shape): 0x0040D7D0 ends in plain RETs and reads only ECX (`and ecx,0x3ffff`), so the pushed value of rec[0] survives the call as the
// third argument; 0x005390C0 reads its first argument [esp+0x14] (= rec+0x14, a string pointer tested for null and passed to a compare) and RET 0xC pops all three.
// Callee-EAX: 0x0040D7D0 writes EAX on both paths (`xor eax,eax` / `mov eax,[eax+ecx*4]`); 0x005390C0 reloads EAX from [ebx+0x16C] before every ret: no preload thunks needed.
// Verified in the function lab (tests/lab/FUN_00539010.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00539010(void* self, void* /*edx*/, const void* rec) {
    const uint32_t v = h2::rd<uint32_t>(rec, 0);
    const uint32_t handle = h2::rd<uint32_t>(rec, 0x10);
    const uint32_t h = h2::callThis<uint32_t>(0x0040D7D0, reinterpret_cast<const void*>(static_cast<uintptr_t>(handle)));
    return h2::callThis<uint32_t>(0x005390C0, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(static_cast<const uint8_t*>(rec) + 0x14)), h, v);
}

} // namespace h2::impl

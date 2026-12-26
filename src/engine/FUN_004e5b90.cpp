// FUN_004e5b90 -- 0x004E5B90 -- (rigidbody.cpp) release the object at this+0x8C (if any), clear the enabled flag and deactivate flag 0x10 with 0x0042C3A0.
//
//   uint32_t __thiscall FUN_004e5b90(void* this);        // plain RET, no stack argument; EAX = the result of 0x0042C3A0 (all of EAX)
//
//   p = [this+0x8C];
//   if (p != 0) { 0x005CB8A0(p /*ECX*/);  0x004029D0(p); }        // 0x005CB8A0: __thiscall, no stack argument (RET 0), result dead; 0x004029D0: operator_delete, __cdecl, result dead
//   [this+0x8C] = 0;  [this+0x139] (byte) = 0;
//   return 0x0042C3A0(this /*ECX*/, 0x10, 0);          // __thiscall (Deactivate), two stack arguments (RET 8: `push 0 ; push 0x10`), reads ECX; result left in EAX
//
// Callee-EAX: 0x0042C3A0 begins `mov edx,[ecx+0x24] ; ... mov eax,edx ; and eax,0x58` before its first branch, so it writes all of EAX on every path: a plain call keeps the result
// (the EAX it is entered with is the delete call's result, or the caller's EAX when p == 0: irrelevant for that reason).
// Verified in the function lab (tests/lab/FUN_004e5b90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rdp;
using h2::wr;

uint32_t __fastcall FUN_004e5b90(void* self, void* /*edx*/) {
    void* const p = rdp(self, 0x8C);
    if (p != nullptr) {
        h2::callThis<uint32_t>(0x005CB8A0, p);
        h2::callCdecl<uint32_t>(0x004029D0, p);
    }
    wr<uint32_t>(self, 0x8C, 0u);
    wr<uint8_t>(self, 0x139, 0u);
    return h2::callThis<uint32_t>(0x0042C3A0, self, 0x10u, 0u);
}

} // namespace h2::impl

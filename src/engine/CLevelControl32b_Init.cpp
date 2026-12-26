// CLevelControl32b::Init -- 0x004FC7F0 -- vtable slot 31 of the CLevelControl32b vtables (0x006559F8, 0x00655AF0, 0x00655FF8, 0x006561E8 refs): run the base Init, then read one dword
// from the DBREAD stream into the member at +0x261 (an odd offset).
//
//   uint32_t __thiscall CLevelControl32b_Init(void* this, void* a1 /*ZBoxPrimitive*/, void* a2 /*DBREAD&*/);   // RET 8; EAX = the dword read (the last call's EAX, stored AND returned)
//
//   0x00506220(this, a1, a2);                 // CLevelControl::Init: __thiscall, TWO stack arguments (RET 8, `push edi ; push eax` = a2 then a1), result dead
//   r = 0x005C1430(a2);                       // DBREAD::operator unsigned int: __thiscall on the stream (ECX = a2), no stack argument (RET 0); every path ends `mov eax,edx`
//   [this+0x261] = r;  return r;              // `mov [esi+0x261],eax` after the call (ESI = this survives), EAX unchanged
//
// Callee-EAX (R1): 0x005C1430 writes all of EAX on every path (tools/audit_callee_eax.py: not leaky), so a plain call returns the right EAX. No direct caller (vtable slot only); the
// PS2 twin (`CLevelControl::Init(a1, a2); [this+0x280] = (uint32)DBREAD`) has the same shape.
// Verified in the function lab (tests/lab/CLevelControl32b_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CLevelControl32b_Init(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x00506220, self, a1, a2);
    const uint32_t r = h2::callThis<uint32_t>(0x005C1430, reinterpret_cast<void*>(static_cast<uintptr_t>(a2)));
    h2::wr<uint32_t>(self, 0x261, r);
    return r;
}

} // namespace h2::impl

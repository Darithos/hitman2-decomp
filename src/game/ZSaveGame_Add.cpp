// ZSaveGame::Add(uint32) (virtual) -- 0x0042AE60 -- write the 4-byte value through virtual slot 4 of the save object.
//
//   uint32_t __thiscall ZSaveGame_Add(ZSaveGame* this, uint32_t value);      // RET 4; whatever slot 4 returns is returned unchanged
//
// return vcall(this, slot 4, &value, 4)   (the original passes the address of its own argument slot; the address of a local copy is the same thing for
// the callee). Verified in the function lab (tests/lab/ZSaveGame_Add.cpp). HOOKED in the played set.
//
// EAX AUDIT (2026-10-11, tools/audit_callee_eax.py flagged the slot-4 call at 0x0042AE69, whose EAX at the call is the vtable pointer): FALSE POSITIVE, no preload thunk needed. The audit
// takes every known class's slot-4 method as a possible target (0x0047E340, a bare `ret 12`, among them), but the vtable that holds this function (0x0063B6C4, ZSaveGame) is the ONLY vtable
// that contains 0x0042AE60 (there is no derived class), and its slot 4 is 0x0042AE50 = `mov ecx,[ecx+0xC] ; jmp 0x0042AAD0`; 0x0042AAD0 has a single `ret 8` that is always preceded by
// `mov eax,edx` (the new write offset), so EAX is written completely on every path and the plain vcall returns exactly what the original returns.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSaveGame_Add(void* self, void* /*edx*/, uint32_t value) {
    uint32_t v = value;
    return h2::vcall<uint32_t>(self, 4, &v, 4u);
}

} // namespace h2::impl

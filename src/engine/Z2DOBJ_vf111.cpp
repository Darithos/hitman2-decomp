// Z2DOBJ vtable slot 111 -- 0x0042C8A0 -- copy one byte from the argument object when its template matches, then TAIL-JUMP to ZGEOM_vf111 (0x0043C870).
//
//   uint32_t __thiscall Z2DOBJ_vf111(Z2DOBJ* this, Z2DOBJ* other);              // the callee chain pops the 1 stack argument (RET 4); callers read EAX: see below
//
// if (*(uint32_t*)(other->0xC + 0x23) == 0x0020000B) this->0x18 = (byte) other->0x18;
// return 0x0043C870(this, other);         // `mov [esp+4],eax(same value) ; jmp 0x0043C870`: TAIL CALL, ECX = this unchanged, 1 stack argument
//
// 0x0043C870 is `mov eax,[ecx] ; jmp [eax+0x4c]` (vtable slot 19 of the receiver; for every class that has slot 111 = this function, i.e. Z2DOBJ, that is 0x0043BEA0 with
// RET 4, so the 1 argument is right).
// EAX AT THE RET: whatever the slot-19 target leaves; 0x0043C870 writes EAX (= the vtable pointer) before jumping, so the EAX the original had at the jump (the argument
// pointer) never reaches the target and a plain callThis is exact.
// Verified in the function lab (tests/lab/Z2DOBJ_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall Z2DOBJ_vf111(void* self, void* /*edx*/, void* other) {
    void* const tmpl = rdp(other, 0xC);
    if (rd<uint32_t>(tmpl, 0x23) == 0x0020000Bu) wr<uint8_t>(self, 0x18, rd<uint8_t>(other, 0x18));
    return h2::callThis<uint32_t>(0x0043C870, self, other);
}

} // namespace h2::impl

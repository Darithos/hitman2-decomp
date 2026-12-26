// CAutoScroller_Command -- 0x004C2610 -- (zscrollarea.cpp, CAutoScroller::Command(unsigned short cmd, void*)) reacts to a command word: when it equals the word at this+0x72 it releases the
// scroller's child (this+0x6E) and tells the engine; when it equals the word at this+0x74 it just sends this->vf23(0x10, 0). Returns 0 in all cases (`xor eax,eax`: the FULL EAX is 0).
//
//   uint32_t __thiscall CAutoScroller::Command(void* this, uint16_t cmd /*word [esp+4]; the high word of the dword is ignored*/, void* a2 /*unused*/);      // RET 8
//
//   if ((uint16_t)cmd == word[this+0x72]) {
//       child.vf212(0, 1);                       // `push 1 ; push 0 ; call [vt+0x350]`  (two stack arguments, first = 0)      child = [this+0x6E], re-read before every call
//       obj = child.vf170();                     // `call [vt+0x2A8]`, no stack argument; result in EAX kept in EDI
//       vt2 = [obj]; r = child.vf9();            // `mov ebx,[edi]` is read BEFORE the slot-9 call (`call [vt+0x24]`, no stack argument), EAX = r pushed as the argument below
//       obj.vf184(r)  via vt2                    // `push eax ; mov ecx,edi ; call [ebx+0x2E0]` (one stack argument)
//       child.vf48(0);                           // `push 0 ; call [vt+0xC0]`
//       this.vf22(0x10);                         // `push 0x10 ; call [vt+0x58]` (one stack argument)
//   } else if ((uint16_t)cmd == word[this+0x74]) this.vf23(0x10, 0);      // `push 0 ; push 0x10 ; call [vt+0x5C]` (two stack arguments, first = 0x10)
//   return 0;
//
// Slots are displacement / 4 from the vtable pointer stored in the object (this: vtable 0x00651640, the class's own: the vtable that FUN_004c1970 stores; CAutoScroller_Command itself sits at
// 0x006519E4 = slot 233 of it). Receivers: `this` (slots 22 / 23) and the child at this+0x6E and the object it returns (classes unknown here: the wide mixed-pop set lists slots 212 [0..3], 170
// [0,1,4], 9, 184 [0,1,2,4], 48 [0..4] of other vtables), but EVERY call here is made with its own pushes immediately before it and the epilogue's pops balance only if each call pops exactly its
// pushes; no push is left over for a later call, so plain per-call wrappers are exact: `receiver unknown` for slots 212, 170, 9, 184, 48, 22, 23 (the central audit checks them).
// Verified in the function lab (tests/lab/CAutoScroller_Command.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CAutoScroller_Command(void* self, void* /*edx*/, uint32_t cmd, uint32_t /*a2*/) {
    const uint16_t w = static_cast<uint16_t>(cmd);
    if (w == h2::rd<uint16_t>(self, 0x72)) {
        h2::vcall<void>(h2::rdp(self, 0x6E), 212, 0u, 1u);
        void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 170)));
        void** const vt2 = reinterpret_cast<void**>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0)));
        const uint32_t r = h2::vcall<uint32_t>(h2::rdp(self, 0x6E), 9);
        reinterpret_cast<void(__thiscall*)(const void*, uint32_t)>(vt2[184])(obj, r);
        h2::vcall<void>(h2::rdp(self, 0x6E), 48, 0u);
        h2::vcall<void>(self, 22, 0x10u);
    } else if (w == h2::rd<uint16_t>(self, 0x74)) {
        h2::vcall<void>(self, 23, 0x10u, 0u);
    }
    return 0u;
}

} // namespace h2::impl

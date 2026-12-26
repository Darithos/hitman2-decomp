// CInvDetails::CloseItemView -- 0x005462F0 -- invdetails.cpp: close the item view of the inventory details screen. When the view is open (this+0x5B non-zero) and its owner object
// (this+0x5F) exists: tell the owner to close (vtable slot 142), release the optional child at this+0x63 (vtable slot 127 with 1, then clear the field), clear the eight item slots with
// 0x005470E0 and hide them with 0x00547350(1).
//
//   uint32_t __thiscall CInvDetails_CloseItemView(void* this);        // plain RET (no stack argument); EAX see below
//
//   if ([this+0x5B] == 0) return 0;                                    // EAX = the loaded dword (0): `mov eax,[esi+0x5b] ; test eax,eax ; jz`
//   owner = [this+0x5F];  if (owner == 0) return [this+0x5B];          // EAX = the non-zero dword loaded first
//   owner.vf142();                                                     // `mov eax,[ecx] ; call [eax+0x238]`, no stack argument (slot +0x238 = 142); result dead
//   child = [this+0x63];  if (child) { child.vf127(1); [this+0x63] = 0; }   // `push 1 ; call [edx+0x1fc]` (slot 127); the field is re-read after the first call
//   0x005470E0(this);                                                  // __thiscall, plain RET, no stack argument; result dead
//   return 0x00547350(this, 1);                                        // __thiscall, RET 4: one stack argument; its result stays in EAX (it always writes EAX: the loop makes a virtual call)
//
// Callee-EAX: only 0x00547350's result reaches EAX on the long path; it runs a loop whose body starts with `mov eax,[ecx]`, so it never returns the caller's EAX (read in asm). The vcall
// results are dead (overwritten by the later calls). Stored vtable of the receivers is unknown (pointers loaded from this); slot arities read from the pushes: slot 142 none, slot 127 one.
// Callers: CloseSelection 0x00549D32, FrameUpdate 0x00537748 / 0x00537C9E, FUN_00537E10 0x00537F70 (all plain `call`, ECX = this, nothing popped after: __thiscall, no stack argument).
// Verified in the function lab (tests/lab/CInvDetails_CloseItemView.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CInvDetails_CloseItemView(void* self, void* /*edx*/) {
    const uint32_t open = h2::rd<uint32_t>(self, 0x5B);
    if (open == 0u) return open;
    void* const owner = h2::rdp(self, 0x5F);
    if (owner == nullptr) return open;
    h2::vcall<uint32_t>(owner, 142);
    void* const child = h2::rdp(self, 0x63);
    if (child != nullptr) {
        h2::vcall<uint32_t>(child, 127, 1u);
        h2::wr<uint32_t>(self, 0x63, 0u);
    }
    h2::callThis<uint32_t>(0x005470E0, self);
    return h2::callThis<uint32_t>(0x00547350, self, 1u);
}

} // namespace h2::impl

// FUN_00489a80 -- 0x00489A80 -- Save(ZSaveGame&) of an eventsbase action class (action.cpp, the save counterpart of CMsgForwardToActors_Load): clear bit 6 of the flags and write the object's state to the stream.
//
//   uint32_t __thiscall FUN_00489a80(void* this, void* stream);        // RET 4; EAX = (r & 0xFFFFFF00) | 1 where r = the slot-4 result (partial write `mov al,1`)
//
//   [this+8] &= 0xFFFFFFBF;                                           // read, and, store
//   0x0042BF00(stream, [this+0xA4]);   0x0042BF00(stream, [this+0xA0]);    // operator<<(dword/float): __thiscall, 1 stack arg (RET 4)
//   0x0042BD80(stream, (uint32_t)(uint16)[this+0x89]);                      // operator<<(ushort): __thiscall, 1 stack arg (RET 4), reads the word at the UNALIGNED offset 0x89 (xor eax,eax ; mov ax,[..])
//   0x0042BD80(stream, (uint32_t)(uint16)[this+0x8B]);
//   e = 0x0042BDC0(stream, [this+0x130]);                                   // operator<<(dword): __thiscall, 1 stack arg (RET 4); returns `mov eax,esi` = stream, EAX is fully written
//   r = stream->vf4(this+0x72, 0x17);                                       // slot 4 (0x10), RET 8 (the same Write(ptr, len) the helpers above call with `push 2/4 ; push ptr ; call [eax+0x10]`); EAX at the call = e
//   return (r & 0xFFFFFF00) | 1;                                            // `mov al,1`
//
// Callee-EAX: the slot-4 call is made through a naked thunk that enters with EAX = e (the result of the previous call, exactly what the original has in EAX), and its mock is a naked pass-through; the
// partial write `mov al,1` therefore propagates the upper 24 bits of the slot's result (or of e when the slot leaves EAX alone).
// Mixed-pop check (rule (m)): the receiver is the save stream; slot 4 is called with two pushed arguments here AND by the helpers 0x0042BD80 / 0x0042BDC0 on the same stream (`push n ; push ptr ; call [eax+0x10]`),
// so the receiver family pops 8 here; every push is consumed by its own call and the epilogue is `pop edi ; pop esi ; ret 4` (sensitive): not a naked case. Receiver class: the stream class, vtable not read.
// No global is touched. x87: none. Callers: none direct (vtable slot only).
// Verified in the function lab (tests/lab/FUN_00489a80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push 0x17 ; push ptr ; call [edx+0x10]   (callee pops 8)
__declspec(naked) uint32_t __stdcall FUN_00489a80_CallWrite(void* /*obj*/, uint32_t /*eaxIn*/, void* /*ptr*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 0x17
        push dword ptr [esp + 16]
        call dword ptr [edx + 0x10]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_00489a80(void* self, void* /*edx*/, void* stream) {
    const uint32_t fl = h2::rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu;
    h2::wr<uint32_t>(self, 0x8, fl);
    h2::callThis<uint32_t>(0x0042BF00, stream, h2::rd<uint32_t>(self, 0xA4));
    h2::callThis<uint32_t>(0x0042BF00, stream, h2::rd<uint32_t>(self, 0xA0));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x89)));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(h2::rd<uint16_t>(self, 0x8B)));
    const uint32_t e = h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x130));
    const uint32_t r = FUN_00489a80_CallWrite(stream, e, static_cast<uint8_t*>(self) + 0x72);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

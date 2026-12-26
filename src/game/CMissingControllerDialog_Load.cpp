// CMissingControllerDialog_Load -- 0x00545420 (ingamemenu.cpp; slot 3 of the vtable 0x0065B6F8 that the constructor stores at file offset 0x145706; no direct caller) -- load the dialog's state from a stream.
//
//   uint32_t __thiscall CMissingControllerDialog_Load(void* this, void* stream);    // RET 4; EAX = r (all of EAX) on the early exit, else (vf6 result & 0xFFFFFF00) | 1
//
//   r = 0x0054C8E0(this, stream);                    // __thiscall, RET 4, ends `mov al,1` (AL is the only part that is tested)
//   if ((r & 0xFF) == 0) return r;                   // `test al,al ; jnz`: the early exit leaves EAX = r
//   0x00544D10(this);                                // __thiscall, plain RET; result dead
//   e = 0x0042BDE0(stream, this + 0x9C);             // operator>>: __thiscall, RET 4, `mov eax,esi` = the stream (all of EAX); the result is EAX when the next call is entered
//   x = stream->vf6(this + 0xA6, 1);                 // call [edx+0x18], slot 6 of a loaded pointer (0x0042BDE0's own `call [eax+0x18]` passes (buffer, 4): RET 8), two stack arguments
//   return (x & 0xFFFFFF00) | 1;                     // `mov al,1`
//
// Callee-EAX: the slot-6 result reaches EAX (upper 24 bits) and the callee is entered with EAX = e: naked preload thunk (ECX = stream, EAX = e) and a naked pass-through mock in the test.
// 0x0054C8E0 and 0x0042BDE0 start by overwriting EAX, so a plain call is exact for them.
// Verified in the function lab (tests/lab/CMissingControllerDialog_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4] ; mov eax,[esp+8] ; mov edx,[ecx] ; push 1 ; push [p] ; call [edx+0x18]   (EAX = e at the call, result in EAX)
__declspec(naked) uint32_t __stdcall CMCD_Call6(void* /*stream*/, uint32_t /*eaxIn*/, void* /*p*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push 1
        push dword ptr [esp + 16]
        call dword ptr [edx + 18h]
        ret  12
    }
}
} // namespace

uint32_t __fastcall CMissingControllerDialog_Load(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x0054C8E0, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x00544D10, self);
    const uint32_t e = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0x9C);
    const uint32_t x = CMCD_Call6(stream, e, static_cast<uint8_t*>(self) + 0xA6);
    return (x & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

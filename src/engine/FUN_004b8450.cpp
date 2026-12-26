// FUN_004b8450 -- 0x004B8450 -- read a dword from a stream into this+0x76, then store a float read through this+0x72 (vtable slot only: 0x0064EE6C = slot 3 of the vtable at 0x0064EE60).
//
//   uint32_t __thiscall FUN_004b8450(void* this, void* stream);          // RET 4; EAX = (EAX left by 0x004B83F0 & 0xFFFFFF00) | 1  (`mov al,1`)
//
//   this->0x08 &= ~0x40;
//   E = 0x0042BDE0(stream, &this->0x76);       // __thiscall on the stream, ONE stack argument (RET 4); returns the stream in EAX (`mov eax,esi`, every path): EAX = E
//   V = this->vf9();                           // `mov edx,[esi] ; mov ecx,esi ; call [edx+0x24]`: no stack argument; base target 0x00422720 = `lea eax,[ecx+0x34] ; ret`; EAX AT THE CALL = E
//   R = 0x004B83F0(this, V);                   // __thiscall, ONE stack argument (RET 4): `ecx = V ; call 0x005C1240 ; fstp [this+0x72]`; EAX = whatever 0x005C1240 leaves
//   return (R & 0xFFFFFF00) | 1;
//
// Callee-EAX: the virtual call's result is the stack argument of 0x004B83F0, and a subclass could override slot 9 with a body that does not write EAX, so the call goes through a naked
// preload thunk that enters the slot with EAX = E like the original (VCall9Eax); the lab mock is a naked pass-through. 0x0042BDE0 and 0x004B83F0 write all of EAX on every path
// (0x005C1240, which 0x004B83F0 ends in, starts with `xor eax,eax` and changes EAX on each exit), so those calls are plain. The float store into this+0x72 happens inside 0x004B83F0
// (mocked in the lab, a mock that stores nothing).
// Verified in the function lab (tests/lab/FUN_004b8450.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov eax, eaxIn ; mov edx,[ecx] ; call [edx+0x24]   -- the virtual call of the original with the EAX it had (no stack argument, the slot's `ret` pops nothing).
__declspec(naked) uint32_t __fastcall FUN_004b8450_VCall9Eax(void* /*self*/, void* /*edx*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        mov  edx, dword ptr [ecx]
        call dword ptr [edx + 24h]
        ret  4
    }
}
} // namespace

uint32_t __fastcall FUN_004b8450(void* self, void* /*edx*/, void* stream) {
    h2::wr<uint32_t>(self, 0x08, h2::rd<uint32_t>(self, 0x08) & 0xFFFFFFBFu);
    const uint32_t e = h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0x76);
    const uint32_t v = FUN_004b8450_VCall9Eax(self, nullptr, e);
    const uint32_t r = h2::callThis<uint32_t>(0x004B83F0, self, v);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

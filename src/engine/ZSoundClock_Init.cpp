// ZSoundClock_Init -- 0x004A60B0 -- (vtable slot at 0x0064D5E8, no direct caller) read the clock's values from a stream, derive the two cursor fields and call virtual slot 21 with this+0x1D6.
//
//   uint32_t __thiscall ZSoundClock_Init(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = the slot-21 call's result (full EAX of whatever the callee leaves, see below)
//
//   0x004A60F0(this, a2);                                  // GetValues: __thiscall, ONE stack argument (RET 4; reads ECX first); its result is dead (`mov eax,[esi+0x1F6]` follows). a1 is not used.
//   e = ([this+0x1F6] != 0) ? 1 : [this+0x1EA];            // `mov eax,[esi+0x1F6] ; test ; mov eax,1 ; jnz ; mov eax,[esi+0x1EA]`: both fields re-read AFTER the call
//   vt = [this];                                           // read before the two stores
//   [this+0x1EE] = e;  [this+0x1F2] = e;
//   return this.vf21([this+0x1D6]);                        // `mov eax,[esi+0x1D6] ; push eax ; mov ecx,esi ; call [edx+0x54]`: ONE stack argument (the callee pops 4)
//
// Callee-EAX: EAX at the slot-21 call is the argument itself ([this+0x1D6], still in EAX after the push) and the receiver is `this` (any subclass may override slot 21), so a naked
// thunk loads ECX/EAX like the original and the result is returned unchanged (a callee may return without writing EAX); the lab mock is a naked pass-through. 0x004A60F0 ends in `mov al,1`
// (partial EAX) but its result is dead here (overwritten by the next `mov eax,..`). No direct caller: the convention (RET 8, ECX = this, two stack arguments, the first unused) comes from the asm.
// Verified in the function lab (tests/lab/ZSoundClock_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZSoundClockInit_CallEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZSoundClock_Init(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t a2) {
    h2::callThis<uint32_t>(0x004A60F0, self, a2);
    uint32_t e = 1u;
    if (h2::rd<uint32_t>(self, 0x1F6) == 0u) e = h2::rd<uint32_t>(self, 0x1EA);
    const void* const vt = h2::rdp(self, 0);
    h2::wr<uint32_t>(self, 0x1EE, e);
    h2::wr<uint32_t>(self, 0x1F2, e);
    const uint32_t arg = h2::rd<uint32_t>(self, 0x1D6);
    const uintptr_t fn = static_cast<uintptr_t>(h2::rd<uint32_t>(vt, 0x54));
    return ZSoundClockInit_CallEax1(fn, ptrBits(self), arg, arg);
}

} // namespace h2::impl

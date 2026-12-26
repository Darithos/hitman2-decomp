// ZOnScreenDisplay vtable slot 83 -- 0x00561B00 -- reset the on-screen display: default values, reload the layout, tell the owner about this->8, then call vf032 with an identity-style transform.
//
//   uint32_t __thiscall ZOnScreenDisplay_vf083(ZOnScreenDisplay* this);      // RET; EAX = the result of the LAST call (vf032), see below
//
// callThis(0x00563B10, this);                                  // set defaults
// callThis(0x00561F20, this);                                  // (re)load the layout
// vcall(*(this + 0x5CD), 144, *(this + 8));                    // owner->vf144(this->8)   (`call [eax+0x240]`; both fields read AFTER the two calls above; result unused)
// callThis(0x005C2BE0, &frame[0x0C]);                          // 3x3 matrix constructor on the 36 bytes at frame+0x0C
// frame[0..0x0C) = 0;                                          // zero vector (3 dwords)
// return this.vf032(&frame[0x0C], &frame[0]);                  // `call [eax+0x80]`, args (matrix, vector)
//
// Frame (R2): the original reserves `sub esp,0x30` = 48 bytes: the zero vector at frame+0 (12 bytes) and the matrix at frame+0x0C (36 bytes) are contiguous and fill the whole
// frame, a callee may write all 48 bytes from the vector pointer -> frame[0x30].
//
// EAX AT THE RET: the vf032 result is passed straight through, with EAX = the vtable pointer when it is called (`mov eax,[esi]` right before the stores and the call). The targets of
// slot 32 for this class (ZGEOM_vf032 at 0x0043D160: `mov ecx,[ecx+8]; jmp 0x005BC970`) write all of EAX, but the call goes through a naked thunk that loads EAX with the vtable
// pointer like the original anyway, so a target that returns without writing EAX (as ZGEOM_vf093 does) would also match.
// Verified in the function lab (tests/lab/ZOnScreenDisplay_vf083.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// ecx = obj ; eax = [obj] (vtable) ; push b ; push a ; call [eax + 0x80]   -- `obj->vf032(a, b)` with EAX = the vtable pointer at the call, like the original
__declspec(naked) uint32_t __stdcall ZOnScreenDisplay_vf083_VCall32Eax(void* obj, uint32_t a, uint32_t b) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        call dword ptr [eax + 0x80]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZOnScreenDisplay_vf083(void* self, void* /*edx*/) {
    uint8_t frame[0x30];
    h2::callThis<uint32_t>(0x00563B10, self);
    h2::callThis<uint32_t>(0x00561F20, self);
    void* const owner = rdp(self, 0x5CD);
    const uint32_t v8 = rd<uint32_t>(self, 8);
    h2::vcall<uint32_t>(owner, 144, v8);
    h2::callThis<uint32_t>(0x005C2BE0, frame + 0x0C);
    wr<uint32_t>(frame, 0, 0u);
    wr<uint32_t>(frame, 4, 0u);
    wr<uint32_t>(frame, 8, 0u);
    return ZOnScreenDisplay_vf083_VCall32Eax(self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(frame + 0x0C)), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(frame)));
}

} // namespace h2::impl

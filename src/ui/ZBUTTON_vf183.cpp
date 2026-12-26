// ZBUTTON vtable slot 183 -- 0x004BED00 -- (unless the button is disabled / hidden) set the hot/normal state through vf210 and then run the base ZCONTROL_vf183 (0x004BFAE0).
//
//   uint32_t __thiscall ZBUTTON_vf183(ZBUTTON* this, uint32_t a1);          // RET 4; the low BYTE of a1 picks the state, the FULL dword is forwarded to 0x004BFAE0
//
// if (this->0xA4 == 1) return <caller's EAX>;                                   // first early exit: EAX is never written
// uint32_t st = this->0x70;
// if (st == 0x20 || st == 2) return st;                                         // `mov eax,[esi+0x70]` is the only write: EAX = 0x20 or 2
// if ((uint8_t)a1 != 0) r = this.vf210(this->0xB0); else r = this.vf210(this->0xAC);        // call [vt+0x348]; fields read right before the call
// return CallThisEax1(0x004BFAE0, this, a1, r);                                 // base ZCONTROL_vf183, RET 4
//
// EAX AT THE RET (three different sources):
//   this->0xA4 == 1                    : the caller's EAX on entry  -> the second parameter is `entryEax` (the hook stub copies the caller's EAX into it)
//   this->0x70 == 0x20 or == 2         : that value (EAX holds `[this+0x70]`)
//   otherwise                          : the result of 0x004BFAE0 -- which does NOT always write EAX: when its own this->0x70 == 0x20 it returns straight away (bare `ret 4`),
//                                        handing back the EAX it was entered with = the vf210 result. A plain C++ call cannot choose EAX, so the call goes through a small
//                                        naked thunk (CallThisEax1) that loads ECX, EAX (= the vf210 result) and the stack argument first. Otherwise 0x004BFAE0 ends with the
//                                        result of its vf180(8) call.
// (ZBUTTON's vf210 is 0x004BEDC0, which always starts with `mov eax,[0x6A8C64]` and ends in `ret 4` or a tail jump, so its result is a full EAX; the thunk is fed exactly that.)
// Verified in the function lab (tests/lab/ZBUTTON_vf183.cpp), all three EAX sources and both 0x004BFAE0 behaviours. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t arg, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        push dword ptr [esp + 12]
        mov  eax, [esp + 20]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZBUTTON_vf183(void* self, uint32_t entryEax, uint32_t a1) {
    if (rd<uint32_t>(self, 0xA4) == 1u) return entryEax;
    const uint32_t st = rd<uint32_t>(self, 0x70);
    if (st == 0x20u || st == 2u) return st;
    uint32_t r;
    if (static_cast<uint8_t>(a1) != 0) r = h2::vcall<uint32_t>(self, 210, rd<uint32_t>(self, 0xB0));
    else                               r = h2::vcall<uint32_t>(self, 210, rd<uint32_t>(self, 0xAC));
    return CallThisEax1(h2::resolveCall(0x004BFAE0), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), a1, r);
}

} // namespace h2::impl

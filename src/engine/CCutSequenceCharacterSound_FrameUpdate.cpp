// CCutSequenceCharacterSound_FrameUpdate -- 0x00496960 -- per-frame update of the cut-sequence character-sound event: when its "playing" flag (byte this+0x1AB) is set, look the sound object up
// (id at this+0x96, only when this+0x8E is set) through the engine object (0x004242C0 on g_pSysInterface+0x98); if the sound still exists and its float at +0x68 is above 0.0 the update is
// done, otherwise run virtual slot 40 on this; finally (also when the flag is clear) call virtual slot 23 of this with (0x10, 0).
//
//   uint32_t __thiscall CCutSequenceCharacterSound_FrameUpdate(void* this);       // plain RET, no stack argument
//
//   if ([this+0x1AB] != 0) {
//       if ([this+0x8E] == 0) return 0;  id = [this+0x96];  if (id == 0) return 0;          // EAX = the loaded zero
//       s = 0x004242C0(sys->0x98, id);                           // __thiscall, RET 4, result = object pointer or 0 (its own code reads the global and ignores ECX)
//       if (s != 0) { st0 = [s+0x68]; fcomp [0x0063B7F0] (= 0.0f); fnstsw ax;       // EAX = (s & 0xFFFF0000) | status word (AX written by fnstsw)
//                     if ((AH & 0x41) has even parity) return EAX; }                  // `test ah,0x41 ; jp`: float above 0.0 or unordered -> done
//       this.vf40();                                              // call [edx+0xA0] (0xA0/4 = 40), no stack argument; result ignored
//   }
//   return this.vf23(0x10, 0);                                    // call [eax+0x5C] (0x5C/4 = 23), 2 stack args; EAX at the call = the vtable pointer ([esi]); the result is returned in full
//
// x87: the fld / fcomp / fnstsw stay real instructions in an __asm block (the status word reaches EAX). Callee-EAX: slot 23's result is returned, so it goes through a naked preload thunk
// (EAX = vtable pointer, `mov eax,[esi]` right before the call); slot 40's result is overwritten. No convention was confirmed from a caller (vtable slot / unknown).
// Verified in the function lab (tests/lab/CCutSequenceCharacterSound_FrameUpdate.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,this ; mov eax,[ecx] ; push 0 ; push 0x10 ; call [eax+0x5C]
__declspec(naked) uint32_t __stdcall CCSCSFU_Call23(void* /*self*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [ecx]
        push 0
        push 0x10
        call dword ptr [eax + 0x5C]
        ret  4
    }
}
} // namespace

uint32_t __fastcall CCutSequenceCharacterSound_FrameUpdate(void* self, void* /*edx*/) {
    if (h2::rd<uint8_t>(self, 0x1AB) != 0) {
        if (h2::rd<uint32_t>(self, 0x8E) == 0u) return 0u;
        const uint32_t id = h2::rd<uint32_t>(self, 0x96);
        if (id == 0u) return 0u;
        const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t s = h2::callThis<uint32_t>(0x004242C0, helper, id);
        if (s != 0u) {
            uint32_t eaxv;
            __asm {
                mov    eax, s
                fld    dword ptr [eax + 0x68]
                fcomp  dword ptr ds:[0x0063B7F0]
                fnstsw ax
                mov    eaxv, eax
            }
            const uint32_t t = (eaxv >> 8) & 0x41u;
            if (t == 0u || t == 0x41u) return eaxv;           // parity even: `jp` taken
        }
        h2::vcall<uint32_t>(self, 40);
    }
    return CCSCSFU_Call23(self);
}

} // namespace h2::impl

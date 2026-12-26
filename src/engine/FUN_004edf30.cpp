// FUN_004edf30 -- 0x004EDF30 -- hm2lookaroundcam.cpp: recomputes the camera's offset (this+0xA2 vector) and orientation (this+0xBA matrix) from two camera positions fetched with slot 44.
//
//   uint32_t __thiscall FUN_004edf30(void* this);        // plain RET, no stack argument; EAX = the result of the final slot-41 call on [this+0x6E] (entered with EAX = 0)
//
// frame (the original's `sub esp,0x1C`, 0x1C bytes): f0 = frame + 0x00 (dword, output of 0x004EE080), bufB = frame + 0x04 (12 bytes), bufA = frame + 0x10 (12 bytes)
// d = this + 0xA2;
// ok = 0x004EE080(this, d, &f0) & 0xFF;                            // RET 8, result in AL only (the code tests AL)
// if (ok) { 0x004F4C40(this, d, f0);  this->0x221 = f0 (re-read after the call); }  else this->0x221 = this->0x128;       // 0x004F4C40: RET 8
// this.vf44(&bufA, 0);  this.vf44(&bufB, 1);                       // slot 44 = [edx+0xB0], 2 stack args (pops 2 in the whole camera family, tools/audit); callee fills 12 bytes
// 0x004EA5F0(this, d, &bufB);                                      // RET 8
// m = this + 0xBA;  0x005C2BE0(m);                                 // plain RET, `xor eax,eax` first: EAX = 0 afterwards (it sets a 3x3 identity into ECX)
// return [this+0x6E].vf41(m);                                      // slot 41 = [edx+0xA4], 1 stack arg; the original enters it with EAX = 0 (0x005C2BE0's result)
//
// Callee-EAX: slot 41's receiver ([this+0x6E], class unknown: `receiver unknown slot 41`) may leave EAX untouched, so the final call goes through a naked preload thunk (ECX = obj, EAX = 0, one arg);
// the lab mock of that slot is a naked pass-through. R2: the three locals sit in one 0x1C-byte frame exactly as in the original (the callees write 12 bytes into bufA / bufB, 4 into f0).
// Receiver of slot 44 is `this` (the camera class, unnamed): the slot pops 2 for every class that defines it in the ZCAMERA family; the two calls push exactly 2 each.
// No global. Verified in the function lab (tests/lab/FUN_004edf30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; xor eax,eax ; mov edx,[ecx] ; push arg ; call [edx+0xA4]   (slot 41, one stack argument popped by the callee)
__declspec(naked) uint32_t __stdcall FUN_004edf30_VCallEax41(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 12]
        call dword ptr [edx + 0A4h]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_004edf30(void* self, void* /*edx*/) {
    uint8_t frame[0x1C];
    uint8_t* const base = static_cast<uint8_t*>(self);
    uint8_t* const f0 = frame;
    uint8_t* const bufB = frame + 0x04;
    uint8_t* const bufA = frame + 0x10;
    uint8_t* const d = base + 0xA2;
    const uint32_t ok = h2::callThis<uint32_t>(0x004EE080, self, d, f0) & 0xFFu;
    if (ok != 0) {
        h2::callThis<uint32_t>(0x004F4C40, self, d, *reinterpret_cast<volatile uint32_t*>(f0));
        h2::wr<uint32_t>(self, 0x221, *reinterpret_cast<volatile uint32_t*>(f0));
    } else {
        h2::wr<uint32_t>(self, 0x221, h2::rd<uint32_t>(self, 0x128));
    }
    h2::vcall<uint32_t>(self, 44, bufA, 0u);
    h2::vcall<uint32_t>(self, 44, bufB, 1u);
    h2::callThis<uint32_t>(0x004EA5F0, self, d, bufB);
    uint8_t* const m = base + 0xBA;
    h2::callThis<uint32_t>(0x005C2BE0, m);
    return FUN_004edf30_VCallEax41(h2::rdp(self, 0x6E), 0u, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(m)));
}

} // namespace h2::impl

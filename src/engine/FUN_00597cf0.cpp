// FUN_00597cf0 -- 0x00597CF0 -- movealongpath.cpp: save a CMoveAlongPath record to a stream (this+0xC .. this+0x1D as scalars, then three sub-records).
//
//   uint32_t __thiscall FUN_00597cf0(void* this, void* stream);     // RET 4; EAX = (result of the last 0x00598400 call & 0xFFFFFF00) | 1  (`mov al,1`)
//
//   0x0042BE80(stream, this);                    // __thiscall, 1 arg (a pointer: writes 12 bytes), RET 4
//   0x0042BDC0(stream, [this+0xC]);              // value, RET 4
//   0x0042BE00(stream, (uint8_t)[this+0x10]);    // byte value (`xor ecx,ecx; mov cl,[this+0x10]`), RET 4
//   0x0042BDC0(stream, [this+0x11]); ... [this+0x15]; [this+0x19]; [this+0x1D]
//   0x005987A0(this+0x21, stream);               // FUN_005987a0 (ECX = this+0x21), 1 arg, RET 4
//   0x00598400(this+0x4D, stream);  0x00598400(this+0x85, stream);   // 1 arg, RET 4
//   return 1 in AL
//
// Callee-EAX rule: the EAX at each call's entry is the previous result, except `mov eax,[this+0xC]` before call 2 and `mov eax,[this+0x15]` before call 5; the results reach EAX through the
// chain 5 -> 6 -> 7 -> 8 -> 9 -> 10 (5987A0 / 598400 end in `mov al,1` after calls whose EAX they leave in the upper bits), so calls 5..10 go through the naked preload thunk (CallEax1) and the
// test's mocks are naked pass-throughs. Calls 1..4 never reach EAX. All callees read from asm: 0x42BE80, 0x42BDC0, 0x42BE00 end in `mov eax,esi`; 0x5987A0 and 0x598400 end in `mov al,1`.
// Verified in the function lab (tests/lab/FUN_00597cf0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a ; call fn   -- an original __thiscall callee with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall FUN_00597cf0_CallEax1(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_00597cf0(void* self, void* /*edx*/, void* stream) {
    const uint32_t s = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t st = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));
    h2::callThis<uint32_t>(0x0042BE80, stream, s);
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x0C));
    const uint32_t r3 = h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x10)));
    (void)r3;
    h2::callThis<uint32_t>(0x0042BDC0, stream, h2::rd<uint32_t>(self, 0x11));
    const uint32_t v5 = h2::rd<uint32_t>(self, 0x15);
    const uint32_t r5 = FUN_00597cf0_CallEax1(h2::resolveCall(0x0042BDC0), st, v5, v5);
    const uint32_t r6 = FUN_00597cf0_CallEax1(h2::resolveCall(0x0042BDC0), st, r5, h2::rd<uint32_t>(self, 0x19));
    const uint32_t r7 = FUN_00597cf0_CallEax1(h2::resolveCall(0x0042BDC0), st, r6, h2::rd<uint32_t>(self, 0x1D));
    const uint32_t r8 = FUN_00597cf0_CallEax1(h2::resolveCall(0x005987A0), s + 0x21u, r7, st);
    const uint32_t r9 = FUN_00597cf0_CallEax1(h2::resolveCall(0x00598400), s + 0x4Du, r8, st);
    const uint32_t r10 = FUN_00597cf0_CallEax1(h2::resolveCall(0x00598400), s + 0x85u, r9, st);
    return (r10 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

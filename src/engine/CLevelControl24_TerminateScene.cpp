// CLevelControl24_TerminateScene -- 0x004FC1B0 -- CLevelControl24::TerminateScene() (c2_4.cpp, vtable slot 50 of the vtable 0x00655690 that the constructor 0x004FBFCB stores): when the virtual
// "scene finished" test (slot 51 = +0xCC) says yes, finish the current scene (0x0041CD00 on the engine object [g_pSysInterface]+0x98) and queue the next one with 0x0041CC70: "MainMenu"
// (0x00684590) when byte[this+0x256] != 0, otherwise tell the global-com object (0x00422260) strNextScene = C0-2 MAIN (slot 8) and queue the cut scene 0x0068CE00.
//
//   uint32_t __thiscall CLevelControl24_TerminateScene(void* this);   // plain RET, no stack argument
//
//   vt = [this];  r1 = this->vf51();                       // `call [eax+0xCC]`, no pushes, slot 51 of 0x00655690 = 0x005FA140 (`mov al,1 ; ret`: pops 0, writes only AL); entered with EAX = vt
//   if ((uint8_t)r1 == 0) return r1;
//   r2 = 0x0041CD00(eng);                                  // eng = [[0x006A8C64]+0x98]; __thiscall, no stack argument (RET 0); entered with EAX = r1
//   if (byte[this+0x256] != 0) return 0x0041CC70(eng', 0x00684590);    // `mov al,[this+0x256]` writes only AL: entered with EAX = (r2 & 0xFFFFFF00) | flag; __thiscall, one stack argument, RET 4
//   o = 0x00422260(eng');  o->vf8(0x0068C7CC, 0x0068CE24);                                   // global-com object; slot 8, TWO stack arguments, RET 8 (as CLevelControl81_MissionCompleted); result dead
//   return 0x0041CC70(eng'', 0x0068CE00);                  // entered with EAX = the value of g_pSysInterface (`mov eax,[0x006A8C64]` just before)
//
// EAX AT THE RET: the result of the last call on every path (slot 51, 0x0041CC70 twice), none of which is known to write the whole of EAX (0x0041CC70 has an early `ret` for an empty name), so
// EVERY call whose result can reach EAX goes through a naked preload thunk with the original's EAX at the call (callee-EAX rule) and is mocked with naked pass-throughs in the test.
// Slot 51 receiver: `this` (CLevelControl24, vtable 0x00655690): 0x005FA140 pops 0; no push precedes the call, so no leftover. Slot 8 receiver: the global-com object (see CLevelControl81_MissionCompleted).
// Globals: 0x006A8C64 (pointer, read up to four times, unchecked). Size 122. No direct caller (vtable slot 0x00655758). Verified in tests/lab/CLevelControl24_TerminateScene.cpp. Not hooked.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx            (callee pops 0)
__declspec(naked) uint32_t __stdcall CLC24TS_CallEax0(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// mov edx,fn ; mov ecx,ecxv ; push a ; mov eax,eaxIn ; call edx   (callee pops 4)
__declspec(naked) uint32_t __stdcall CLC24TS_CallEax1(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*a*/, uint32_t /*eaxIn*/) {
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

uint32_t __fastcall CLevelControl24_TerminateScene(void* self, void* /*edx*/) {
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t r1 = CLC24TS_CallEax0(reinterpret_cast<uintptr_t>(h2::rdp(reinterpret_cast<void*>(vt), 0xCC)), self, vt);
    if ((r1 & 0xFFu) == 0u) return r1;
    void* eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r2 = CLC24TS_CallEax0(h2::resolveCall(0x0041CD00), eng, r1);
    const uint32_t flag = h2::rd<uint8_t>(self, 0x256);
    if (flag != 0u) {
        eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
        return CLC24TS_CallEax1(h2::resolveCall(0x0041CC70), eng, 0x00684590u, (r2 & 0xFFFFFF00u) | flag);
    }
    void* const sys = h2::gp(0x006A8C64);
    void* const o = h2::callThis<void*>(0x00422260, h2::rdp(sys, 0x98));
    h2::vcall<uint32_t>(o, 8, 0x0068C7CCu, 0x0068CE24u);
    void* const sys2 = h2::gp(0x006A8C64);
    return CLC24TS_CallEax1(h2::resolveCall(0x0041CC70), h2::rdp(sys2, 0x98), 0x0068CE00u, reinterpret_cast<uint32_t>(sys2));
}

} // namespace h2::impl

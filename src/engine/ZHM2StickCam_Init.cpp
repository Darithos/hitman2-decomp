// ZHM2StickCam_Init -- 0x004F4660 -- hm2stickcam.cpp: initialise the stick camera: base data init, base camera Init, then the default camera angle / length parameters.
//
//   uint32_t __thiscall ZHM2StickCam_Init(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = 0x004EA6C0's result (= its first argument 0x43960000: `mov eax,[esp+4]` on its only path)
//
//   0x004F52F0()                       InitData: `mov eax,[g_pSysInterface] ...` reads no ECX (the original's ECX is `this` at the call and is simply left in place), plain RET, no stack argument
//   0x004E9F00(this, a1, a2)           thiscall, TWO stack arguments (push a2 ; push a1), RET 8 (the base camera Init)
//   this[0x92] = 0; this[0x96] = 0x3E32B8C3; this[0x12C] = this[0x128] = this[0x1A9] = 0x43960000 (300.0f);
//   this[0x10E] = 0; this[0x112] = 0xC1000000 (-8.0f); this[0x116] = 0;
//   r = 0x004EA6C0(this, 0x43960000, 0xC1A00000)       thiscall, TWO stack arguments (push 0xC1A00000 ; push EAX = 0x43960000 -> first argument 0x43960000), RET 8
//   edx = this[0x12C];                                   (re-read from memory AFTER the call: the callee may have changed it)
//   this[0x1A1] = 0; this[0x1A5] = 0x3E32B8C3; this[0x1A9] = edx;
//   return r
//
// EAX = 0x004EA6C0's result: that callee is `fld [esp+4] ; mov eax,[esp+4] ; ... ; ret 8` and writes EAX in full on its only path (read from the asm), so a plain call suffices (callee-EAX rule satisfied).
// No virtual call, no x87 here (the floats are written as their bit patterns, as the original's `mov dword ptr [..],imm`). Convention: ECX = this (`mov esi,ecx`), two stack arguments, `ret 8`.
// Called through a vtable (slot 32 of the stick camera's vtable 0x004F....: Init); no direct caller.
// Verified in the function lab (tests/lab/ZHM2StickCam_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2StickCam_Init(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x004F52F0, self);
    h2::callThis<uint32_t>(0x004E9F00, self, a1, a2);
    h2::wr<uint32_t>(self, 0x92, 0u);
    h2::wr<uint32_t>(self, 0x96, 0x3E32B8C3u);
    h2::wr<uint32_t>(self, 0x12C, 0x43960000u);
    h2::wr<uint32_t>(self, 0x128, 0x43960000u);
    h2::wr<uint32_t>(self, 0x1A9, 0x43960000u);
    h2::wr<uint32_t>(self, 0x10E, 0u);
    h2::wr<uint32_t>(self, 0x112, 0xC1000000u);
    h2::wr<uint32_t>(self, 0x116, 0u);
    const uint32_t r = h2::callThis<uint32_t>(0x004EA6C0, self, 0x43960000u, 0xC1A00000u);
    const uint32_t edx = h2::rd<uint32_t>(self, 0x12C);
    h2::wr<uint32_t>(self, 0x1A1, 0u);
    h2::wr<uint32_t>(self, 0x1A5, 0x3E32B8C3u);
    h2::wr<uint32_t>(self, 0x1A9, edx);
    return r;
}

} // namespace h2::impl

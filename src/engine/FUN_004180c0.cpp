// FUN_004180c0 -- 0x004180C0 -- sysinterfacewintel.cpp (module guess, census r1225; referenced only from data: a slot of the table at 0x0063BEC0, dword
// 0x0063BF9C; no direct caller): frame-time update of the system interface: t = this->vf56(&out) (+0xE0, fills a local time value);
// prev = [this+0x3C] = [this+0x38]; unless the engine is paused ([[g_pSysInterface+0x98]+0xB9C] != 0), [this+0x38] = [this+0x44] + t;
// d = [this+0x38] - [this+0x3C]; [this+0x40] = (float)(d * (0.0009765625f / (float)((uint8)([this+0x195B] + 1)))).
//
//   uint32_t __thiscall FUN_004180c0(void* this);      // plain RET, no stack argument; ECX read first (`mov esi,ecx`): thiscall
//
// EAX AT THE RET: d (all 32 bits: `mov eax,[eax] ; sub eax,[ecx]`). ST0 empty.
// The two self-assignment guards of the original compare this+0x38 with this+0x3C (always different) and this+0x38 with its own frame slot
// [esp+0xC] (always different: this is never in the caller's frame): both always fall through, so the copies are written unconditionally here.
// Local frame: the original reserves 12 bytes (`sub esp,0xC`) and passes the address of the first dword to vf56: `out` is 3 dwords (R2); the
// x87 part loads its own 64-bit integer ((x+1) & 0xFF, high dword 0) and d from the stack as the original does.
// Pop count of vf56: the frame offsets read after the call ([esp+8] = out, `lea edx,[esp+0xC]`) are those before the push: pops 1. Receiver = this
// (class of the table at 0x0063BEC0); its result is not used (EAX is overwritten by `lea eax,[esi+0x38]`).
// WHY partly asm: the x87 sequence (fild qword / fdivr 0x0063B854 / fild dword / fmulp / fstp float) is kept as the original's instructions (rule on x87);
// the rest is C++.
// Globals: 0x006A8C64 (read, pointer). Size 133 (0x004180C0..0x00418144).
// Verified in the function lab (tests/lab/FUN_004180c0.cpp) at FNLAB_PC 24 / 53 / 64. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004180c0(void* self, void* /*edx*/) {
    uint32_t out[3];
    h2::vcall<uint32_t>(self, 56, (void*)out);
    h2::wr<uint32_t>(self, 0x3C, h2::rd<uint32_t>(self, 0x38));
    void* eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    if (h2::rd<uint8_t>(eng, 0xB9C) == 0) h2::wr<uint32_t>(self, 0x38, h2::rd<uint32_t>(self, 0x44) + out[0]);
    const uint32_t n = (h2::rd<uint32_t>(self, 0x195B) + 1u) & 0xFFu;
    const uint32_t d = h2::rd<uint32_t>(self, 0x38) - h2::rd<uint32_t>(self, 0x3C);
    float* dst = (float*)((uint8_t*)self + 0x40);
    __asm {
        push  0
        push  n
        fild  qword ptr [esp]
        add   esp, 8
        fdivr dword ptr ds:[0x0063B854]
        fild  dword ptr d
        fmulp st(1), st
        mov   eax, dst
        fstp  dword ptr [eax]
    }
    return d;
}

} // namespace h2::impl

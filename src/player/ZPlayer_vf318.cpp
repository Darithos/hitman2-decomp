// ZPlayer::vf318 -- 0x0045EA00 -- when the low byte of the argument is zero: vf131() if vf319() says so; then always run the helper at 0x00484910.
//
//   uint32_t __thiscall ZPlayer_vf318(ZPlayer* this /*ECX*/, uint32_t entryEax /*EDX; the hook stub passes the caller's EAX there*/, uint32_t a);   // RET 4; EAX: see below
//
// if ((a & 0xFF) == 0 && this.vf319()) this.vf131();                                                    // only AL of vf319 is tested
// 0x00484910(this, a)  [original code: this->0x3DC = (a & 0xFF) != 0];
//
// EAX AT THE RET (2026-10-11; it was `void`): the result of the last call, 0x00484910 (ZLNKWHANDS_vf318, RET 4), which writes ONLY AL (`MOV AL,[ESP+4]`; a bare AL: the upper 24 bits
// are the EAX at ITS entry). EAX at that call, along the paths of the original:
//   (a & 0xFF) != 0               : the branch `JNZ 0x0045EA22` skips every EAX write, so it is the CALLER's EAX at entry (entryEax);
//   (a & 0xFF) == 0, vf319 AL = 0 : the vf319 result; vf319 (0x0045B790 = `MOV AL,[ECX+0x3DC] ; RET`) also writes only AL, and its entry EAX is the vtable pointer
//                                   (`MOV EAX,[ESI] ; CALL [EAX+0x4FC]`), so the value is (vtable & 0xFFFFFF00) | AL;
//   (a & 0xFF) == 0, vf319 AL != 0: the vf131 result (0x0047EC20 writes EAX on every path; it is 0 in practice).
// final EAX = (EAX at the call & 0xFFFFFF00) | (a & 0xFF).
// A C++ call cannot choose EAX, so the vf319 call and the final call go through small naked thunks that load ECX and EAX first (ZPlayer_vf318_CallEax0 / _CallEax1).
// Verified in the function lab (tests/lab/ZPlayer_vf318.cpp: entry EAX random, vf319 a naked AL-only mock that keeps the upper bytes of its entry EAX, full EAX compared).
// Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- for an original __thiscall callee without stack arguments that writes only part of EAX (vf319).
__declspec(naked) uint32_t __stdcall ZPlayer_vf318_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// mov ecx, ecxv ; mov eax, eaxIn ; push arg ; call fn   -- the same for a callee with one stack argument that it pops itself (0x00484910, RET 4).
__declspec(naked) uint32_t __stdcall ZPlayer_vf318_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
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

uint32_t __fastcall ZPlayer_vf318(void* self, uint32_t entryEax, uint32_t a) {
    uint32_t eax = entryEax;                                                // JNZ 0x0045EA22 skips every EAX write
    if ((a & 0xFFu) == 0) {
        const uint32_t vt = rd<uint32_t>(self, 0);                          // MOV EAX,[ESI] ; CALL [EAX+0x4FC]: EAX = the vtable pointer when vf319 starts
        const uint32_t fn319 = rd<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(vt)), 319u * 4u);
        eax = ZPlayer_vf318_CallEax0(fn319, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), vt);
        if ((eax & 0xFFu) != 0) eax = h2::vcall<uint32_t>(self, 131);       // only AL of vf319 is tested; the vf131 result replaces EAX
    }
    return ZPlayer_vf318_CallEax1(h2::resolveCall(0x00484910u), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), eax, a);
}

} // namespace h2::impl

// CGuiMain::MakeASActionsExclusive -- 0x005391A0 -- forward the same flag argument to four property setters of the GUI action table and mirror its bit 0 into bit 6 of the byte at this+0xD69
// (guimain.cpp).
//
//   uint32_t __thiscall CGuiMain_MakeASActionsExclusive(CGuiMain* this, uint32_t a1);   // RET 4; EAX = (EAX of the last call 0x00409570 & 0xFFFFFF00) | old byte [this+0xD69]
//
//   for k in {0x00691460, 0x00691454, 0x00690DD4, 0x00690DC4}:
//       0x00409570([g_pSysInterface (0x006A8C64) + 0x1704], k, a1);              // __thiscall, two stack arguments, RET 8; [g] is RE-READ before every call
//   al = [this+0xD69];  [this+0xD69] = (al & ~0x40) | ((a1 << 6) & 0x40)        (`shl bl,6 ; xor bl,al ; and bl,0x40 ; xor bl,al`)
//
// EAX AT THE RET: the last call's result with AL replaced by the old byte (`mov al,[esi+0xD69]`). 0x00409570 ends in a virtual call result (it does not always write EAX in full:
// callee-EAX rule), and in the original EAX holds the pointer just loaded from [g_pSysInterface] when it is called: that call goes through a naked preload thunk (CallEax2) that enters
// 0x00409570 with EAX = that pointer. The first three calls' results are overwritten (plain callThis).
// Global g_pSysInterface 0x006A8C64: read through h2::gp, four times (once per call, as the original). Callers of this method not checked (convention taken from the asm: ECX = this read
// into ESI, one stack argument, RET 4).
// Verified in the function lab (tests/lab/CGuiMain_MakeASActionsExclusive.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push a2 ; push a1 ; call fn   -- __thiscall callee with two stack arguments (RET 8), entered with a chosen EAX.
__declspec(naked) uint32_t __stdcall CGuiMain_MakeAS_CallEax2(uintptr_t /*fn*/, uint32_t /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a1*/, uint32_t /*a2*/) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
} // namespace

uint32_t __fastcall CGuiMain_MakeASActionsExclusive(void* self, void* /*edx*/, uint32_t a1) {
    void* sys = h2::gp(0x006A8C64);
    h2::callThis<uint32_t>(0x00409570, h2::rdp(sys, 0x1704), 0x00691460u, a1);
    sys = h2::gp(0x006A8C64);
    h2::callThis<uint32_t>(0x00409570, h2::rdp(sys, 0x1704), 0x00691454u, a1);
    sys = h2::gp(0x006A8C64);
    h2::callThis<uint32_t>(0x00409570, h2::rdp(sys, 0x1704), 0x00690DD4u, a1);
    sys = h2::gp(0x006A8C64);
    const uint32_t r = CGuiMain_MakeAS_CallEax2(h2::resolveCall(0x00409570), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::rdp(sys, 0x1704))),
                                                static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sys)), 0x00690DC4u, a1);
    const uint8_t al = rd<uint8_t>(self, 0xD69);
    const uint8_t b = static_cast<uint8_t>(a1 << 6);
    wr<uint8_t>(self, 0xD69, static_cast<uint8_t>(((b ^ al) & 0x40) ^ al));
    return (r & 0xFFFFFF00u) | al;
}

} // namespace h2::impl

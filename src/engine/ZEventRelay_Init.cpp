// ZEventRelay::Init -- 0x004D4E00 -- read the relay's fields from a script-variable stream, then look up a name (hm2events.cpp).
//
//   uint32_t __thiscall ZEventRelay_Init(ZEventRelay* this, uint32_t unused, ZVarStream* in);   // RET 8; EAX = the full EAX of the 0x004206E0 call
//
//   Rd16(s) = 0x005C1530(s) (word, only AX written: stored as AX)   Rd32(s) = 0x005C1430(s)   Rd32b(s) = 0x005C1330(s) (full EAX on every path, 4 RETs read from its asm)
//   (word) this+0x72 = Rd16(in);  (word) this+0x74 = Rd16(in);  this+0x78 = Rd32(in);
//   r = Rd32b(in);  (byte) this+0x7C = (r != 0);                     (`test eax,eax ; setnz al ; mov [esi+0x7c],al`)
//   (word) this+0x76 = 0x004206E0([g_pSysInterface+0x98], "string" 0x00687EE0, 0, "string" 0x0068B880, 0x7A)   __thiscall, 4 stack arguments, RET 16
//   return EAX of that call, untouched by the word store.
// The first stack argument (arg1) is never read. g_pSysInterface (0x006A8C64) is read once, after the byte store.
//
// EAX AT THE 0x004206E0 CALL (callee-EAX rule): `setnz al` only replaces AL, so EAX = (r & 0xFFFFFF00) | (r != 0) when the call is made, and 0x004206E0 (1079 bytes) is not known to write EAX
// on every path: the call goes through a naked preload thunk (ECX = engine object, EAX = that value, the four arguments re-pushed in the original's order), resolved through
// h2::resolveCall so the lab can mock it, and the result is returned as it comes back.
// Verified in the function lab (tests/lab/ZEventRelay_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

namespace {
// stdcall(eng, eaxIn, target, a1(top of stack at the call), a2, a3, a4(pushed first)): ECX = eng, EAX = eaxIn, pushes a4, a3, a2, a1, calls target (RET 16 pops them).
__declspec(naked) uint32_t __stdcall ZEventRelayInit_Call4206E0(void* /*eng*/, uint32_t /*eaxIn*/, uintptr_t /*target*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 12]
        mov  eax, [esp + 8]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        push dword ptr [esp + 28]
        call edx
        ret  28
    }
}
} // namespace

uint32_t __fastcall ZEventRelay_Init(void* self, void* /*edx*/, uint32_t /*arg1*/, void* in) {
    wr<uint16_t>(self, 0x72, static_cast<uint16_t>(h2::callThis<uint32_t>(0x005C1530, in)));
    wr<uint16_t>(self, 0x74, static_cast<uint16_t>(h2::callThis<uint32_t>(0x005C1530, in)));
    wr<uint32_t>(self, 0x78, h2::callThis<uint32_t>(0x005C1430, in));
    const uint32_t r = h2::callThis<uint32_t>(0x005C1330, in);
    const uint8_t nz = (r != 0u) ? 1u : 0u;
    wr<uint8_t>(self, 0x7C, nz);
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t res = ZEventRelayInit_Call4206E0(eng, (r & 0xFFFFFF00u) | nz, h2::resolveCall(0x004206E0), 0x00687EE0u, 0u, 0x0068B880u, 0x7Au);
    wr<uint16_t>(self, 0x76, static_cast<uint16_t>(res));
    return res;
}

} // namespace h2::impl

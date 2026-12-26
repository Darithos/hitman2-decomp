// FUN_00531550 -- 0x00531550 -- sysmemnew.h (inline header): write an object's [this+8] value and its four handle fields [this+0xC..+0x18] into a stream object (arg): calls 0x0042C0B0 on the
// stream with [this+8], then for each of the four dwords at this+0xC, +0x10, +0x14, +0x18 converts the handle with 0x00424310 (__thiscall on [g_pSysInterface+0x98], one argument = the dword,
// GeomPtrToRef: its first instruction `mov ecx,[ecx+4]` then a tail jump into 0x004283E0 which writes EAX at once) and writes the result to the stream with 0x0042BDC0.
//
//   uint32_t __thiscall FUN_00531550(void* this, void* stream);   // RET 4; EAX = what the LAST 0x0042BDC0 call returns (callee-EAX rule: EAX at that call = the 0x00424310 result)
//
//   stream.0x0042C0B0([this+8]);
//   for (k = 0; k < 4; ++k) {
//       h = [this + 0xC + 4k];  e = [[0x006A8C64] + 0x98];                // the global is RE-READ in every round (`mov edx,[0x6A8C64]` inside the loop)
//       r = 0x00424310(e, h);
//       result = stream.0x0042BDC0(r);                                    // EAX = r at the call, preloaded through a naked thunk (the callee may leave EAX partly untouched)
//   }
//   return result;
// pad 0x0053156C(4 bytes: `lea esp,[esp]` alignment filler before the loop, executed once; skipped here). Global read: g_pSysInterface 0x006A8C64 (pointer, unchecked). Convention from the asm:
// ECX read first (`mov esi,ecx`), one stack argument, `ret 4`. Verified in the function lab (tests/lab/FUN_00531550.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl FUN_00531550_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// __stdcall(addr, ecx, eaxPre, a): calls the (lab-resolvable) __thiscall function `addr` (one stack argument `a`, callee pops it) with ECX = ecx and EAX = eaxPre; returns the callee's EAX unchanged.
__declspec(naked) uint32_t __stdcall FUN_00531550_CallThisEax1(uintptr_t /*addr*/, void* /*ecx*/, uint32_t /*eaxPre*/, uint32_t /*a*/) {
    __asm {
        push dword ptr [esp + 4]
        call FUN_00531550_Resolve
        add  esp, 4
        mov  edx, eax
        push dword ptr [esp + 16]
        mov  ecx, dword ptr [esp + 12]
        mov  eax, dword ptr [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_00531550(void* self, void* /*edx*/, void* stream) {
    h2::callThis<uint32_t>(0x0042C0B0, stream, h2::rd<uint32_t>(self, 8));
    uint32_t result = 0u;
    for (uint32_t k = 0u; k < 4u; ++k) {
        const uint32_t h = h2::rd<uint32_t>(self, 0xC + 4u * k);
        void* const e = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t r = h2::callThis<uint32_t>(0x00424310, e, h);
        result = FUN_00531550_CallThisEax1(0x0042BDC0, stream, r, r);
    }
    return result;
}

} // namespace h2::impl

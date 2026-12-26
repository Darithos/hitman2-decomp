// FUN_005bb0a0 -- 0x005BB0A0 -- zbasegeom: store a 1-based record number in the word at this+0x5E from a tick value (0 when the argument is 0).
//
//   uint32_t __thiscall FUN_005bb0a0(void* this, int32_t key);     // RET 4; ECX read (EDI = this)
//
//   key == 0: word [this+0x5E] = 0 and the function RETURNS THE CALLER'S EAX unchanged (it never writes EAX there: entryEax, `uint32_t entryEax` second parameter).
//   key != 0: sys = [[0x006643D8]] (.rdata cell holding &g_pSysInterface, as in FUN_005bb070); edb = [sys+0x98]; m = [edb+4]; base = m.vf19() (`mov eax,[ecx] ; call [eax+0x4C]`, __thiscall, no
//   stack argument, plain RET; slot 19 of the manager class, the same call as FUN_005bb070); d = key - base;
//   hi = high dword of the signed product 0xFFFFFFFF92492493 * d  (`mov eax,0x92492493 ; imul esi`); t = (hi + d) >> 6 (arithmetic); q = t + (t >>> 31) + 1 (= d/7*... record index);
//   word [this+0x5E] = (uint16_t)q;
//   EAX AT THE RET = the LOW dword of that signed product (the imul leaves it in EAX; the call result does not reach EAX: it is overwritten).
// The vcall goes through a naked thunk with the original's EAX (vtable ptr) / ECX / EDX (= edb), because the lab mock logs all three.
// Verified in the function lab (tests/lab/FUN_005bb0a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
__declspec(naked) uint32_t __stdcall FUN_005bb0a0_CallVt19(uint32_t ecxv, uint32_t eaxIn, uint32_t edxv) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [esp + 12]
        call dword ptr [eax + 0x4C]
        ret  12
    }
}
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_005bb0a0(void* self, uint32_t entryEax, int32_t key) {
    if (key == 0) {
        h2::wr<uint16_t>(self, 0x5E, 0);
        return entryEax;
    }
    const void* const sys = h2::gp(h2::g<uint32_t>(0x006643D8));
    const void* const edb = h2::rdp(sys, 0x98);
    const void* const m = h2::rdp(edb, 4);
    const uint32_t vt = h2::rd<uint32_t>(m, 0);
    const int32_t base = static_cast<int32_t>(FUN_005bb0a0_CallVt19(P(m), vt, P(edb)));
    const int32_t d = key - base;
    const int64_t prod = static_cast<int64_t>(static_cast<int32_t>(0x92492493u)) * static_cast<int64_t>(d);
    const int32_t hi = static_cast<int32_t>(prod >> 32);
    int32_t t = (hi + d) >> 6;
    t = t + static_cast<int32_t>(static_cast<uint32_t>(t) >> 31) + 1;
    h2::wr<uint16_t>(self, 0x5E, static_cast<uint16_t>(t));
    return static_cast<uint32_t>(prod);
}

} // namespace h2::impl

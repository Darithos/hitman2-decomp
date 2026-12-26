// ZInputActions::CheckActionCheat(name, arg2) -- 0x00409320 (ZInputActions vtable 0x0063B758, slot 15 at 0x0063B794) -- like CheckAction(name) but only when the cheat flag
// byte [g_pSysInterface+0x7B6] is set.
//
//   uint32_t __thiscall ZInputActions_CheckActionCheat_00409320(ZInputActions* this, const char* name, void* unused);   // RET 8; EAX: see below
//
// sys = g_pSysInterface;                                          // global POINTER 0x006A8C64, read unchecked
// if (sys->cheatFlag /* byte [+0x7B6] */ == 0) return (sys & ~0xFF);      // `xor al,al` with EAX = the global's value (the pointer): only AL is written!
// base = this->vf20(name);                    // slot 0x50 = 0x00409060 (RET 4); EAX at the call = `name` (`mov eax,[esp+8]` is the last write)
// return this->vf11(base, 0);                 // slot 0x2C = 0x004093A0 (RET 8); EAX at the call = base; pushes 0 then base
//
// EAX at the RET: path 1 = the pointer in g_pSysInterface with its low byte cleared; path 2 = the slot-11 result (0x004093A0 writes only AL on several paths, so bits 8..31 are the EAX it
// was called with = base). The second stack argument of this function is never read.
// Globals: 0x006A8C64 read (pointer) -> byte [+0x7B6] read. Calls: both vcalls go through the naked thunks (CallThisEax1 / CallThisEax2).
// Limit: 0x004093A0 -> 0x00409B10 `and eax,ebx` ORs the CALLER'S EBX into bits 8..31 on a recursive chain; a C++ body cannot hand the caller's EBX on.
// Decided from the asm: __thiscall, 2 stack arguments, RET 8.
// Verified in the function lab (tests/lab/ZInputActions_CheckActionCheat_00409320.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push a1 ; call fn   -- an original __thiscall method with ONE stack argument (RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZInputActions_CheckActionCheat_00409320_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
// the same with TWO stack arguments (RET 8): push a2, push a1 (a1 is the first C argument of the callee)
__declspec(naked) uint32_t __stdcall ZInputActions_CheckActionCheat_00409320_CallThisEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  edx, [esp + 12]            // fn
        mov  ecx, [esp + 16]            // ecxv
        mov  eax, [esp + 20]            // eaxIn
        call edx
        ret  20
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZInputActions_CheckActionCheat_00409320(void* self, void* /*edx*/, const void* name, void* /*unused*/) {
    const void* const sys = h2::gp(0x006A8C64);
    if (rd<uint8_t>(sys, 0x7B6) == 0) return u32(sys) & 0xFFFFFF00u;
    const uint32_t base = ZInputActions_CheckActionCheat_00409320_CallThisEax1(rd<uint32_t>(rdp(self, 0), 20u * 4u), u32(self), u32(name), u32(name));   // call [vt+0x50], EAX = name
    return ZInputActions_CheckActionCheat_00409320_CallThisEax2(rd<uint32_t>(rdp(self, 0), 11u * 4u), u32(self), base, base, 0u);                            // vtable re-read; call [vt+0x2C]
}

} // namespace h2::impl

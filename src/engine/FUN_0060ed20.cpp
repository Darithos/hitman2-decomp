// FUN_0060ed20 -- 0x0060ED20 -- ZCollisionBox (PS2 twin GetStrips): ask the renderer-side object g_pSysInterface->0x18A0->0x1C to do vf33(this, [this+4], [this+8], this+0xC, this+0x30, this+0x3C, a1, 0).
//
//   uint32_t __thiscall FUN_0060ed20(void* this, uint32_t a1);        // RET 4; EAX = whatever the virtual call leaves in EAX (see below)
//
//   sys = [0x006643D8] -> [sys]            // 0x006643D8 is a .rdata constant holding 0x006A8C64 = &g_pSysInterface; the code reads the global through it. Here: h2::gp(0x006A8C64)
//   o1  = [sys + 0x18A0] ; o2 = [o1 + 0x1C] ; vt = [o2]
//   o2.vf33(this, [this+4], [this+8], this+0xC, this+0x30, this+0x3C, a1, 0)        // call [vt+0x84] ; 8 stack arguments (all 8 pushes belong to this one call: it is the only call of the
//                                                                                    // function), the callee pops them (RET 0x20: arity from the push count; the receiver class is not in
//                                                                                    // data/vtables_raw.json, so its slot target could not be read); ECX = o2
//   return (the callee's EAX)
//
// Callee-EAX rule: the virtual callee's result reaches EAX untouched and the receiver is a pointer loaded from a global (any class): the call goes through a naked preload thunk
// that enters the callee with the original's EAX (= this, from `mov eax,ecx` at entry; none of the instructions up to the call writes EAX) and the lab mock is a naked pass-through that
// sometimes returns its entry EAX.
// Slot: 0x84 / 4 = 33 relative to the pointer stored at [o2+0] (the receiver's real vtable start is unknown: no constructor of this class is in the known tables).
// Verified in the function lab (tests/lab/FUN_0060ed20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// __stdcall(obj, eaxIn, a1..a8): ECX = obj, EAX = eaxIn, EDX = vtable; push a8 .. a1; call [edx+0x84]; the callee pops the 8 arguments (0x20), we pop our 10 (0x28).
__declspec(naked) uint32_t __stdcall F0ed20_Call33(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        push dword ptr [esp + 40]
        call dword ptr [edx + 0x84]
        ret  40
    }
}
} // namespace

uint32_t __fastcall FUN_0060ed20(void* self, void* /*edx*/, uint32_t a1) {
    const void* const sys = h2::gp(0x006A8C64);
    const void* const o1 = h2::rdp(sys, 0x18A0);
    void* const o2 = h2::rdp(o1, 0x1C);
    const uint32_t t = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t arg2 = h2::rd<uint32_t>(self, 4);
    const uint32_t arg3 = h2::rd<uint32_t>(self, 8);
    return F0ed20_Call33(o2, t, t, arg2, arg3, t + 0xC, t + 0x30, t + 0x3C, a1, 0u);
}

} // namespace h2::impl

// FUN_00411ea0 -- 0x00411EA0 -- method of the class with vtable 0x0063BC38 (slot 5; data xref 0x0063BC4C, also called by 0x0041187C): run 0x00410350, and when the "enabled" byte at this+0x3C,
// the system-interface flag at g_pSysInterface+0x61 and the byte at this+0x45 are all non-zero, call the imported CP5DLL::P5_SetMouseState(0, 1) on the sub-object at this+0x3D and clear
// the dword at this+0x46.
//
//   uint32_t __thiscall FUN_00411ea0(void* this);   // plain RET; EAX is partial on most paths: see below
//
//   r = 0x00410350(this);                                   // __thiscall, no stack argument, plain RET; EAX at the call = the CALLER's EAX (entryEax)
//   if (this[0x3C] == 0) return (r & 0xFFFFFF00);            // `mov al,[esi+0x3c]` : EAX = r with AL replaced by the byte (0)
//   sys = [0x006A8C64];                                      // g_pSysInterface (POINTER, read unchecked); `mov eax,[0x006a8c64]` : EAX = sys
//   if (sys[0x61] == 0) return sys;                          // `mov cl,[eax+0x61]` leaves EAX = sys
//   b = this[0x45];  eax = (sys & 0xFFFFFF00) | b;           // `mov al,[esi+0x45]`
//   if (b == 0) return eax;                                  // = sys & 0xFFFFFF00
//   r = ((void (__thiscall*)(void*, int, unsigned)) [0x0063B1E4])(this + 0x3D, 0, 1);   // IAT slot of ?P5_SetMouseState@CP5DLL@@QAEXHI@Z: __thiscall, 2 stack args (RET 8, from the mangled name)
//   this[0x46] = 0;                                          // dword store
//   return r;                                                // EAX = the import's result (a void function: whatever it leaves; with EAX preloaded to `eax` above)
//
// Callee-EAX (R1): 0x00410350 has paths that return without writing EAX (all of its optional children null), so it is called with EAX preloaded = entryEax (naked thunk, ECX = this). The
// import call is made through the IAT slot at 0x0063B1E4 read with h2::g (the loader fills it in the game; the lab test patches it to a mock) via a naked thunk loading ECX = this+0x3D and
// EAX = the value the original holds (`(sys & ~0xFF) | b`); an import returning void leaves EAX as the callee's code left it, which we pass through unchanged.
// Verified in the function lab (tests/lab/FUN_00411ea0.cpp), full EAX compared; global 0x006A8C64 is a declared pointer fixture; the real import code is NOT run in the lab (mocked through
// the patched IAT slot). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx   -- an original __thiscall callee without stack arguments that may return without writing EAX.
__declspec(naked) uint32_t __stdcall EA0_CallThisEax0(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// mov ecx,ecxv ; mov eax,eaxIn ; push b ; push a ; call fn        -- a __thiscall callee with two stack arguments (callee pops 8)
__declspec(naked) uint32_t __stdcall EA0_CallThisEax2(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call edx
        ret  20
    }
}
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_00411ea0(void* self, uint32_t entryEax) {
    const uint32_t r0 = EA0_CallThisEax0(h2::resolveCall(0x00410350), self, entryEax);
    if (h2::rd<uint8_t>(self, 0x3C) == 0) return r0 & 0xFFFFFF00u;
    const void* const sys = h2::gp(0x006A8C64);
    if (h2::rd<uint8_t>(sys, 0x61) == 0) return A(sys);
    const uint32_t b = h2::rd<uint8_t>(self, 0x45);
    const uint32_t eax = (A(sys) & 0xFFFFFF00u) | b;
    if (b == 0) return eax;
    const uint32_t fn = h2::g<uint32_t>(0x0063B1E4);                  // the IAT slot of CP5DLL::P5_SetMouseState
    const uint32_t r = EA0_CallThisEax2(fn, static_cast<uint8_t*>(self) + 0x3D, eax, 0u, 1u);
    h2::wr<uint32_t>(self, 0x46, 0u);
    return r;
}

} // namespace h2::impl

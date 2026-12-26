// ZWINDOWS vtable slot 183 -- 0x004BDEC0 -- convert a geometry reference to an object pointer and hand it to this.vf184.
//
//   uint32_t __thiscall ZWINDOWS_vf183(ZWINDOWS* this, uint32_t ref);                       // RET 4; EAX = the vf184 result
//
// p = 0x00424330([g_pSysInterface]->0x98 /*ECX*/, ref);        // GeomRefToPtr, __thiscall, 1 stack arg; full-EAX writer (0, or [eax+0x54])
// return this.vf184(p);                                         // vtable +0x2E0, 1 stack arg (RET 4); EAX = the callee's result
// Callee-EAX: vf184 goes through a preload thunk (CallV1: ECX = this, EAX = p (the 0x00424330 result is still in EAX), EDX = the vtable pointer); the lab mock is a naked EAX pass-through.
// Global read: 0x006A8C64 (pointer, read once). Verified in the function lab (tests/lab/ZWINDOWS_vf183.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = this, eax = eaxIn, edx = edxIn, one stack argument (callee pops it: RET 4)
__declspec(naked) uint32_t __stdcall Vf183_CallV1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a) {
    __asm {
        push dword ptr [esp + 20]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        mov  edx, [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZWINDOWS_vf183(void* self, void* /*edx*/, uint32_t ref) {
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t p = h2::callThis<uint32_t>(0x00424330, eng, ref);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);                                          // mov edx,[esi]
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x2E0);
    return Vf183_CallV1(fn, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)), p, vt, p);
}

} // namespace h2::impl

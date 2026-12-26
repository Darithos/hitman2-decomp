// ZWINOBJ vtable slot 131 -- 0x004BAD80 -- unless the engine is loading: run the child object's 0x005BBFA0 update, then tail-jump to 0x005BBC80.
//
//   uint32_t __thiscall ZWINOBJ_vf131(ZWINOBJ* this);    // plain RET; EAX = see "EAX AT THE RET"
//
//   sys = [0x006A8C64];                                  // g_pSysInterface (read once)
//   r   = 0x0041CBC0(sys->0x98);                         // IsLoading: `mov al,[ecx+0xBAA]; ret` - writes AL ONLY (the engine object is ECX)
//   if (AL(r) != 0) return r;                            // jnz -> pop esi; ret
//   r = 0x005BBFA0(this->0x8, 0x20000000, 0);            // __thiscall, RET 8 (two stack arguments: first 0x20000000, second 0)
//   return 0x005BBC80(this->0x8);                        // tail `jmp`: this->0x8 RE-READ after the call above; __thiscall, no stack argument
//
// EAX AT THE RET (CALLEE-EAX): IsLoading writes only AL, so the original's early-exit EAX is (sys & 0xFFFFFF00) | AL (sys = the loaded global pointer: `mov eax,[0x006A8C64]` is the
// last write of EAX before the call). 0x005BBFA0 and 0x005BBC80 write the full EAX on every path (tools/audit_callee_eax.py: not leaky), but every call goes through a naked helper that
// loads EAX like the original (the previous call's result; sys for IsLoading) so a leaky callee would behave identically; the result of the tail target is returned.
// The tail jump became a call whose result is returned (RET 0, no stack argument).
// Global read: 0x006A8C64 (once). UNCHECKED BY THE LAB: the real callees (all mocked) and their effect on the child object at this+8.
// Verified in the function lab (tests/lab/ZWINOBJ_vf131.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx, fn ; mov ecx, ecxv ; mov eax, eaxIn ; call edx   -- an original __thiscall callee with NO stack argument (RET 0) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZWINOBJ_vf131_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// same with TWO stack arguments (the callee pops them: RET 8). a is the first argument (lowest address), b the second.
__declspec(naked) uint32_t __stdcall ZWINOBJ_vf131_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a, uint32_t b) {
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
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZWINOBJ_vf131(void* self, void* /*edx*/) {
    const void* const sys = h2::gp(0x006A8C64);
    uint32_t r = ZWINOBJ_vf131_CallEax0(h2::resolveCall(0x0041CBC0), P(h2::rdp(sys, 0x98)), P(sys));
    if ((r & 0xFFu) != 0u) return r;
    r = ZWINOBJ_vf131_CallEax2(h2::resolveCall(0x005BBFA0), P(h2::rdp(self, 0x8)), r, 0x20000000u, 0u);
    return ZWINOBJ_vf131_CallEax0(h2::resolveCall(0x005BBC80), P(h2::rdp(self, 0x8)), r);
}

} // namespace h2::impl

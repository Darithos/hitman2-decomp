// ZWINGROUP vtable slot 173 -- 0x004BAD20 -- unless the engine is loading: run the child group's 0x005BBFA0 update with the engine's min/max lock held, then 0x005BBC80.
//
//   uint32_t __thiscall ZWINGROUP_vf173(ZWINGROUP* this);    // plain RET; EAX = see "EAX AT THE RET"
//
//   sys = [0x006A8C64];                                      // g_pSysInterface (read three times: before the first call, before 0x0041CDB0 and before the tail call)
//   eng = sys->0x98;                                         // the engine object (ECX of the three 0x0041Cxxx calls)
//   r   = 0x0041CBC0(eng);                                   // IsLoading: `mov al,[ecx+0xBAA]; ret` - writes AL ONLY
//   if (AL(r) != 0) return r;                                // jnz -> pop esi; ret
//   r = 0x005BBFA0(this->0x8, 0x20000000, 0);                // __thiscall, RET 8 (two stack arguments: first 0x20000000, second 0)
//   r = 0x0041CDB0(eng');                                    // UnlockMinMax: `dec [ecx+0xBB3]; ret` (writes no EAX); eng' re-read from the global AFTER the call above
//   r = 0x005BBC80(this->0x8);                               // this->0x8 re-read; __thiscall, no stack argument
//   return 0x0041CDA0(eng'');                                // tail jump (`jmp`): LockMinMax `inc [ecx+0xBB3]; ret` (writes no EAX); eng'' re-read from the global
//
// EAX AT THE RET (CALLEE-EAX): 0x0041CBC0, 0x0041CDB0 and 0x0041CDA0 never write EAX beyond AL (or at all), so the original's EAX flows through them: at the IsLoading call EAX = sys
// (`mov eax,[0x006A8C64]`); at each later call EAX = the previous call's result (only ECX loads sit between the calls); the function returns whatever 0x0041CDA0 leaves, i.e. the result of
// 0x005BBC80 (the early-exit path returns IsLoading's EAX: (sys & 0xFFFFFF00) | AL). Every call goes through a naked helper that loads EAX (and ECX, and the stack arguments) like the
// original; 0x005BBFA0 and 0x005BBC80 are not leaky (tools/audit_callee_eax.py) but get the same preload for free.
// Globals: 0x006A8C64 (g_pSysInterface, three separate accessor reads, as in the original). The tail jump became a call whose result is returned (RET 0, no stack argument).
// UNCHECKED BY THE LAB: the real callees (all mocked), their effect on [engine+0xBAA]/[engine+0xBB3] (min/max lock counter) and on the child group at this+8.
// Verified in the function lab (tests/lab/ZWINGROUP_vf173.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx, fn ; mov ecx, ecxv ; mov eax, eaxIn ; call edx   -- an original __thiscall callee with NO stack argument (RET 0) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZWINGROUP_vf173_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// same with TWO stack arguments (the callee pops them: RET 8). a is the first argument (lowest address), b the second.
__declspec(naked) uint32_t __stdcall ZWINGROUP_vf173_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a, uint32_t b) {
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

uint32_t __fastcall ZWINGROUP_vf173(void* self, void* /*edx*/) {
    const void* const sys = h2::gp(0x006A8C64);
    uint32_t r = ZWINGROUP_vf173_CallEax0(h2::resolveCall(0x0041CBC0), P(h2::rdp(sys, 0x98)), P(sys));
    if ((r & 0xFFu) != 0u) return r;
    r = ZWINGROUP_vf173_CallEax2(h2::resolveCall(0x005BBFA0), P(h2::rdp(self, 0x8)), r, 0x20000000u, 0u);
    r = ZWINGROUP_vf173_CallEax0(h2::resolveCall(0x0041CDB0), P(h2::rdp(h2::gp(0x006A8C64), 0x98)), r);
    r = ZWINGROUP_vf173_CallEax0(h2::resolveCall(0x005BBC80), P(h2::rdp(self, 0x8)), r);
    return ZWINGROUP_vf173_CallEax0(h2::resolveCall(0x0041CDA0), P(h2::rdp(h2::gp(0x006A8C64), 0x98)), r);
}

} // namespace h2::impl

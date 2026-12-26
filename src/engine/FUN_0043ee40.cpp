// FUN_0043ee40 -- 0x0043EE40 -- the game's `operator delete`: release a block through the engine's allocator object, vtable slot 5.
//
//   uint32_t __cdecl FUN_0043ee40(void* p);     // plain RET, the caller pops (`push p ; call 0x0043EE40 ; pop ecx` / `add esp,4`); ECX/EDX are not read
//
//   alloc = [ [g_pSysInterface + 0x98] + 4 ];     // g_pSysInterface = global POINTER at 0x006A8C64 (never null here: the original does not test it)
//   return alloc.vf5(p);                          // call [vtable + 0x14], __thiscall, 1 stack argument, the callee pops it (RET 4: the original's plain RET after one push needs that)
//
// EAX AT THE RET: the result of the virtual call (nothing follows it). The receiver's class is not known (it is an allocator object reached through the engine object), so it may return
// without writing EAX; the original has EAX = p at the call (`mov eax,[esp+4]` right before `push eax ; call`). The call therefore goes through a naked preload thunk (ECX, EAX = p, the
// stack argument), and the lab mock sometimes returns its entry EAX untouched.
// Convention decided from the callers: 0x0062C025 (`mov eax,[ebp+8] ; push eax ; call ; pop ecx`) and ~ZTemplate/~ZInstance (`push esi ; call ; add esp,4`): __cdecl, one argument.
// Verified in the function lab (tests/lab/FUN_0043ee40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall FUN_0043ee40_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
inline uint32_t u32(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __cdecl FUN_0043ee40(uint32_t p) {
    void* sys = h2::gp(0x006A8C64);
    void* engine = h2::rdp(sys, 0x98);
    void* alloc = h2::rdp(engine, 4);
    const uint32_t fn = h2::rd<uint32_t>(h2::rdp(alloc, 0), 0x14);
    return FUN_0043ee40_CallEax1(fn, u32(alloc), p, p);              // EAX at the call = p
}

} // namespace h2::impl

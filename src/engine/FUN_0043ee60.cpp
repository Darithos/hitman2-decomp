// FUN_0043ee60 -- 0x0043EE60 -- the game's tagged `operator new(size, tag)`: allocate through the engine's allocator object, vtable slot 4, passing both arguments.
//
//   uint32_t __cdecl FUN_0043ee60(uint32_t size, uint32_t tag);     // plain RET, the caller pops (`push tag ; push size ; call 0x0043EE60 ; add esp,8`); ECX/EDX are not read
//
//   alloc = [ [g_pSysInterface + 0x98] + 4 ];     // g_pSysInterface = global POINTER at 0x006A8C64 (never null here: the original does not test it)
//   return alloc.vf4(size, tag);                  // call [vtable + 0x10], __thiscall, 2 stack arguments pushed tag first (so size is the first argument), the callee pops them (RET 8)
//
// EAX AT THE RET: the result of the virtual call. The receiver class is unknown, so the call goes through a naked preload thunk (ECX, EAX = size: the original's EAX at the call is
// `mov eax,[esp+8]` after the first push = the first argument = size, then the two stack arguments); the lab mock sometimes returns its entry EAX untouched.
// Convention decided from the callers (Z2DOBJ_create 0x0042CDD7 `push eax ; push 0x19 ; call ; add esp,8`, ZAllocMany_create, ...): __cdecl, two arguments.
// Verified in the function lab (tests/lab/FUN_0043ee60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// push a2 ; push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with TWO stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall FUN_0043ee60_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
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

uint32_t __cdecl FUN_0043ee60(uint32_t size, uint32_t tag) {
    void* sys = h2::gp(0x006A8C64);
    void* engine = h2::rdp(sys, 0x98);
    void* alloc = h2::rdp(engine, 4);
    const uint32_t fn = h2::rd<uint32_t>(h2::rdp(alloc, 0), 0x10);
    return FUN_0043ee60_CallEax2(fn, u32(alloc), size, size, tag);   // EAX at the call = size
}

} // namespace h2::impl

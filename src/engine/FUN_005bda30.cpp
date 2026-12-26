// FUN_005bda30 -- 0x005BDA30 -- ZBaseGeom::operator delete(void* p): hand the geometry object to the geometry manager for release. A __cdecl free function.
//
//   uint32_t __cdecl FUN_005bda30(void* p);        // plain RET, the CALLER pops p (callers: `push p ; call ; add esp,4`); EAX = the manager call's result (see below)
//
//   resource = *(uint8_t*)(p + 0x59);                                              // `mov cl,[eax+0x59]` first
//   sys = [[0x006643D8]];  edb = [sys + 0x98];  m = [edb + 4];                     // 0x006643D8: .rdata cell holding 0x006A8C64 (&g_pSysInterface); m = the geometry manager (vtable 0x0063F598)
//   return resource == 0 ? m.vf6(p) : m.vf8(p);                                    // `mov edx,[ecx] ; push eax ; jz ... call [edx+0x18]` / `call [edx+0x20]`: __thiscall, ONE stack argument (RET 4)
//
// Convention: the original reads its argument at [esp+4] without ECX, and its last instructions are `call [edx+n] ; ret` with the callee popping the copy it pushed, so the caller's own argument stays:
// __cdecl (existing callers: src/items/ZItem_vf185.cpp `0x005BDA30.cdecl(p)`; the PS2 twin ZBaseGeom::operator delete(void*) agrees).
// CALLEE-EAX: EAX at the call is p. Slot 6 of the manager class (vtable 0x0063F598) is 0x004280D0 (RET 4: ends with the result of 0x005BBFA0 or of the allocator's slot 18) and slot 8 is 0x00428EB0 (RET 4,
// several paths: some end with EAX from earlier instructions); neither is proven to write EAX on every path, and the receiver is a loaded pointer, so the call goes through a naked thunk that loads ECX (= m),
// EAX (= p) and EDX (= the vtable) like the original, and the lab mocks pass the entry EAX through half of the time.
// Globals: 0x006643D8 is .rdata (constant, read with g<>); g_pSysInterface 0x006A8C64 is read once (pointer fixture in the lab test).
// Verified in the function lab (tests/lab/FUN_005bda30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; push a ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it: RET 4)
__declspec(naked) uint32_t __stdcall FUN_005bda30_CallThis1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        push dword ptr [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __cdecl FUN_005bda30(void* p) {
    const uint8_t resource = h2::rd<uint8_t>(p, 0x59);
    const void* const sys = h2::gp(h2::g<uint32_t>(0x006643D8));
    const void* const edb = h2::rdp(sys, 0x98);
    const void* const m = h2::rdp(edb, 4);
    const uint32_t vt = h2::rd<uint32_t>(m, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), resource != 0 ? 0x20u : 0x18u);
    return FUN_005bda30_CallThis1(fn, P(m), P(p), vt, P(p));
}

} // namespace h2::impl

// Routine_ZCAMERA_ZHM2ScopeCamera -- 0x004F31A0 (ZCAMERA vtable thunk) -- ask the scene object for a helper with `this`, run 0x004F31D0 on the helper and return it.
//
//   uint32_t __thiscall Routine_ZCAMERA_ZHM2ScopeCamera(ZCAMERA* this);      // plain RET, no stack arguments; EAX = the virtual method's result (kept in ESI by the original)
//
// recv = [[0x006A8C64] + 0x98] + 4;                 // g_pSysInterface (pointer global, read unchecked) -> engine object -> sub-object
// r    = recv.vf17(this);                           // vtable +0x44, __thiscall, ONE stack argument (RET 4): `push ecx` = the entry ECX
// 0x004F31D0(r);                               // __thiscall (ECX = r), no stack args; its result is dropped (`mov eax,esi`)
// return r;
//
// Callee-EAX: recv is a pointer loaded from memory (any class), and its slot-17 method may return without writing EAX. The original has EAX = recv at the call
// (`mov eax,[edx+4]` ... `mov ecx,eax`), so then r = recv. The call therefore goes through a naked thunk that preloads ECX = EAX = recv like the original.
// 0x004F31D0's EAX never reaches the result (the function ends in `mov eax,esi`).
// Global read: 0x006A8C64 (pointer; the test gives it the ready-made sysif fixture).
// Verified in the function lab (tests/lab/Routine_ZCAMERA_ZHM2ScopeCamera.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall Routine_ZCAMERA_ZHM2ScopeCamera_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall Routine_ZCAMERA_ZHM2ScopeCamera(void* self, void* /*edx*/) {
    const void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const void* const recv = h2::rdp(engine, 4);
    const uint32_t vt = h2::rd<uint32_t>(recv, 0);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x44);
    const uint32_t r = Routine_ZCAMERA_ZHM2ScopeCamera_CallEax1(fn, ptrBits(recv), ptrBits(recv), ptrBits(self));
    h2::callThis<uint32_t>(0x004F31D0, reinterpret_cast<const void*>(static_cast<uintptr_t>(r)));
    return r;
}

} // namespace h2::impl

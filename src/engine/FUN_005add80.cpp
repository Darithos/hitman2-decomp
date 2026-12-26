// FUN_005add80 -- 0x005ADD80 -- destructor body of the 3-field object of FUN_005add00: reset the vtable and release the buffer at this+4 through the game allocator (timeslicing.h).
//
//   uint32_t __thiscall FUN_005add80(void* this);      // plain RET, no stack argument; the vtable stored is 0x0065EF70
//
//   this[0] = 0x0065EF70 ;
//   p = this[4] ; if (p == 0) return ;                                   // EAX NOT written: the CALLER's EAX comes back (entryEax)
//   a = *(void**)[0x006643CC] ;                                          // [0x006643CC] is a .rdata pointer to the global allocator pointer (0x006A8C58); read as that global
//   if (a != 0) return a->vtable[3](p) ;                                 // `call [edx+0xC]` __thiscall, 1 stack argument (the callee pops it: this function ends in a plain RET), EAX = the callee's, entry EAX = a
//   return CRT_free(p) ;                                                 // `call 0x005A0D12` __cdecl (`pop ecx` after), EAX at entry = 0 (the test just showed a == 0)
// EAX AT THE RET (callee-EAX rule): both calls are made through naked preload thunks that enter the callee with the EAX the original has (a resp. 0); the CRT free returns
// without writing EAX for p == 0 (not reachable here) and the virtual target is any allocator class.
// Verified in the function lab (tests/lab/FUN_005add80.cpp; pass-through mocks, EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- an allocator slot: __thiscall, 1 stack argument popped by the callee (RET 4).
__declspec(naked) uint32_t __stdcall FUN_005add80_CallVirtEax(uintptr_t fn, uint32_t ecxv, uint32_t arg, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 16]
        push dword ptr [esp + 12]
        call edx
        ret  16
    }
}
// push arg ; mov eax, eaxIn ; call fn ; pop ecx   -- the CRT free: __cdecl, 1 argument, caller cleans up.
__declspec(naked) uint32_t __stdcall FUN_005add80_CallCdeclEax(uintptr_t fn, uint32_t arg, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  eax, [esp + 12]
        push dword ptr [esp + 8]
        call edx
        pop  ecx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_005add80(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x0065EF70u);
    const uint32_t p = h2::rd<uint32_t>(self, 4);
    if (p == 0) return entryEax;
    const uint32_t cell = h2::g<uint32_t>(0x006643CC);                 // .rdata: the address of the allocator-pointer global
    const uint32_t a = h2::g<uint32_t>(cell);                          // the allocator object (the original reads it unchecked as `mov eax,[eax]`)
    if (a != 0) {
        const void* vt = h2::rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), 0);
        return FUN_005add80_CallVirtEax(h2::rd<uint32_t>(vt, 0xC), a, p, a);
    }
    return FUN_005add80_CallCdeclEax(h2::resolveCall(0x005A0D12), p, 0u);
}

} // namespace h2::impl

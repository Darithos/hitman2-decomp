// FUN_005b3f90 -- 0x005B3F90 -- destructor body: run 0x005B3FD0 on this, then destroy and free the object pointed to by [this] (when non-null).
//
//   uint32_t __thiscall FUN_005b3f90(void* this);                    // plain RET, no stack argument (callers 0x00407B70 in FUN_00407af0: `mov ecx,edi ; call`, EAX unused there; 0x005B5E13; two SEH handlers)
//
//   r = 0x005B3FD0(this);                               // __thiscall, no stack argument, plain RET; its first instruction writes EAX (`mov eax,[ebp]` after saving), so the entry EAX never survives
//   o = [this];                                         // re-read AFTER the call
//   if (o == 0) return r;                               // EAX = the result of 0x005B3FD0
//   0x005CCF70(o);                                      // __thiscall, no stack argument, plain RET (a sub-object destructor); its result is overwritten
//   cell = [0x006643CC];                                // .rdata = the ADDRESS of the allocator global 0x006A8C58
//   a = [cell];
//   return a ? a->vf3(o) : 0x005A0D12(o);               // operator_delete inlined: slot 3 (RET 4, ECX = a, EDX = its vtable, EAX = cell) or the CRT free (__cdecl; ECX = 0 = a, EAX = cell)
//
// EAX AT THE RET (CALLEE-EAX): the free routine's result; both free routines may leave EAX alone, and the original's EAX at the call is `cell` (`mov eax,[0x6643CC]`), so both calls go
// through naked thunks that load ECX, EAX (= cell) and EDX (= the vtable) like the original (ZWINOBJSPRITEHOLDER_vf025's helpers).
// Globals: 0x006A8C58 (read, a pointer; declared in the lab test as a pointer global).
// Verified in the function lab (tests/lab/FUN_005b3f90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; eax = eaxIn ; edx = edxv ; push a ; call fn   -- an original __thiscall callee with ONE stack argument (it pops it: RET 4), entered like the original's virtual call.
__declspec(naked) uint32_t __stdcall FUN_005b3f90_CallThis1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        push dword ptr [esp + 20]
        call dword ptr [esp + 8]
        ret  20
    }
}
// ecx = ecxv ; eax = eaxIn ; push a ; call fn ; add esp,4   -- an original __cdecl callee with ONE stack argument (the caller removes it).
__declspec(naked) uint32_t __stdcall FUN_005b3f90_CallCdecl1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        push dword ptr [esp + 16]
        call dword ptr [esp + 8]
        add  esp, 4
        ret  16
    }
}
inline uint32_t P(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall FUN_005b3f90(void* self, void* /*edx*/) {
    const uint32_t r = h2::callThis<uint32_t>(0x005B3FD0, self);
    const void* const obj = h2::rdp(self, 0);
    if (obj == nullptr) return r;
    h2::callThis<uint32_t>(0x005CCF70, obj);
    const uint32_t cell = h2::g<uint32_t>(0x006643CC);
    const void* const alloc = h2::gp(cell);
    if (alloc != nullptr) {
        const uint32_t vt = h2::rd<uint32_t>(alloc, 0);
        const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0xC);
        return FUN_005b3f90_CallThis1(fn, P(alloc), cell, vt, P(obj));
    }
    return FUN_005b3f90_CallCdecl1(h2::resolveCall(0x005A0D12), 0u, cell, P(obj));
}

} // namespace h2::impl

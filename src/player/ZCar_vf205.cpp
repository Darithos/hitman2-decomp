// ZCar_vf205 -- ZCar vtable slot 205 -- 0x005919E0 -- look a name up through the helper object at g_pSysInterface+0x189C and hand the result to this->vf176.
//
//   uint32_t __thiscall ZCar_vf205(ZCar* this);          // plain RET, no stack arguments; EAX = see below
//
// h = [0x006A8C64]->0x189C;                         // g_pSysInterface (pointer global, read unchecked) -> helper object, may be NULL
// if (!h) return 0;                                 // xor eax,eax: the full EAX
// r = h.vf24([this+0xEA], 0x696364);                 // vtable +0x60, __thiscall, 2 stack args (RET 8): C args (id, address of the global string 0x696364)
// return this.vf176(r);                             // vtable +0x2C0 of THIS (its vtable pointer is read before the first call, like EDI), 1 stack arg; the LAST call: EAX stays
//
// EAX AT THE RET: 0, or the result of the vf176 call untouched. Callee-EAX: both calls are virtual methods that may return without writing EAX (h is a loaded
// pointer: any class). The original has EAX = [this+0xEA] at the first call and EAX = the first result at the second, so both calls go through naked thunks that
// preload ECX and EAX (the lab mocks sometimes return their entry EAX or change only AL, so the test fails without the thunks).
// Global read: 0x006A8C64 (pointer). Address-of: 0x696364 (a string in .data, passed as the second argument).
// Verified in the function lab (tests/lab/ZCar_vf205.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// push a1 ; push a0 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with TWO stack arguments (a0 = first C argument) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZCar_vf205_CallEax2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1) {
    __asm {
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- the same with ONE stack argument
__declspec(naked) uint32_t __stdcall ZCar_vf205_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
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
uint32_t slotFn(uint32_t vtable, unsigned byteOff) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vtable)), byteOff); }
} // namespace

uint32_t __fastcall ZCar_vf205(void* self, void* /*edx*/) {
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x189C);
    if (!helper) return 0u;
    const uint32_t id = h2::rd<uint32_t>(self, 0xEA);
    const uint32_t vtHelper = h2::rd<uint32_t>(helper, 0);
    const uint32_t vtThis = h2::rd<uint32_t>(self, 0);
    const uint32_t r = ZCar_vf205_CallEax2(slotFn(vtHelper, 0x60), ptrBits(helper), id, id, ptrBits(h2::gaddr(0x00696364)));
    return ZCar_vf205_CallEax1(slotFn(vtThis, 0x2C0), ptrBits(self), r, r);
}

} // namespace h2::impl

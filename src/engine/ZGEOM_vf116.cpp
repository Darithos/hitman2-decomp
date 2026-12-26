// ZGEOM vtable slot 116 -- 0x0043E8B0 -- if this's class flags intersect `mask`, make sure the object `other` knows this geometry: `if (!other->vf10(ref(this))) other->vf1(ref(this))`.
//
//   uint32_t __thiscall ZGEOM_vf116(void* this, void* other, uint32_t mask);        // RET 8
//
// cls = *(this + 0x0C);                                          // class-info block (pointer, used unchecked)
// if ((*(uint32_t*)(cls + 0x23) & mask) == 0) return cls;        // test [eax+0x23],ecx ; jz ret: EAX = cls (the dword loaded at the entry), NOT a boolean
// eng = *(*(uint32_t*)0x006A8C64 + 0x98);                        // g_pSysInterface (global POINTER, read twice: once per ref() computation) -> engine object
// r0 = callThis(0x00424310, eng, this);                          // GeomPtrToRef: __thiscall, 1 stack argument (RET 4: it ends in `jmp 0x004283E0`, RET 4, non-leaky)
// r = other->vf10(r0);                                           // vtable +0x28, 1 stack argument; EAX at the call = r0 (the last thing in EAX); the vtable pointer is read BEFORE the call
// if (r) return r;                                               // jnz: EAX = r (nonzero)
// eng = *(*(uint32_t*)0x006A8C64 + 0x98);                        // global read again
// vt = *(uint32_t*)other;                                        // mov ebx,[esi]: read BEFORE the second GeomPtrToRef call
// r1 = callThis(0x00424310, eng, this);
// return vt->vf1(other, r1);                                     // vtable +0x04, 1 stack argument; EAX at the call = r1
//
// EAX AT THE RET: cls on the first exit; otherwise the result of the last virtual call on `other` (class unknown: any class that has these slots). Both calls are made with EAX = the preceding
// GeomPtrToRef result (r0 resp. r1), so a callee that returns without writing all of EAX hands that back: both go through a naked helper that loads ECX and EAX like the original.
// 0x00424310 itself writes the whole EAX (tail jump to 0x004283E0, statically non-leaky: tools/audit_callee_eax.py), so a plain callThis is exact for it.
// Not checked by the lab: the real callees (mocked); EDX at the vf10/vf1 entry (the original's EDX = the vtable pointer for vf10, a leftover for vf1; the helper's = the function pointer).
// Verified in the function lab (tests/lab/ZGEOM_vf116.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov edx, fn ; mov ecx, ecxv ; mov eax, eaxIn ; call edx   -- a __thiscall virtual method with ONE stack argument whose result is used (it may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZGEOM_vf116_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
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
uintptr_t slotFn(uint32_t vt, unsigned byteOff) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), byteOff); }
} // namespace

uint32_t __fastcall ZGEOM_vf116(void* self, void* /*edx*/, void* other, uint32_t mask) {
    void* const cls = h2::rdp(self, 0xC);
    if ((h2::rd<uint32_t>(cls, 0x23) & mask) == 0u) return ptrBits(cls);
    void* eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t r0 = h2::callThis<uint32_t>(0x00424310, eng, ptrBits(self));
    const uint32_t vt = h2::rd<uint32_t>(other, 0);
    const uint32_t r = ZGEOM_vf116_CallEax1(slotFn(vt, 0x28), ptrBits(other), r0, r0);
    if (r) return r;
    eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t vtb = h2::rd<uint32_t>(other, 0);
    const uint32_t r1 = h2::callThis<uint32_t>(0x00424310, eng, ptrBits(self));
    return ZGEOM_vf116_CallEax1(slotFn(vtb, 0x04), ptrBits(other), r1, r1);
}

} // namespace h2::impl

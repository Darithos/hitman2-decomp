// ZGEOM vtable slot 19 (also 111's target) -- 0x0043BEA0 -- copy the heap-block field from the sibling geometry `src` into this's data block and run the follow-up virtuals.
//
//   uint32_t __thiscall ZGEOM_vf019(void* this, void* src);        // RET 4; EAX = 0 (src has no data block) or the result of the last virtual call
//
// this.vf18();                                                   // vtable +0x48 (0x0043BDC0 family), no argument, result dead
// if (!*(src + 0x10)) return 0;                                  // jz: EAX = 0
// this.vf17();                                                   // vtable +0x44, no argument, result dead (EDX = [esi] re-read)
// *(*(this + 0x10) + 0x0C) = *(*(src + 0x10) + 0x0C);            // the copied dword (the `src` block is read through [edi+0x10] again, this's block through [esi+0x10])
// v = *(*(this + 0x10) + 0x0C);                                  // re-read after the store
// if (v) {
//     e = *(*(*0x006A8C64 + 0x98) + 0x1C47);                     // UNALIGNED dword of the engine object; g_pSysInterface is a global POINTER, used unchecked
//     inHeap = (v >= e) && e && (v < e + (*(e - 8) & 0x1FFFFFFF));          // cmp/jc, test/jz, then the header word at e-8 (read only when e != 0 and v >= e)
//     if (!inHeap) [0x006A8C58]->vf45(v);                        // vtable +0xB4 of the allocator-like global object (pointer global), 1 argument, result dead
// }
// r = this.vf57(src);                                            // mov eax,[esi]; push edi; call [eax+0xE4]: EAX at the call = the vtable pointer (this)
// return this.vf1(src);                                          // mov edx,[esi]; push edi; call [edx+4]: EAX at the call = r (the vf57 result)
//
// EAX AT THE RET: 0 on the early exit, otherwise the result of the last call (slot 1 of this) with the callee-EAX rule: BOTH the vf57 call and the vf1 call go through a naked helper that loads
// ECX and the EAX the original has at the call (vf57: the vtable pointer; vf1: the vf57 result), so any chain of partial-EAX targets reproduces the original's EAX (the targets are in the
// receiver's own class hierarchy: `this`). The vf18/vf17/vf45 results are dead (overwritten by the following `mov eax,..`).
// Not checked by the lab: the real callees (mocked); EDX at the vf57 / vf1 entry (the original has `mov edx,[esi]` for vf1 only; the helper loads the function pointer).
// Verified in the function lab (tests/lab/ZGEOM_vf019.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov edx, fn ; mov ecx, ecxv ; mov eax, eaxIn ; call edx   -- a __thiscall virtual method with ONE stack argument whose result is used (it may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZGEOM_vf019_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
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

uint32_t __fastcall ZGEOM_vf019(void* self, void* /*edx*/, void* src) {
    h2::vcall<uint32_t>(self, 18);
    if (h2::rd<uint32_t>(src, 0x10) == 0u) return 0u;
    h2::vcall<uint32_t>(self, 17);
    const uint32_t copied = h2::rd<uint32_t>(h2::rdp(src, 0x10), 0x0C);
    h2::wr<uint32_t>(h2::rdp(self, 0x10), 0x0C, copied);
    const uint32_t v = h2::rd<uint32_t>(h2::rdp(self, 0x10), 0x0C);
    if (v != 0u) {
        const uint32_t e = h2::rd<uint32_t>(h2::rdp(h2::gp(0x006A8C64), 0x98), 0x1C47);
        bool outside;
        if (v < e) outside = true;
        else if (e == 0u) outside = true;
        else outside = !(v < (h2::rd<uint32_t>(reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(e)) - 8, 0) & 0x1FFFFFFFu) + e);
        if (outside) h2::vcall<uint32_t>(h2::gp(0x006A8C58), 45, v);
    }
    const uint32_t vt1 = h2::rd<uint32_t>(self, 0);
    const uint32_t r57 = ZGEOM_vf019_CallEax1(slotFn(vt1, 0xE4), ptrBits(self), vt1, ptrBits(src));
    const uint32_t vt2 = h2::rd<uint32_t>(self, 0);
    return ZGEOM_vf019_CallEax1(slotFn(vt2, 0x04), ptrBits(self), r57, ptrBits(src));
}

} // namespace h2::impl

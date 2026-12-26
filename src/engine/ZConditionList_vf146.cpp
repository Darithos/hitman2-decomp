// ZConditionList vtable slot 146 -- 0x0046C050 -- count the sub-entries of every entry of the list at this->0x18.
//
//   uint32_t __thiscall ZConditionList_vf146(ZConditionList* this);          // plain RET; EAX = the count (full EAX)
//
// n = 0;  L = this->0x18;  if (!L) return 0;
// L->vf18(&c1);                                               // vtable +0x48, 1 stack arg (the address of a local dword), result ignored
// e = this->0x18->vf20(&c1);                                  // vtable +0x50 (this->0x18 re-read), 1 stack arg; returns the entry; c1 != 0 while entries remain
// if (!c1) return 0;
// do {
//     obj = 0x00424330([0x006A8C64]->0x98, e);                // GeomRefToPtr (__thiscall RET 4, writes the whole EAX); g_pSysInterface is a global POINTER read unchecked
//     c2 = obj->8;                                            // (obj is dereferenced unchecked)
//     if (c2) do { obj->vf21(&c2); ++n; } while (c2);         // vtable +0x54 on obj, 1 stack arg (the address of a SECOND local dword)
//     e = this->0x18->vf20(&c1);                              // again, this->0x18 re-read
// } while (c1);
// return n;
//
// EAX AT THE RET: `mov eax,ebx` (the count). Callee-EAX: the result `e` of the vtable +0x50 call is used (as the argument of 0x00424330) and the class of this->0x18 is unknown, so both
// calls go through a naked thunk that preloads ECX and EAX like the original: EAX = the vtable pointer (`mov eax,[ecx]`) for the first call, EAX = the address of c1 (`lea eax,[esp+0x10]`
// just before the push) for the call at the end of the loop body. The other virtual calls' results are dead. 0x00424330 -> 0x00428470 writes EAX first thing.
// Original frame: `sub esp,0x10`; c2 is the lowest local (esp0-0x10), c1 the next one (esp0-0xC), 8 more bytes above it; the cells are written by the callees (4 bytes each).
// Global read: 0x006A8C64 (pointer, once per entry). Verified in the function lab (tests/lab/ZConditionList_vf146.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument whose result is used (it may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZConditionList_vf146_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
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
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
} // namespace

uint32_t __fastcall ZConditionList_vf146(void* self, void* /*edx*/) {
    volatile uint32_t frame[4];                                          // sub esp,0x10: frame[0] = c2 (esp0-0x10), frame[1] = c1 (esp0-0xC)
    frame[0] = 0;
    frame[1] = 0;
    const uint32_t c2p = ptrBits(const_cast<uint32_t*>(&frame[0]));
    const uint32_t c1p = ptrBits(const_cast<uint32_t*>(&frame[1]));
    uint32_t n = 0;
    void* list = h2::rdp(self, 0x18);
    if (!list) return 0u;
    h2::vcall<uint32_t>(list, 18, c1p);
    list = h2::rdp(self, 0x18);
    uint32_t e = ZConditionList_vf146_CallEax1(slotFn(list, 20), ptrBits(list), h2::rd<uint32_t>(list, 0), c1p);
    if (frame[1] == 0) return 0u;
    do {
        const void* const geo = h2::rdp(h2::gp(0x006A8C64), 0x98);
        void* const obj = reinterpret_cast<void*>(static_cast<uintptr_t>(h2::callThis<uint32_t>(0x00424330, geo, e)));
        frame[0] = h2::rd<uint32_t>(obj, 8);
        if (frame[0] != 0) {
            do {
                h2::vcall<uint32_t>(obj, 21, c2p);
                ++n;
            } while (frame[0] != 0);
        }
        list = h2::rdp(self, 0x18);
        e = ZConditionList_vf146_CallEax1(slotFn(list, 20), ptrBits(list), c1p, c1p);
    } while (frame[1] != 0);
    return n;
}

} // namespace h2::impl

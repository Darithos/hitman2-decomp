// ZConditionList vtable slot 157 -- 0x0046BA90 -- find the first entry of the list at this->0x18 whose name equals the argument (case-insensitive) and return its reference.
//
//   uint32_t __thiscall ZConditionList_vf157(ZConditionList* this, const char* name);      // RET 4; EAX = the entry's first dword, or 0
//
// L = this->0x18;  if (!L) return 0;
// L->vf18(&cursor);                                          // vtable +0x48, 1 stack arg (the address of a local dword: the iteration cursor), result ignored
// e = this->0x18->vf21(&cursor);  while (e) {                // vtable +0x54 (re-reads this->0x18 each time), 1 stack arg; returns the next entry or 0
//     geo = [0x006A8C64]->0x98;                              // g_pSysInterface (global POINTER, used unchecked), read once per entry
//     obj = 0x00424330(geo, e->0);                           // GeomRefToPtr, __thiscall RET 4 (writes the whole EAX on every path)
//     if (obj && 0x00619070(obj->4, name) != 0) { next } else if (!obj) { next } else return e->0;   // __strcmpi (__cdecl, 2 args); 0 = equal
//     e = this->0x18->vf21(&cursor);
// }
// return 0;
// i.e. an entry whose object does not resolve (obj == 0) is skipped; a resolved entry matches when its name (obj->4) is equal to `name` ignoring case.
//
// EAX AT THE RET: `mov eax,[esi]` (the entry's first dword, re-read) on a match, `xor eax,eax` otherwise (full EAX).
// Callee-EAX: the vtable +0x54 call's result is the entry pointer ESI; the class of this->0x18 is unknown, so the call goes through a naked thunk preloading ECX and EAX
// like the original (EAX = the vtable pointer, loaded by `mov eax,[ecx]`, for the first call; EAX = the cursor address, `lea eax,[esp+0xc]`, for the calls at the end of the loop body). 0x00424330 -> 0x00428470 writes EAX first thing; 0x00619070 writes all of EAX.
// Original frame: `sub esp,0xC`; the cursor is the lowest local (12 bytes of room up to the return address). The name is the argument slot (read once, before the loop).
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZConditionList_vf157.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push a1 ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument whose result is used (it may return without writing EAX)
__declspec(naked) uint32_t __stdcall ZConditionList_vf157_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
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

uint32_t __fastcall ZConditionList_vf157(void* self, void* /*edx*/, uint32_t name) {
    volatile uint32_t frame[3];                                          // sub esp,0xC: frame[0] = the cursor (written by the callees)
    frame[0] = 0;
    const uint32_t cursor = ptrBits(const_cast<uint32_t*>(&frame[0]));
    void* list = h2::rdp(self, 0x18);
    if (!list) return 0u;
    h2::vcall<uint32_t>(list, 18, cursor);
    list = h2::rdp(self, 0x18);
    uint32_t e = ZConditionList_vf157_CallEax1(slotFn(list, 21), ptrBits(list), h2::rd<uint32_t>(list, 0), cursor);
    while (e != 0) {
        const uint32_t ref = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(e)), 0);
        const void* const geo = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t obj = h2::callThis<uint32_t>(0x00424330, geo, ref);
        if (obj != 0) {
            const uint32_t str = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(obj)), 4);
            const uint32_t cmp = h2::callCdecl<uint32_t>(0x00619070, str, name);
            if (cmp == 0) return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(e)), 0);
        }
        list = h2::rdp(self, 0x18);
        e = ZConditionList_vf157_CallEax1(slotFn(list, 21), ptrBits(list), cursor, cursor);                // `lea eax,[esp+0xc]` before the push: EAX = the cursor address
    }
    return 0u;
}

} // namespace h2::impl

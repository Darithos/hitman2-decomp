// CClothBundleControl_Init -- 0x004CC0A0 (clothbundle.cpp) -- walks the entry list at this+0x72 and, for every entry, resolves the entry's id through the engine object and calls virtual slot 5 of
// the entry's object.
//
//   uint32_t __thiscall CClothBundleControl_Init(void* this, uint32_t /*a1*/, uint32_t /*a2*/);   // RET 8 (both stack arguments are never read); EAX = 0 / the caller's EAX, see below
//
//   list = [this+0x72];  if (list == 0) return entryEax;                                          // the path never writes EAX: the caller's EAX comes back (entryEax)
//   list.vf18(&it);  e = [this+0x72].vf21(&it);                                                    // slots 18 (+0x48, begin) / 21 (+0x54, next entry): one argument = the 12-byte iterator local
//   while (e != 0) {  0x00424330([[g_pSysInterface]+0x98], [e]);                                   // __thiscall, ONE stack argument (the id), RET 4; result ignored
//                     [e+4].vf5();                                                                 // slot 5 (+0x14), no argument, on the object stored at e+4 (NOT the 0x424330 result); result ignored
//                     e = [this+0x72].vf21(&it);  }                                                // [this+0x72] RE-READ each round
//   return 0;                                                                                      // EAX = the last slot-21 result = 0
// Vtables: none stored here; slot numbers = (call offset)/4; receivers: the list object [this+0x72] (slots 18, 21) and the entry objects ([e+4], slot 5): "receiver unknown".
// Alignment filler inside the size: NOP at 0x004CC0CB (1 byte) and LEA ESP,[ESP] at 0x004CC0CC (4 bytes) before the loop label: not reproduced by this C++ version (the original executes them).
//
// EAX (callee-EAX rule): the slot-21 results reach EAX (and the loop test), so slots 18 / 21 are called through a naked thunk (VEax1) that enters the callee with the original's EAX: the vtable
// pointer [list] (`mov eax,[ecx]` right before the push). R2: `it` is 12 bytes (frame `sub esp,0xC`), volatile.
// Globals: g_pSysInterface 0x006A8C64 (pointer, re-read every round, unchecked).
// Verified in tests/lab/CClothBundleControl_Init.cpp.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, obj ; mov edx, [ecx] ; mov eax, eaxIn ; push arg ; call [edx + slotOff]   -- a virtual call with one stack argument (RET 4) that enters with the original's EAX.
__declspec(naked) uint32_t __stdcall CCBCI_VEax1(uint32_t /*obj*/, uint32_t /*slotOff*/, uint32_t /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        add  edx, [esp + 8]
        mov  eax, [esp + 16]
        push dword ptr [esp + 12]
        call dword ptr [edx]
        ret  16
    }
}
inline uint32_t A(const volatile void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t __fastcall CClothBundleControl_Init(void* self, uint32_t entryEax, uint32_t /*a1*/, uint32_t /*a2*/) {
    volatile uint32_t it[3];                                        // the iterator local (12 bytes)
    const uint32_t list = h2::rd<uint32_t>(self, 0x72);
    if (list == 0u) return entryEax;
    CCBCI_VEax1(list, 0x48, A(it), h2::rd<uint32_t>(P(list), 0));
    const uint32_t list2 = h2::rd<uint32_t>(self, 0x72);
    uint32_t e = CCBCI_VEax1(list2, 0x54, A(it), h2::rd<uint32_t>(P(list2), 0));
    while (e != 0u) {
        h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), h2::rd<uint32_t>(P(e), 0));
        h2::vcall<uint32_t>(h2::rdp(P(e), 4), 5);
        const uint32_t list3 = h2::rd<uint32_t>(self, 0x72);
        e = CCBCI_VEax1(list3, 0x54, A(it), h2::rd<uint32_t>(P(list3), 0));
    }
    return e;
}

} // namespace h2::impl

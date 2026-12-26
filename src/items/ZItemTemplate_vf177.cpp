// ZItemTemplate vtable slot 177 -- 0x00472F40 -- for every entry of the list at this+0x70 whose key equals the one `obj` reports, refresh the geometry it references.
//
//   uint32_t __thiscall ZItemTemplate_vf177(ZItemTemplate* this, ZEntity* obj);          // RET 4; EAX = see below
//
// obj->vf34(0x006872B0 /*address of a global*/, &A);                          // vtable +0x88, 2 stack args (RET 8); EAX at the call = obj's vtable pointer; A = out dword (frame +0)
// list = this->0x70;  if (list == 0) return <EAX of that vf34 call>;
// list->vf18(&it);                                                            // vtable +0x48; it = 12-byte iterator (frame +4: the original's frame is 16 bytes, A then it)
// item = this->0x70->vf21(&it);                                               // vtable +0x54 (list re-read each time); EAX at the call = the list's vtable pointer
// while (item != 0) {
//     if (A == item->0) {                                                     // A is re-read from the frame every iteration
//         g = 0x00424330([g_pSysInterface]->0x98, item->4);                   // GeomRefToPtr, __thiscall, 1 stack arg (full EAX on every path)
//         if (g == 0) { this->0x70->vf17(&it); }                              // vtable +0x44 (list re-read)
//         else {
//             d = g->vf58(0x006872A4 /*address of a global*/);                // vtable +0xE8, 1 stack arg; EAX at the call = g; d tested for 0 and used as an object
//             m = g->8;  keep = m->0x3C & 0x800000;                           // ECX = m is kept for both 0x005BBFA0 calls below
//             0x005BBFA0(m /*ECX*/, 0x800000, 0);                             // __thiscall, 2 stack args (RET 8), result ignored
//             if (d != 0) d->vf20(0x20, obj, (uint16_t)this->0x76);           // vtable +0x50, 3 stack args (RET 12); the middle argument is `mov edx,[esp+0x24]` = the incoming argument slot (obj)
//             0x005BBFA0(g->8 /*re-read*/, keep, 0x800000);
//         }
//     }
//     item = this->0x70->vf21(&it);
// }
// return 0;
//
// EAX AT THE RET: 0 when the iteration ends (the vf21 result tested for 0), otherwise (list == 0) the EAX the first vf34 call left. vf34, vf21 and vf58 are virtual methods of unknown
// classes that may return without writing EAX; each of those calls goes through a naked thunk that preloads ECX and EAX like the original (EAX = the object's / the list's vtable pointer,
// resp. g for vf58). The lab mocks pass EAX through to prove it. 0x00424330 as everywhere (full EAX); 0x005BBFA0's result is ignored.
// (`mov edx,[esp+0x24]` after the three pushes is E+4 = the first argument slot, i.e. obj, NOT the iterator.)
// R2: the callee writes A and `it` into the original's 16-byte frame: a 16-byte local (volatile, the callees fill it) with the same layout.
// Global read: 0x006A8C64 (pointer, once per matching entry). Address-of: 0x006872A4, 0x006872B0. Verified in the function lab (tests/lab/ZItemTemplate_vf177.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ItemTemplateVf177_Call1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
// push a2 ; push a1 ; mov ecx,ecxv ; mov eax,eaxIn ; call fn   -- __thiscall virtual method with TWO stack arguments (RET 8)
__declspec(naked) uint32_t __stdcall ItemTemplateVf177_Call2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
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
uint32_t slotFn(const void* obj, unsigned slot) {
    return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4);
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
const void* bitsPtr(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
} // namespace

uint32_t __fastcall ZItemTemplate_vf177(void* self, void* /*edx*/, void* obj) {
    volatile uint32_t fr[4];                                                  // the original's 16-byte frame: A at +0, the iterator at +4
    const uint32_t ap = ptrBits(const_cast<uint32_t*>(&fr[0]));
    const uint32_t itp = ptrBits(const_cast<uint32_t*>(&fr[1]));
    const uint32_t first = ItemTemplateVf177_Call2(slotFn(obj, 34), ptrBits(obj), h2::rd<uint32_t>(obj, 0), ptrBits(h2::gaddr(0x006872B0)), ap);
    void* list = h2::rdp(self, 0x70);
    if (list == nullptr) return first;
    h2::vcall<uint32_t>(list, 18, itp);
    list = h2::rdp(self, 0x70);
    uint32_t item = ItemTemplateVf177_Call1(slotFn(list, 21), ptrBits(list), h2::rd<uint32_t>(list, 0), itp);
    while (item != 0) {
        if (fr[0] == h2::rd<uint32_t>(bitsPtr(item), 0)) {
            const uint32_t ref = h2::rd<uint32_t>(bitsPtr(item), 4);
            const uint32_t g = h2::callThis<uint32_t>(0x00424330, h2::rdp(h2::gp(0x006A8C64), 0x98), ref);
            if (g == 0) {
                list = h2::rdp(self, 0x70);
                h2::vcall<uint32_t>(list, 17, itp);
            } else {
                const uint32_t d = ItemTemplateVf177_Call1(slotFn(bitsPtr(g), 58), g, g, ptrBits(h2::gaddr(0x006872A4)));
                void* const m = h2::rdp(bitsPtr(g), 8);
                const uint32_t keep = h2::rd<uint32_t>(m, 0x3C) & 0x800000u;
                h2::callThis<uint32_t>(0x005BBFA0, m, 0x800000u, 0u);
                if (d != 0) {
                    const uint32_t word = h2::rd<uint16_t>(self, 0x76);
                    h2::vcall<uint32_t>(bitsPtr(d), 20, 0x20u, ptrBits(obj), word);
                }
                h2::callThis<uint32_t>(0x005BBFA0, h2::rdp(bitsPtr(g), 8), keep, 0x800000u);
            }
        }
        list = h2::rdp(self, 0x70);
        item = ItemTemplateVf177_Call1(slotFn(list, 21), ptrBits(list), h2::rd<uint32_t>(list, 0), itp);
    }
    return 0u;
}

} // namespace h2::impl

// ZPATHGROUP vtable slot 171 -- 0x0044B2F0 -- walk the list of the object at this+0x5C: ask each element's object (found through the helper at g_pSysInterface+0x98) to release itself (vf127(1)),
// then call vf3 of the list object.
//
//   uint32_t __thiscall ZPATHGROUP_vf171(ZPATHGROUP* this);            // plain RET; EAX = the result of the last call (vf3 of the list object), see below
//
// l = this->0x5C;                                                // list object of an unknown class (the original reads it unchecked at the end: a null l crashes there)
// if (l != 0) {
//     l.vf18(&it);                                               // vtable +0x48, 1 stack arg: iterator, a 12-byte local (the original's frame: sub esp,0xC)
//     e = this->0x5C.vf20(&it);                                  // vtable +0x50 (this->0x5C is RE-READ before each call), result = the element id
//     while (it.0 != 0) {                                        // dword 0 of the iterator after the call
//         o = 0x00424330([0x006A8C64]->0x98, e);                 // GeomRefToPtr, __thiscall, 1 stack arg; g_pSysInterface is a global POINTER, read once per element
//         if (o != 0) o.vf127(1);                                // vtable +0x1FC
//         e = this->0x5C.vf20(&it);
//     }
// }
// return this->0x5C.vf3();                                        // vtable +0xC, no args: `mov ecx,[this+0x5C]; mov eax,[ecx]; call [eax+0xC]`
// EAX AT THE RET (callee-EAX): the result of that last call. Slot 3 has the target 0x005ADF70 which returns without writing EAX, so EAX is then the vtable pointer the original loaded just before
// the call (EAX at the call): a naked thunk preloads ECX and EAX (see src/engine/ConstrainedParticleSystem_DeleteConsoleCommand.cpp); the lab mock returns its entry EAX unchanged sometimes.
// The other callees: the vf20 result is used as a value (the element id) and slots 18 / 20 / 127 have no leaky target (audit); 0x00424330 (-> 0x00428470) writes all of EAX on both paths.
// Global read: 0x006A8C64 (pointer, read once per element). Verified in the function lab (tests/lab/ZPATHGROUP_vf171.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,fn ; mov ecx,ecxv ; mov eax,eaxIn ; call edx   -- a __thiscall virtual method with NO stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZPATHGROUP_vf171_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZPATHGROUP_vf171(void* self, void* /*edx*/) {
    alignas(4) uint8_t it[12];                                   // sub esp,0xC: the callees may write the whole 12 bytes
    void* l = h2::rdp(self, 0x5C);
    if (l != nullptr) {
        h2::vcall<uint32_t>(l, 18, static_cast<void*>(it));
        l = h2::rdp(self, 0x5C);
        uint32_t e = h2::vcall<uint32_t>(l, 20, static_cast<void*>(it));
        while (h2::rd<uint32_t>(it, 0) != 0u) {
            const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
            void* const o = h2::callThis<void*>(0x00424330, helper, e);
            if (o != nullptr) h2::vcall<uint32_t>(o, 127, 1u);
            l = h2::rdp(self, 0x5C);
            e = h2::vcall<uint32_t>(l, 20, static_cast<void*>(it));
        }
    }
    l = h2::rdp(self, 0x5C);
    const uint32_t vt = h2::rd<uint32_t>(l, 0);                  // mov eax,[ecx]: EAX at the call
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0xC);
    return ZPATHGROUP_vf171_CallEax0(static_cast<uintptr_t>(fn), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(l)), vt);
}

} // namespace h2::impl

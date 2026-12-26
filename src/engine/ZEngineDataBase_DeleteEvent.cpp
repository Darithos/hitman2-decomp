// ZEngineDataBase::DeleteEvent -- 0x00422880 -- notify and destroy an event object, then tell the database's list owner.
//
//   uint32_t __thiscall ZEngineDataBase_DeleteEvent(ZEngineDataBase* this, ZGEOM* owner /*param_1, may be 0*/, ZEventBase* ev /*param_2*/);   // RET 8; EAX: see below
//
// if (owner == 0) { if (ev != 0) owner = ev->0x62; else goto L_cb; }            // `ev` NULL with `owner` NULL falls through to the dereference of ev below: it faults in the game (page 0)
// if (ev != 0 && !(ev->8 & 0x100) && ev->0x20 != 0)                             // (`test al,4; jnz` and `test eax,eax; jz` together are just "ev->0x20 != 0")
//     ev.vf20(4, 0, 0);                                                         // `call [eax+0x50]`, __thiscall, 3 stack arguments (pushed 0,0,4), RET 0xC, result dead
// if (owner != 0) owner.vf80(ev);                                               // `call [edx+0x140]`, 1 stack argument, RET 4, result dead
// L_cb:
// if (ev->0x28 == 0) {                                                          // unaligned dword reads/writes throughout (0x62, 0x6A, 0x3F, 0x2B, 0x43)
//     p = ev->0x6A;                                                             // EAX = p from here on
//     if (p != 0 && p->0x3F != 0) {
//         if (!(p->0x2B & 0x800)) return p;                                     // jz 0x42290A: EAX = p
//         if (--p->0x43 != 0) return p;                                         // jnz 0x42290A: EAX = p
//         p->0x3F = 0;
//     }
// }
// r = ev.vf1(0);                                                                // `mov eax,[esi]; push 0; call [eax+4]` (scalar-deleting destructor), RET 4
// return this->4.vf18(ev);                                                      // `mov ecx,[ebx+4]; mov edx,[ecx]; push esi; call [edx+0x48]`, RET 4: EAX = its EAX, entry EAX = r
//
// EAX AT THE RET (callee-EAX): either `p` (the early exits, a plain load), or the result of the vf18 call, whose entry EAX is the result of the vf1 call, whose entry EAX is the event's vtable
// pointer (`mov eax,[esi]`). Both receivers are loaded pointers (any class), so both calls go through naked thunks preloading ECX/EDX/EAX like the original (EDX = the receiver's vtable for
// vf18; for vf1 the original's EDX is whatever the earlier calls left: unspecified, the caller's EDX is passed). The lab mocks are naked pass-throughs that return their entry EAX.
// Arities come from the call sites (3 / 1 / 1 / 1 pushes with no `add esp` after the calls).
// NOT driven by the lab: `owner == 0 && ev == 0` (the original dereferences ev at +0x28 with ev = 0: an access violation in the game; page 0 cannot be mapped in the lab).
// No globals. Verified in the function lab (tests/lab/ZEngineDataBase_DeleteEvent.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; edx = edxv ; eax = eaxIn ; push a1 ; call fn      (__thiscall virtual method with ONE stack argument, RET 4; may hand EAX back untouched)
__declspec(naked) uint32_t __stdcall DeleteEvent_VCall1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1) {
    __asm {
        push dword ptr [esp + 20]       // a1
        mov  ecx, [esp + 12]            // ecxv
        mov  edx, [esp + 20]            // edxv
        mov  eax, [esp + 16]            // eaxIn
        call dword ptr [esp + 8]        // fn
        ret  20
    }
}
uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* ptr(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
} // namespace

uint32_t __fastcall ZEngineDataBase_DeleteEvent(void* self, void* edx, void* owner, void* ev) {
    void* edi = owner;
    const bool direct = (owner == nullptr && ev == nullptr);               // jz 0x4228CB: straight to the dereference of ev
    if (!direct) {
        if (edi == nullptr) edi = h2::rdp(ev, 0x62);
        if (ev != nullptr) {
            uint32_t eax = h2::rd<uint32_t>(ev, 8);
            if ((eax & 0x100u) == 0) {                                     // test ah,1
                eax = h2::rd<uint32_t>(ev, 0x20);
                if ((eax & 4u) != 0 || eax != 0) h2::vcall<uint32_t>(ev, 20, 4u, 0u, 0u);
            }
        }
        if (edi != nullptr) h2::vcall<uint32_t>(edi, 80, bits(ev));
    }
    if (h2::rd<uint32_t>(ev, 0x28) == 0) {
        const uint32_t p = h2::rd<uint32_t>(ev, 0x6A);
        if (p != 0) {
            void* const pp = ptr(p);
            if (h2::rd<uint32_t>(pp, 0x3F) != 0) {
                if ((h2::rd<uint32_t>(pp, 0x2B) & 0x800u) == 0) return p;      // test ch,8
                const uint32_t n = h2::rd<uint32_t>(pp, 0x43) - 1u;
                h2::wr<uint32_t>(pp, 0x43, n);
                if (n != 0) return p;
                h2::wr<uint32_t>(pp, 0x3F, 0u);
            }
        }
    }
    const uint32_t vt1 = h2::rd<uint32_t>(ev, 0);
    const uint32_t r = DeleteEvent_VCall1(h2::rd<uint32_t>(ptr(vt1), 4), bits(ev), vt1, bits(edx), 0u);
    void* const obj = h2::rdp(self, 4);
    const uint32_t vt2 = h2::rd<uint32_t>(obj, 0);
    return DeleteEvent_VCall1(h2::rd<uint32_t>(ptr(vt2), 0x48), bits(obj), r, vt2, bits(ev));
}

} // namespace h2::impl

// ZPlayer vtable slot 364 -- 0x0045EDA0 -- "update hands": ask the two hand items (this->vf311 / this->vf310) whether their slot-203 objects report 0/1 through vf196, switch both items with
// vf211(0/1), then register a ZMsg through the scene COM and hand the resulting id to this->vf71, finally call the helper 0x0045ED70.
//
//   uint32_t __thiscall ZPlayer_vf364(ZPlayer* this);          // plain RET; EAX = the result of 0x0045ED70 (a full write: it starts with `mov ecx,[esi+..]; mov eax,[ecx]`)
//
// this->vf314(3);                                              // [this]+0x4E8, RET 4, result ignored
// A = this->vf311();  B = this->vf310();                       // 0x4DC / 0x4D8 (ZLNKWHANDS: both write EAX fully: 0 or an object pointer)
// if (A && B) {
//     a = A->vf203();   [EAX = B at the call]                  // 0x32C, RET 0; the result is used as an object pointer
//     p = a->vf196();   [EAX = a]                              // 0x310, RET 0; compared with 0 / 1 (full EAX)
//     b = B->vf203();   [EAX = [B] = B's vtable pointer]
//     q = b->vf196();   [EAX = b]
//     if ((p == 0 || p == 1) && (q == 0 || q == 1)) { A->vf211(1); B->vf211(1); this->vf315(3); }     // 0x34C / 0x34C / 0x4EC, each RET 4, results ignored
//     else                                                    { A->vf211(0); B->vf211(0); }
// }
// com = 0x00422270([[0x006A8C64] + 0x98]);                      // `lea eax,[ecx+0x1C4B]` (full write): the scene COM
// uint32_t local = 0;                                          // the original's only stack slot (the `push ecx` slot): 4 bytes
// com->vf34(0x00686370 /*address of a .data string*/, &local); // [com]+0x88, RET 8, result ignored
// if (local != 0) {
//     engine = [[0x006A8C64] + 0x98];                          // g_pSysInterface is RE-READ
//     vt = [this];                                             // kept in EBX across the next call (NOT re-read)
//     r = 0x004206E0(engine, 0x0068635C, 0, 0x00686234, 0x592);   // RegisterZMsg, __thiscall RET 0x10 (4 args); EAX = r, the full EAX is passed on
//     vt[0x11C/4](this, local, r, 0);                          // RET 0xC: the 5th `push 0` of the original (pushed first) is its third argument
// }
// return 0x0045ED70(this);                                     // __thiscall, RET 0
//
// Callee-EAX: the results of vf311 / vf310 (ZLNKWHANDS, single target) and of 0x422270 / 0x4206E0 are written in full on every path. The results of vf203 and vf196 are used as pointers /
// compared with 0 and 1 and the receivers are unknown classes: some of their implementations return without writing EAX (e.g. slot 196 of ZItemContainer: `mov al,1; ret`), so those
// four calls go through a naked preload thunk with EAX exactly as the original has it at each call site (see the comments in the code). The calls whose results are ignored are plain.
// Global read: 0x006A8C64 (pointer, read twice). Verified in the function lab (tests/lab/ZPlayer_vf364.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method without stack arguments that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZPlayer_vf364_CallEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov edx, [esp + 4]
        mov ecx, [esp + 8]
        mov eax, [esp + 12]
        call edx
        ret 12
    }
}
uintptr_t ZPlayer_vf364_slotFn(uint32_t obj, unsigned slot) {
    const void* o = reinterpret_cast<const void*>(static_cast<uintptr_t>(obj));
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(o, 0))), slot * 4));
}
} // namespace

uint32_t __fastcall ZPlayer_vf364(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(self, 0x4E8 / 4, 3u);
    const uint32_t edi = h2::vcall<uint32_t>(self, 0x4DC / 4);
    const uint32_t ebx = h2::vcall<uint32_t>(self, 0x4D8 / 4);
    if (edi != 0 && ebx != 0) {
        const void* const A = reinterpret_cast<const void*>(static_cast<uintptr_t>(edi));
        const void* const B = reinterpret_cast<const void*>(static_cast<uintptr_t>(ebx));
        // A->vf203(): EAX = EBX at the call.  The result is the receiver of the next call: mov edx,[eax]; mov ecx,eax; call [edx+0x310] (EAX = ECX = the object).
        const uint32_t a = ZPlayer_vf364_CallEax0(ZPlayer_vf364_slotFn(edi, 0x32C / 4), edi, ebx);
        const uint32_t p = ZPlayer_vf364_CallEax0(ZPlayer_vf364_slotFn(a, 0x310 / 4), a, a);
        // B->vf203(): mov eax,[ebx] ; mov ecx,ebx ; call [eax+0x32c]: EAX = B's vtable pointer at the call.
        const uint32_t b = ZPlayer_vf364_CallEax0(ZPlayer_vf364_slotFn(ebx, 0x32C / 4), ebx, h2::rd<uint32_t>(B, 0));
        const uint32_t q = ZPlayer_vf364_CallEax0(ZPlayer_vf364_slotFn(b, 0x310 / 4), b, b);
        if ((p == 0 || p == 1) && (q == 0 || q == 1)) {
            h2::vcall<uint32_t>(A, 0x34C / 4, 1u);
            h2::vcall<uint32_t>(B, 0x34C / 4, 1u);
            h2::vcall<uint32_t>(self, 0x4EC / 4, 3u);
        } else {
            h2::vcall<uint32_t>(A, 0x34C / 4, 0u);
            h2::vcall<uint32_t>(B, 0x34C / 4, 0u);
        }
    }
    void* const engine = h2::rdp(h2::gp(0x006A8C64), 0x98);
    void* const com = h2::callThis<void*>(0x00422270, engine);
    uint32_t local = 0;
    h2::vcall<uint32_t>(com, 0x88 / 4, h2::gaddr(0x00686370), &local);
    const uint32_t loc = *reinterpret_cast<volatile uint32_t*>(&local);
    if (loc != 0) {
        void* const engine2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
        const uint32_t vt = h2::rd<uint32_t>(self, 0);
        const uint32_t r = h2::callThis<uint32_t>(0x004206E0, engine2, h2::gaddr(0x0068635C), 0u, h2::gaddr(0x00686234), 0x592u);
        const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x11C);
        reinterpret_cast<uint32_t(__thiscall*)(const void*, uint32_t, uint32_t, uint32_t)>(static_cast<uintptr_t>(fn))(self, loc, r, 0u);
    }
    return h2::callThis<uint32_t>(0x0045ED70, self);
}

} // namespace h2::impl

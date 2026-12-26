// FUN_0048bef0 -- 0x0048BEF0 -- actor-collision method (actorcollision.cpp): convert the owner pointer at this+0x6E to its handle form (the inlined ConvPtr), cache it at this+0xB2 when that is empty and
// pass it to a virtual method of the owner.
//
//   uint32_t __thiscall FUN_0048bef0(void* this, uint32_t arg);       // RET 4; EAX = the result of owner->vf71(...) (full EAX, callee-EAX rule)
//
//   o = [this+0x6E];
//   h = 0;
//   if (o != 0) {                                                     // ConvPtr(o), inlined, g = [0x006A8C58] (vtable 0x0063C158)
//       if (g->vf7(o) != 0) h = 0;                                    // slot 7 (0x1C), RET 4 (0x0041A6C0); EAX at the call = the vtable pointer; result only tested
//       else { g = [0x006A8C58] (RE-READ);
//              if (g->8 != 0 && g->0xC <= o && o < g->0x10) h = g->8(o);            // `mov ecx,esi ; call eax`, EAX = the pointer, no stack arg
//              else { if ([o-4] == 0) g->vf41(o); h = [o-4]; } }                      // slot 41 (0xA4), RET 4 (0x0041AC70), result ignored
//   }
//   if ([this+0xB2] == 0) [this+0xB2] = h;                            // test of the dword then the store
//   owner = [this+0x6E];                                              // RE-READ
//   return owner->vf71([this+0xB2] /*re-read*/, arg, h);              // slot 71 (0x11C), three pushed args (push h ; push arg ; push [this+0xB2]), pops 12 (RET 0xC); EAX at the call = [this+0xB2]
//
// Callee-EAX: slot 71 is called through a naked thunk with EAX = the freshly loaded [this+0xB2] (exactly the original's `mov eax,[edi+0xb2] ; push eax ; call [edx+0x11c]`); slot 7 and the `call eax`
// target likewise (EAX = vtable pointer / the pointer). The result of the slot-71 call IS the function's EAX; its mock is a naked pass-through.
// Mixed-pop check (rule (m)): slot 71 on the owner (an actor, the ZGEOM family): all 114 ZGEOM-family tables pop 3 (read with tools/audit_nested_args over data/classes.json; the one outlier,
// ZWINOBJSPRITEHOLDER, a UI object, pops 1) = the three pushes; slots 7 and 41 on g (vtable 0x0063C158) pop 4 each = one push each. Every push is consumed by its own call and the function ends in
// `pop edi ; pop esi ; ret 4` (sensitive): not a naked case. The `call eax` callee's convention is assumed (no stack arg, ECX = the object), as in ZAllocMany_vf190.
// Global: 0x006A8C58 (pointer, unchecked, read twice on the full path, none when [this+0x6E] == 0). x87: none. Callers: none direct (vtable slot only).
// Verified in the function lab (tests/lab/FUN_0048bef0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline void* F8B_P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
// mov ecx,obj ; mov eax,[ecx] ; push arg ; call [eax+0x1C]
__declspec(naked) uint32_t __stdcall F8B_CallSlot7(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x1C]
        ret  8
    }
}
// mov eax,fn ; mov ecx,arg ; call eax
__declspec(naked) uint32_t __stdcall F8B_CallFn(uint32_t /*fn*/, uint32_t /*ecx*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  ecx, [esp + 8]
        call eax
        ret  8
    }
}
// obj->vf71(b2, arg, conv) with EAX = b2 at the call:  mov ecx,obj ; mov edx,[ecx] ; push conv ; push arg ; mov eax,b2 ; push eax ; call [edx+0x11C]
__declspec(naked) uint32_t __stdcall F8B_CallSlot71(void* /*obj*/, uint32_t /*b2*/, uint32_t /*arg*/, uint32_t /*conv*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        mov  eax, [esp + 16]
        push eax
        call dword ptr [edx + 0x11C]
        ret  16
    }
}
} // namespace

uint32_t __fastcall FUN_0048bef0(void* self, void* /*edx*/, uint32_t arg) {
    const uint32_t o = h2::rd<uint32_t>(self, 0x6E);
    uint32_t h = 0u;
    if (o != 0u) {
        void* const g = h2::gp(0x006A8C58);
        if (F8B_CallSlot7(g, o) != 0u) {
            h = 0u;
        } else {
            void* const g2 = h2::gp(0x006A8C58);
            const uint32_t fn = h2::rd<uint32_t>(g2, 0x8);
            if (fn != 0u && h2::rd<uint32_t>(g2, 0xC) <= o && o < h2::rd<uint32_t>(g2, 0x10)) {
                h = F8B_CallFn(fn, o);
            } else {
                if (h2::rd<uint32_t>(F8B_P(o), static_cast<uintptr_t>(-4)) == 0u) h2::vcall<uint32_t>(g2, 41, o);
                h = h2::rd<uint32_t>(F8B_P(o), static_cast<uintptr_t>(-4));
            }
        }
    }
    if (h2::rd<uint32_t>(self, 0xB2) == 0u) h2::wr<uint32_t>(self, 0xB2, h);
    void* const owner = h2::rdp(self, 0x6E);
    const uint32_t b2 = h2::rd<uint32_t>(self, 0xB2);
    return F8B_CallSlot71(owner, b2, arg, h);
}

} // namespace h2::impl

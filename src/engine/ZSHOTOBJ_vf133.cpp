// ZSHOTOBJ vtable slot 133 -- 0x00486560 -- follow a chain of object lookups starting from the shot's item reference (this+0x30) and finish with a tail call of vf197 on the last object;
// any missing link gives 0.
//
//   uint32_t __thiscall ZSHOTOBJ_vf133(ZSHOTOBJ* this);        // plain RET (no stack arguments); EAX: see below
//
// o  = thiscall 0x00424330([[0x006A8C64] + 0x98], *(uint32_t*)(this + 0x30));   // engine lookup: __thiscall, ONE stack argument (RET 4, tail jmp 0x00428470); g_pSysInterface = global POINTER, unchecked
// if (!o)  return 0;
// r1 = o->vf177();             [EAX = o at the call]               // [vt]+0x2C4, __thiscall, NO stack argument (the `mov ecx,eax` keeps EAX = the receiver)
// if (!r1) return 0;
// r2 = r1->vf200(0);           [EAX = r1 at the call]              // [vt]+0x320, __thiscall, ONE stack argument (push 0)
// if (!r2) return 0;
// return r2->vf197();          [EAX = r2 at the call]              // TAIL JUMP [vt]+0x314 with ECX = r2, no stack argument (the target's plain RET is ours); the target's EAX is returned
// EAX AT THE RET: every failing exit ends in `xor al,al` with EAX already exactly 0 (the zero that failed the preceding `test eax,eax`), so the exits return a full 0; the tail returns the EAX of the
// vf197 target. The three receivers are unknown classes found through the lookups, so every virtual call goes through a naked preload thunk with EAX = ECX = the receiver pointer exactly like the
// original (callee-EAX rule: some candidate targets, e.g. 0x00403FE0 / 0x00404C80 / 0x004BEEB0 for slot 177 and 0x00403FE0 / 0x00456F50 / 0x00486160 for slot 197, return without writing EAX).
// ASSUMPTION the lab cannot check: the arities the original hard-wires (RET 0 for vf177 and vf197, RET 4 for vf200): the targets of these slots differ in RET n between unrelated classes
// (e.g. slot 197: ZItemContainer / ZPlayer RET 4, ZItemWeapon RET 0); the shot's item chain (ZItem family) fits RET 0 / RET 4 / RET 0, and the original has the same dependency.
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZSHOTOBJ_vf133.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, recv ; mov eax, recv ; call fn   -- a __thiscall virtual method with NO stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZSHOTOBJ_vf133_Call0(uintptr_t /*fn*/, uint32_t /*recv*/) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, ecx
        call edx
        ret  8
    }
}
// push arg ; mov ecx, recv ; mov eax, recv ; call fn   -- the same with ONE stack argument
__declspec(naked) uint32_t __stdcall ZSHOTOBJ_vf133_Call1(uintptr_t /*fn*/, uint32_t /*recv*/, uint32_t /*arg*/) {
    __asm {
        push dword ptr [esp + 12]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, ecx
        call edx
        ret  12
    }
}
uintptr_t slotFn(uint32_t obj, unsigned slot) {
    const uint32_t vt = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(obj)), 0);
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4));
}
} // namespace

uint32_t __fastcall ZSHOTOBJ_vf133(void* self, void* /*edx*/) {
    const uint32_t item = h2::rd<uint32_t>(self, 0x30);
    void* const sys = h2::gp(0x006A8C64);
    void* const engine = h2::rdp(sys, 0x98);
    const uint32_t o = h2::callThis<uint32_t>(0x00424330, engine, item);
    if (o == 0u) return 0u;
    const uint32_t r1 = ZSHOTOBJ_vf133_Call0(slotFn(o, 177), o);
    if (r1 == 0u) return 0u;
    const uint32_t r2 = ZSHOTOBJ_vf133_Call1(slotFn(r1, 200), r1, 0u);
    if (r2 == 0u) return 0u;
    return ZSHOTOBJ_vf133_Call0(slotFn(r2, 197), r2);
}

} // namespace h2::impl

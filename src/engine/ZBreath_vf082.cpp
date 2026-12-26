// ZBreath vtable slot 82 -- 0x0042D1F0 -- register a "breath" entry with the scene's CCom, then initialise the object's eight-entry pointer table.
//
//   uint32_t __thiscall ZBreath_vf082(ZBreath* this);          // plain RET, no stack arguments; EAX = the address of the function's own stack slot (see below)
//
// ref = [this+8];                                             // read BEFORE any call (kept in EBX)
// com = 0x00422270([0x006A8C64]->0x98);                       // GetSceneCom (__thiscall, `lea eax,[ecx+0x1C4B]`): the CCom pointer, kept in EDI
// vt  = [com];                                                // the vtable pointer is read BEFORE the next call (kept in EBP)
// geom = 0x00424300([0x006A8C64]->0x98 /*RE-READ*/, ref);         // GeomPtrToRef (__thiscall, RET 4: `mov ecx,[ecx+4]; jmp 0x00428370`, every exit of 0x00428370 is `ret 4`)
// vt[0x60/4](com, 0x00684B74 /*address of a global*/, geom, 0x10); // __thiscall, 3 stack args (last pushed = first C argument), result ignored. The `push 0x10` precedes the
//                                                                  //  0x00424300 call but is this call's third argument.
// 2026-11-18: nested-call arity corrected (tools/audit_nested_args.py): the push before the inner call is an argument of the OUTER call.
// [this+0x20] = this + 0x28;
// for (i = 0; i < 8; ++i) {                                   // ECX = 0,4,...,0x1C ; EAX = this+0x64+0x20*i ; EDX = this+0x148+0xC0*i ; EDI = this+0x748+0x180*i
//     [[this+0x20] + 4*i] = EAX-0x1C;   [EAX] = EDX;   [EAX-8] = EDI;   [EAX-4] = 0;       ([this+0x20] is RE-READ every iteration)
// }
// if (this+0x24 != &slot) [this+0x24] = 0;                    // `slot` = the dword the original reserved with `push ecx` (an artefact of an inlined constructor);
//                                                             //  the compare is against a STACK address, so it only holds for an object living on the stack
// return &slot;                                               // EAX = `lea eax,[esp+0x10]`: the address of that stack slot
//
// EAX AT THE RET: the original's last write to EAX is `lea eax,[esp+0x10]`, the address of its own `push ecx` slot, i.e. a stack address that depends on the caller's frame. It cannot be equal
// in the lab; ours returns the address of the equivalent local (`volatile uint32_t saved`, holding `this` like the pushed ECX). Callers of this virtual method cannot meaningfully use it.
// The callee results that matter are full-EAX writers: 0x00422270 is `lea eax,[ecx+0x1C4B]`; 0x00424300 jumps to 0x00428370 which writes EAX on every path (xor eax,eax / mov eax,ebx).
// Global read twice: 0x006A8C64 (pointer; the test gives it a mock block and sometimes changes it / its +0x98 field inside the first call to prove the re-reads).
// Verified in the function lab (tests/lab/ZBreath_vf082.cpp) except for the EAX stack address (see the test). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZBreath_vf082(void* self, void* /*edx*/) {
    volatile uint32_t saved = ptrBits(self);                                   // push ecx
    uint8_t* const s = static_cast<uint8_t*>(self);
    const void* const helper0 = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t ref = h2::rd<uint32_t>(self, 0x8);
    const void* const com = h2::callThis<const void*>(0x00422270, helper0);
    const void* const helper1 = h2::rdp(h2::gp(0x006A8C64), 0x98);             // re-read after the call
    const uint32_t vt = h2::rd<uint32_t>(com, 0);                              // before 0x00424300
    const uint32_t geom = h2::callThis<uint32_t>(0x00424300, helper1, ref);
    const uint32_t fn = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x60);
    reinterpret_cast<uint32_t(__thiscall*)(const void*, void*, uint32_t, uint32_t)>(static_cast<uintptr_t>(fn))(com, h2::gaddr(0x00684B74), geom, 0x10u);
    h2::wr<uint32_t>(self, 0x20, ptrBits(self) + 0x28);
    uint32_t edx = ptrBits(self) + 0x148;
    uint32_t edi = ptrBits(self) + 0x748;
    uint8_t* eax = s + 0x64;
    for (uint32_t ecx = 0; ecx < 0x20; ecx += 4) {
        const uint32_t ebp = h2::rd<uint32_t>(self, 0x20);
        h2::wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(ebp + ecx)), 0, ptrBits(eax) - 0x1C);
        h2::wr<uint32_t>(eax, 0, edx);
        h2::wr<uint32_t>(eax - 8, 0, edi);
        h2::wr<uint32_t>(eax - 4, 0, 0u);
        eax += 0x20;
        edx += 0xC0;
        edi += 0x180;
    }
    if (ptrBits(s + 0x24) != ptrBits(const_cast<uint32_t*>(&saved))) h2::wr<uint32_t>(self, 0x24, 0u);
#pragma warning(suppress : 4172)    // intentional: EAX is the address of the original's own stack slot
    return ptrBits(const_cast<uint32_t*>(&saved));
}

} // namespace h2::impl

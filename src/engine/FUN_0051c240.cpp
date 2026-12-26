// FUN_0051c240 -- 0x0051C240 -- zhitman2.cpp: stores the new mode `m` into [this+0x117C], looks up an engine object by a name constant and forwards a mode-dependent code to 0x00563760 on it.
//
//   uint32_t __thiscall FUN_0051c240(void* this, uint32_t m);   // RET 4
//
//   [this+0x117C] = m;   edb = [[0x006A8C64]+0x98];   obj = edb + 0x1C4B   (0x00422270: `lea eax,[ecx+0x1C4B]`, an embedded sub-object);
//   obj->vf34(0x0068F8AC, &out) (+0x88, 2 args; `out` starts as 0: the original uses its own argument slot);   out = 0x00424330(edb, out)  (GeomRefToPtr, thiscall, 1 arg);
//   bl = (uint8_t) 0x005287B0([this+0x108C])  (thiscall getter: `mov eax,[ecx+0x10] ; test ; setnz al`, the full EAX of its result is junk above AL);
//   switch (m) {                                   // jump table 0x0051C348: 0,4 -> L32E, 1 -> L2B0, 2 -> L2DA, 3 -> L304, default (m > 4) -> L336    (jump table -> switch)
//     case 1: r = 0x0051C410(this, 1);  arg = bl ? 5 : 1;   case 2: ... arg = bl ? 6 : 2;   case 3: ... arg = bl ? 7 : 3 and EAX = arg at the final call (the arm builds the argument in EAX);
//     case 0, 4: r = 0x0051C410(this, 0);  arg = 0;          default: r = EAX of the 0x005287B0 call; arg = 0 }
//   return 0x00563760(out, arg)  (thiscall on the object `out`, 1 arg, RET 4);
// EAX AT THE RET: the result of the last call 0x00563760, which is entered with the EAX the original had at that call (r = 0x0051C410's result in the cases, the 0x005287B0 result for m > 4): preloaded thunk F51c240_Call563760,
// the lab mock is a naked pass-through (callee-EAX rule). Convention: ECX = this (moved to ESI first), one stack argument, RET 4; no direct caller (vtable / data reference only). Receivers: `this`'s sub-objects, classes unknown
// (slot 34 pops 8 inferred from the call site: receiver unknown slot 34). Direct calls 0x0051C410 (RET 4), 0x00563760 (RET 4), 0x00424330 (RET 4 via tail jmp), 0x005287B0 / 0x00422270 (no argument). Global 0x006A8C64
// (pointer, read twice, unchecked). pad: none. writes own arg slot (the original uses it as `out`).
// Verified in the function lab (tests/lab/FUN_0051c240.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
uintptr_t __cdecl F51c240_Resolve(uintptr_t a) { return h2::resolveCall(a); }
// 0x00563760(ecx = obj, arg) entered with EAX = eaxIn: thiscall, RET 4.
__declspec(naked) uint32_t __stdcall F51c240_Call563760(uint32_t /*obj*/, uint32_t /*eaxIn*/, uint32_t /*arg*/) {
    __asm {
        push 0x00563760
        call F51c240_Resolve
        add  esp, 4
        mov  edx, eax
        mov  ecx, dword ptr [esp + 4]
        mov  eax, dword ptr [esp + 8]
        push dword ptr [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_0051c240(void* self, void* /*edx*/, uint32_t m) {
    uint8_t* const s = static_cast<uint8_t*>(self);
    wr<uint32_t>(s, 0x117C, m);
    void* const edb1 = rdp(h2::gp(0x006A8C64), 0x98);
    void* const obj = callThis<void*>(0x00422270, edb1);                    // edb1 + 0x1C4B
    uint32_t out = 0u;
    vcall<uint32_t>(obj, 34, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x0068F8AC))), static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&out)));
    void* const edb2 = rdp(h2::gp(0x006A8C64), 0x98);
    out = callThis<uint32_t>(0x00424330, edb2, out);
    const uint32_t flag = callThis<uint32_t>(0x005287B0, rdp(s, 0x108C));
    const bool bl = (flag & 0xFFu) != 0u;
    uint32_t r = flag;
    uint32_t arg = 0u;
    switch (m) {
    case 1: r = callThis<uint32_t>(0x0051C410, self, 1u); arg = bl ? 5u : 1u; break;
    case 2: r = callThis<uint32_t>(0x0051C410, self, 1u); arg = bl ? 6u : 2u; break;
    case 3: callThis<uint32_t>(0x0051C410, self, 1u); arg = bl ? 7u : 3u; r = arg; break;   // this arm computes the argument in EAX (`xor eax,eax ; setnz al ; lea eax,[eax*4+3]`): EAX = arg at the call
    case 0:
    case 4: r = callThis<uint32_t>(0x0051C410, self, 0u); break;
    default: break;
    }
    return F51c240_Call563760(out, r, arg);
}

} // namespace h2::impl

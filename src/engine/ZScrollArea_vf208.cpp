// ZScrollArea vtable slot 208 -- 0x004C2180 -- detach the scroll area from the object at +0xA8: clear the flag at +0xBC, tell the input/focus manager (g_pSysInterface+0x170C, vtable slot 34) and
// call vf197 of the object returned by this->vf170() with the +0xA8 object.
//
//   uint32_t __thiscall ZScrollArea_vf208(ZScrollArea* this);                         // plain RET, no stack arguments; EAX = see below
//
// t = this[0xA8];  if (t == 0) return 0;                                               // EAX = 0 (`mov eax,[esi+0xa8] ; test eax,eax ; jz`)
// *(uint8_t*)(this+0xBC) = 0;
// mgr = [g_pSysInterface + 0x170C];   mgr->vt[0x88](t);                                // slot 34, __thiscall, RET 4, result ignored; t is the value read ONCE above
// o = this->vf170();                                                                   // vtable +0x2A8, no args: ZWINGROUP_vf170 (0x004B9180) in ZScrollArea (no subclass): it writes ALL of EAX on every path
// return o->vt[0x314](this[0xA8] /*RE-READ*/);                                         // slot 197, __thiscall, RET 4
// Callee-EAX: the last call's result is returned and its receiver `o` (a pointer returned by a method) can be of any class, so the call goes through a naked thunk (ZScrollArea_vf208_CallVf197)
// that preloads ECX = o, EAX = o and EDX = o's vtable pointer like the original (`mov edx,[eax]` ... `mov ecx,eax`); a callee that returns without writing EAX gives back `o`.
// Global read: 0x006A8C64 (pointer, once, unchecked). Verified in the function lab (tests/lab/ZScrollArea_vf208.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// push arg ; mov ecx,ecxv ; mov eax,eaxIn ; mov edx,edxIn ; call fn   -- __thiscall virtual method with ONE stack argument (RET 4) that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZScrollArea_vf208_CallVf197(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 20]       // arg
        mov  ecx, [esp + 12]            // ecxv  (each push moves ESP by 4: the arguments now start at esp+8)
        mov  eax, [esp + 16]            // eaxIn
        mov  edx, [esp + 20]            // edxIn
        call dword ptr [esp + 8]        // fn
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZScrollArea_vf208(void* self, void* /*edx*/) {
    const uint32_t t = rd<uint32_t>(self, 0xA8);
    if (t == 0) return 0u;
    wr<uint8_t>(self, 0xBC, 0);
    const void* const mgr = rdp(h2::gp(0x006A8C64), 0x170C);
    h2::vcall<uint32_t>(mgr, 0x88 / 4, t);
    const uint32_t o = h2::vcall<uint32_t>(self, 0x2A8 / 4);
    const uint32_t a8 = rd<uint32_t>(self, 0xA8);
    const void* const obj = reinterpret_cast<const void*>(static_cast<uintptr_t>(o));
    const uint32_t vt = rd<uint32_t>(obj, 0);
    const uint32_t fn = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), 0x314);
    return ZScrollArea_vf208_CallVf197(fn, o, o, vt, a8);
}

} // namespace h2::impl

// ZScrollArea vtable slot 206 -- 0x004C1C80 -- lazily create the scroll area's content object (this+0xA8) from two ZString concatenations and hand it to vf210.
//
//   uint32_t __thiscall ZScrollArea_vf206(ZScrollArea* this);        // plain RET, no stack args; EAX = this+0xA8 when already set, else the vf210 result
//
// if (dword[this+0xA8] != 0) return dword[this+0xA8];
// root = this.vf170();                                          // vtable +0x2A8, no args (ZWINGROUP_vf170 target: returns a window object); edi = dword[root + 0x68] (an object with a vtable)
// Z1 = ZString(0x0068AEA0);  Z2 = ZString(0x0068785C);          // 0x005B2980 (__thiscall, 1 stack arg, RET 4, returns this), two 0x80-byte locals
// s = dword[this+4]; if (s == 0) s = 0x00684A94;                // read AFTER the first two constructors
// Z3 = ZString(s);
// r4 = 0x005B2DA0(this = Z3-result, &Z4, &Z2)                   // ZString concatenation, __thiscall(lhs; dst, rhs) RET 8, returns dst; Z4 = Z3 + Z2
// r5 = 0x005B2DA0(this = r4,        &Z5, &Z1)                   //                                                         Z5 = Z4 + Z1
// vt = dword[edi];                                              // `mov ebp,[edi]`: the vtable pointer is read before the c_str call and the sysinterface loads
// cs = 0x005B3060(r5)                                           // ZString::c_str (`mov eax,[ecx]; ret`, plain RET: the two `push 0` that precede it belong to the next call)
// res = (vt+0x1A4)(edi, dword[dword[g_pSysInterface 0x006A8C64] + 0x98] + 0xAD8, 0, cs, 0, 0);       // vtable +0x1A4 of edi, __thiscall, 5 stack args (RET 20)
// dword[this+0xA8] = res;
// ~Z5, ~Z4, ~Z3, ~Z2, ~Z1  (0x005B28D0 each, __thiscall, no args)
// return this.vf210(dword[this+0xA8]);                          // vtable +0x348, 1 stack arg; dword[this+0xA8] and [this] are RE-READ after the destructors
//
// EAX AT THE RET (callee-EAX rule): ZScrollArea's vf210 is 0x004C1E10, which returns straight away (EAX untouched) when its argument is 0: the original then returns the EAX it had at the
// call = the vtable pointer [this] (`mov eax,[esi]` sits right before the call). The call goes through a naked preload thunk (ZScrollArea_vf206_CallEax1). The other virtual calls
// (vf170 = 0x004B9180, vtable +0x1A4 = slot 105: 6 targets) write EAX on every path (tools/audit_callee_eax.py: not leaky), the ZString helpers return `this` / the destination.
// R2: the five ZString locals are 0x80 bytes each, taken from the spacing of the original's `sub esp,0x280` frame (+0xC, +0x8C, +0x10C, +0x18C, +0x20C); the mocks write all of them.
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0], the try-level stores) is NOT reproduced: it is not observable unless an exception propagates.
// Global: 0x006A8C64 (g_pSysInterface, pointer, read once). Verified in the function lab (tests/lab/ZScrollArea_vf206.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall ZScrollArea_vf206_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
const void* bitsPtr(uint32_t v) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(v)); }
} // namespace

uint32_t __fastcall ZScrollArea_vf206(void* self, void* /*edx*/) {
    const uint32_t cur = h2::rd<uint32_t>(self, 0xA8);
    if (cur != 0u) return cur;

    const uint32_t root = h2::vcall<uint32_t>(self, 170);
    const void* edi = bitsPtr(h2::rd<uint32_t>(bitsPtr(root), 0x68));

    alignas(4) uint8_t z1[0x80], z2[0x80], z3[0x80], z4[0x80], z5[0x80];
    h2::callThis<uint32_t>(0x005B2980, z1, ptrBits(h2::gaddr(0x0068AEA0)));
    h2::callThis<uint32_t>(0x005B2980, z2, ptrBits(h2::gaddr(0x0068785C)));
    uint32_t s = h2::rd<uint32_t>(self, 4);
    if (s == 0u) s = ptrBits(h2::gaddr(0x00684A94));
    const uint32_t r3 = h2::callThis<uint32_t>(0x005B2980, z3, s);
    const uint32_t r4 = h2::callThis<uint32_t>(0x005B2DA0, bitsPtr(r3), static_cast<void*>(z4), static_cast<const void*>(z2));
    const uint32_t r5 = h2::callThis<uint32_t>(0x005B2DA0, bitsPtr(r4), static_cast<void*>(z5), static_cast<const void*>(z1));
    const uint32_t vt = h2::rd<uint32_t>(edi, 0);
    const uint32_t cs = h2::callThis<uint32_t>(0x005B3060, bitsPtr(r5));
    const void* sys = h2::gp(0x006A8C64);
    const uint32_t w = h2::rd<uint32_t>(h2::rdp(sys, 0x98), 0xAD8);
    typedef uint32_t(__thiscall * Fn105)(const void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
    const uint32_t res = reinterpret_cast<Fn105>(static_cast<uintptr_t>(h2::rd<uint32_t>(bitsPtr(vt), 0x1A4)))(edi, w, 0u, cs, 0u, 0u);
    h2::wr<uint32_t>(self, 0xA8, res);

    h2::callThis<uint32_t>(0x005B28D0, z5);
    h2::callThis<uint32_t>(0x005B28D0, z4);
    h2::callThis<uint32_t>(0x005B28D0, z3);
    h2::callThis<uint32_t>(0x005B28D0, z2);
    h2::callThis<uint32_t>(0x005B28D0, z1);

    const uint32_t arg = h2::rd<uint32_t>(self, 0xA8);
    const uint32_t vtp = h2::rd<uint32_t>(self, 0);
    return ZScrollArea_vf206_CallEax1(static_cast<uintptr_t>(h2::rd<uint32_t>(bitsPtr(vtp), 0x348)), ptrBits(self), vtp, arg);
}

} // namespace h2::impl

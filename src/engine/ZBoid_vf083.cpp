// ZBoid vtable slot 83 -- 0x004F57F0 -- (re)initialise the boid: base update, find the index of this boid inside its geometry's child list, cache the geometry / owner objects and two direction vectors.
//
//   uint32_t __thiscall ZBoid_vf083(ZBoid* this);          // plain RET; EAX: see below
//
// 0x0043E670(this);                                       // base class update (__thiscall, plain RET; result ignored); SEH + globals inside, mocked in the lab
// this.vf62(0x10, 0);                                     // call [vt+0xF8], 2 stack args (the vtable of `this` is read after the call above)
// if (o = g_pSysInterface->0x189C) o.vf32(this);          // call [vt+0x80], 1 stack arg; o is a pointer inside the system interface object, tested for null
// geom = 0x00424330(g_pSysInterface->0x98 /*ECX*/, this->0x11D);      // GeomRefToPtr, __thiscall 1 stack arg (this->0x11D is an unaligned dword read AFTER the vf32 call)
// this->0x127 = geom;
// n = geom->0x18 .vf5();                                  // call [vt+0x14], no stack args; EBX = n (signed)
// if (n > 0) { i = 0; do { r = 0x00424330(g_pSysInterface->0x98 (re-read), ([this->0x127 re-read]->0x18).vf12(i));   // vf12 = call [vt+0x30], 1 stack arg
//                          if (r == this) { this->0x133 = i; i = n; }  ++i; } while (i < n); }
// owner = this.vf9();  this->0x12B = owner;               // call [vt+0x24]
// owner.vf33(this+0x14F, this+0x137);                     // call [vt+0x84], 2 stack args: the callee fills both vec3
// this->0x143..0x14B = this->0x137..0x13F (3 raw dwords);  this->0x12F = 1;  this->0x235 = this->0x239 = this->0x23D = 0;
// this->0x177..0x17F = this->0x14F..0x157 (3 raw dwords);  0x005C1F10(this+0x177);                 // negate the vec3 in place (x87 FLD / FCHS / FSTP), __thiscall, plain RET
// this->0x183..0x18B = this->0x177..0x17F (3 raw dwords);  return 0x005C1F70(this+0x177, this->0x105 /*float bits, stack arg*/);   // scale the vec3 to the given length: __thiscall, RET 4
//
// EAX AT THE RET (callee-EAX + x87 status): the result of 0x005C1F70, which NEVER writes all of EAX: it executes `fnstsw ax` (AX = the live x87 status word) and returns with the
// upper 16 bits of the EAX it was entered with. At the call site EAX = this->0x105 (the float argument bits, `mov eax,[esi+0x105]` before the `push eax`). So the result is
// (arg & 0xFFFF0000) | status word. It is reproduced exactly by calling the real 0x005C1F70 through a naked thunk that preloads ECX and EAX (the same code, the same FPU); the callee
// is pure x87 and is not mocked in the lab, where both sides start with `fnclex`. Slot results of vf62 / vf32 / vf33 are dropped; vf5 and vf12 results are used as values only
// (their classes' targets write EAX before returning in the lab mocks; the originals are called as real calls).
// Global read: 0x006A8C64 (pointer, 4 reads). Verified in the function lab (tests/lab/ZBoid_vf083.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall method with ONE stack argument that may return without writing all of EAX
__declspec(naked) uint32_t __stdcall ZBoid_vf083_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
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
}

uint32_t __fastcall ZBoid_vf083(void* self, void* /*edx*/) {
    uint8_t* const me = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0043E670, self);
    h2::vcall<uint32_t>(self, 62, 0x10u, 0u);
    void* const o = h2::rdp(h2::gp(0x006A8C64), 0x189C);
    if (o != nullptr) h2::vcall<uint32_t>(o, 32, ptrBits(self));
    const uint32_t ref = h2::rd<uint32_t>(self, 0x11D);
    void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t geom = h2::callThis<uint32_t>(0x00424330, helper, ref);
    h2::wr<uint32_t>(self, 0x127, geom);
    void* const lst = h2::rdp(reinterpret_cast<const void*>(static_cast<uintptr_t>(geom)), 0x18);
    const int32_t n = static_cast<int32_t>(h2::vcall<uint32_t>(lst, 5));
    if (n > 0) {
        int32_t i = 0;
        do {
            void* const lst2 = h2::rdp(h2::rdp(self, 0x127), 0x18);
            const uint32_t k = h2::vcall<uint32_t>(lst2, 12, static_cast<uint32_t>(i));
            void* const helper2 = h2::rdp(h2::gp(0x006A8C64), 0x98);
            const uint32_t r = h2::callThis<uint32_t>(0x00424330, helper2, k);
            if (r == ptrBits(self)) {
                h2::wr<uint32_t>(self, 0x133, static_cast<uint32_t>(i));
                i = n;
            }
            ++i;
        } while (i < n);
    }
    void* const owner = h2::vcall<void*>(self, 9);
    h2::wr<uint32_t>(self, 0x12B, ptrBits(owner));
    uint8_t* const vA = me + 0x137;
    uint8_t* const vB = me + 0x14F;
    h2::vcall<uint32_t>(owner, 33, static_cast<void*>(vB), static_cast<void*>(vA));
    h2::wr<uint32_t>(self, 0x143, h2::rd<uint32_t>(vA, 0));
    h2::wr<uint32_t>(self, 0x147, h2::rd<uint32_t>(vA, 4));
    h2::wr<uint32_t>(self, 0x14B, h2::rd<uint32_t>(vA, 8));
    h2::wr<uint32_t>(self, 0x12F, 1u);
    h2::wr<uint32_t>(self, 0x235, 0u);
    h2::wr<uint32_t>(self, 0x239, 0u);
    h2::wr<uint32_t>(self, 0x23D, 0u);
    uint8_t* const vC = me + 0x177;
    h2::wr<uint32_t>(vC, 0, h2::rd<uint32_t>(vB, 0));
    h2::wr<uint32_t>(vC, 4, h2::rd<uint32_t>(vB, 4));
    h2::wr<uint32_t>(vC, 8, h2::rd<uint32_t>(vB, 8));
    h2::callThis<uint32_t>(0x005C1F10, vC);
    h2::wr<uint32_t>(self, 0x183, h2::rd<uint32_t>(vC, 0));
    h2::wr<uint32_t>(self, 0x187, h2::rd<uint32_t>(vC, 4));
    h2::wr<uint32_t>(self, 0x18B, h2::rd<uint32_t>(vC, 8));
    const uint32_t arg = h2::rd<uint32_t>(self, 0x105);
    return ZBoid_vf083_CallEax1(0x005C1F70, ptrBits(vC), arg, arg);
}

} // namespace h2::impl

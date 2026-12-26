// ZVehicle vtable slot 203 -- 0x005967A0 -- resolve two geometry references of `arg` (+8 and +0x10); when the second object reports type 7 (vf196), call this.vf72(this, word at +0x248, 0).
//
//   uint32_t __thiscall ZVehicle_vf203(ZVehicle* this, void* arg);                         // RET 4; EAX see below
//
// 0x00424330([g_pSysInterface]->0x98 /*ECX*/, arg->0x8);                 // result ignored (still called: it is a call the lab mock logs); GeomRefToPtr, __thiscall, 1 stack arg
// obj = 0x00424330([g_pSysInterface]->0x98, arg->0x10);                  // the global is read again; obj is 0 or an object
// if (!obj) return 0;
// t = obj.vf196();                                                       // vtable +0x310, no stack argument; the FULL EAX is compared with 7
// if (t != 7) return t;
// return this.vf72(this, (uint16_t)this->0x248, 0);                      // vtable +0x120, 3 stack args (RET 0xC); EAX = the callee's result; the vtable pointer of this is read here
// Callee-EAX: vf196 uses a preload thunk (CallV0: ECX = obj, EAX = obj, EDX = vtable) and vf72 another (CallV3: ECX = this, EAX = the vtable pointer), because the result of any class's method
// may be left unwritten; the lab mocks are naked EAX pass-throughs. 0x00424330 writes the full EAX on both paths (0 or [eax+0x54]).
// Global read: 0x006A8C64 (pointer, read twice). Verified in the function lab (tests/lab/ZVehicle_vf203.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = this, eax = eaxIn, edx = edxIn, no stack argument
__declspec(naked) uint32_t __stdcall Vf203_CallV0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn) {
    __asm {
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        mov  edx, [esp + 16]
        call dword ptr [esp + 4]
        ret  16
    }
}
// three stack arguments (RET 0xC): C++ order a, b, c = top of stack first
__declspec(naked) uint32_t __stdcall Vf203_CallV3(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxIn, uint32_t a, uint32_t b, uint32_t c) {
    __asm {
        push dword ptr [esp + 28]       // c
        push dword ptr [esp + 28]       // b
        push dword ptr [esp + 28]       // a
        mov  ecx, [esp + 20]
        mov  eax, [esp + 24]
        mov  edx, [esp + 28]
        call dword ptr [esp + 16]
        ret  28
    }
}
inline uint32_t Vf203_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
inline uint32_t Vf203_Slot(uint32_t vt, unsigned slot) { return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vt)), slot * 4u); }
} // namespace

uint32_t __fastcall ZVehicle_vf203(void* self, void* /*edx*/, void* arg) {
    const uint32_t refA = h2::rd<uint32_t>(arg, 0x8);
    void* const engA = h2::rdp(h2::gp(0x006A8C64), 0x98);
    h2::callThis<uint32_t>(0x00424330, engA, refA);                                         // result not used
    const uint32_t refB = h2::rd<uint32_t>(arg, 0x10);
    void* const engB = h2::rdp(h2::gp(0x006A8C64), 0x98);                                   // read again
    const uint32_t obj = h2::callThis<uint32_t>(0x00424330, engB, refB);
    if (obj == 0) return 0u;
    const uint32_t vt = h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(obj)), 0);          // mov edx,[eax]
    const uint32_t t = Vf203_CallV0(Vf203_Slot(vt, 196), obj, obj, vt);
    if (t != 7u) return t;
    const uint32_t vtS = h2::rd<uint32_t>(self, 0);                                         // mov eax,[esi]
    const uint32_t w = h2::rd<uint16_t>(self, 0x248);                                       // xor ecx,ecx; mov cx,[esi+0x248]
    return Vf203_CallV3(Vf203_Slot(vtS, 72), Vf203_Bits(self), vtS, vt, Vf203_Bits(self), w, 0u);
}

} // namespace h2::impl

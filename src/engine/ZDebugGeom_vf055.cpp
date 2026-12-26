// ZDebugGeom vtable slot 55 -- 0x00439F00 -- (debug draw) unless a sysinterface float equals 0.0 or `a3` is set, build an identity transform and hand it to a2 and a1.
//
//   uint32_t __thiscall ZDebugGeom_vf055(ZDebugGeom* this, ZObj* a1, ZObj* a2, uint32_t a3, uint32_t a4);    // RET 0x10; `a4` is not used; EAX: see below
//
// sys = [0x006A8C64];                                            // g_pSysInterface (global POINTER, used unchecked)
// fld [sys+0x7C4]; fcomp [0x0063B7F0]; fnstsw ax;                // x87 compare with the .rdata constant 0.0 (live FPU)
// if (C3 xor C2) return (sys & 0xFFFF0000) | status word;        // `test ah,0x44; jnp`: EQUAL skips the body; EAX = [0x6A8C64] with AX replaced by the status word
// if (a3 != 0) return a3;                                        // EAX = [esp+0x40] = a3
// uint32_t frame[12];                                            // sub esp,0x30: 48 bytes = V (12 bytes, the lower dwords) directly followed by M (36 bytes); the callees may write all of it
// V = frame[0..2], M = frame[3..11];
// 0x005C2BE0(M /*ECX*/);                                         // __thiscall, no stack args (RET): writes the identity 3x3 matrix to M; result ignored
// V[0..2] = 0;                                                   // zeroed AFTER the argument pushes but before the call
// a2.vf38(M, V);                                                 // vtable +0x98, __thiscall, 2 stack args (RET 8); result ignored
// return a1.vf129(M, V, this->0x1C, this->0x20, this->0x24);     // vtable +0x204, __thiscall, 5 stack args (RET 0x14); EAX at the call = M (the last `lea eax; push eax`)
// Callee-EAX: a1 is an argument pointer (any class) whose method may return without writing EAX (then the original returns M, the ADDRESS of its stack frame, a value that cannot be
// compared between two runs): the call goes through a naked thunk that preloads ECX = a1 and EAX = M; the lab mock logs (entry EAX - M) and returns it plus a scripted value.
// The status-word path reproduces EAX exactly (upper half = the pointer in [0x6A8C64], lower half = FNSTSW AX of the same compare executed in an __asm block; the lab clears the x87 flags first).
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZDebugGeom_vf055.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push e ; push d ; push c ; push b ; push a ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- __thiscall, FIVE stack args
__declspec(naked) uint32_t __stdcall ZDebugGeom_vf055_CallEax5(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e) {
    __asm {
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        push dword ptr [esp + 32]
        mov  edx, [esp + 24]
        mov  ecx, [esp + 28]
        mov  eax, [esp + 32]
        call edx
        ret  32
    }
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
}

uint32_t __fastcall ZDebugGeom_vf055(void* self, void* /*edx*/, void* a1, void* a2, uint32_t a3, uint32_t /*a4*/) {
    const void* const sys = h2::gp(0x006A8C64);
    const uint32_t gv = h2::rd<uint32_t>(sys, 0x7C4);
    const uint32_t kv = h2::g<uint32_t>(0x0063B7F0);
    uint32_t sw;
    __asm {
        fld   dword ptr [gv]
        fcomp dword ptr [kv]
        fnstsw ax
        movzx eax, ax
        mov   sw, eax
    }
    const uint32_t cc = (sw >> 8) & 0x44u;                      // test ah,0x44 ; jnp: parity odd = exactly one of C3 / C2 set (equal)
    if (cc == 0x40u || cc == 0x04u) return (ptrBits(sys) & 0xFFFF0000u) | (sw & 0xFFFFu);
    if (a3 != 0) return a3;
    uint32_t frame[12];
    uint32_t* const V = frame;
    uint32_t* const M = frame + 3;
    h2::callThis<uint32_t>(0x005C2BE0, M);
    V[0] = 0u; V[1] = 0u; V[2] = 0u;
    h2::vcall<uint32_t>(a2, 38, M, V);
    const uint32_t p24 = h2::rd<uint32_t>(self, 0x24);
    const uint32_t p20 = h2::rd<uint32_t>(self, 0x20);
    const uint32_t p1c = h2::rd<uint32_t>(self, 0x1C);
    const uint32_t vtbl = h2::rd<uint32_t>(a1, 0);
    return ZDebugGeom_vf055_CallEax5(static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(vtbl)), 129 * 4)), ptrBits(a1), ptrBits(M), ptrBits(M), ptrBits(V), p1c, p20, p24);
}

} // namespace h2::impl

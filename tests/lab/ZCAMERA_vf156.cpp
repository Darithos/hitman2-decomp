// Differential test: ZCAMERA_vf156 (0x00435490) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface) via tests/lab/sysif.h; sys.blk+0x170C is null or the head of a chain of 1..4
// mock nodes (next pointer at +8, vtable with slots 36 and 37). __ftol (0x005A145C) is NOT mocked: both sides run the real code on the argument float (special values: zeros, +-1, denormal, huge,
// NaNs incl. signalling, infinities, random bits).
//   slot 36 (vf36, 1 stack arg)  naked mock: logs (this, a1); returns entry EAX unchanged / only AL written (incl. AL = 0) / all of EAX (random). The bool in AL decides about slot 37.
//   slot 37 (vf37, 2 stack args) naked mock: logs (this, a1, a2 = the float BITS); same EAX modes. Sometimes cuts the chain (next pointer of the node := null) to prove the next pointer is
//               read AFTER the calls.
// Compared: return value (full EAX), the call log, [this+0x48] and every block, and the x87 status word (TOP + exception flags) after the call.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZCAMERA_vf156.cpp"

namespace {
__declspec(noinline) void Fnclex() { __asm { fnclex } }
__declspec(noinline) uint32_t FpuSw() { uint16_t sw; __asm { fnstsw sw } return sw; }

uint32_t mode(uint32_t eaxIn) {
    const uint32_t r = lab::ret32();
    switch (r % 5) {
        case 0: return eaxIn;                                                          // returns without writing EAX
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);                 // mov al, x
        case 2: return (eaxIn & 0xFFFFFF00u);                                          // mov al, 0
        default: return lab::ret32();                                                  // full EAX
    }
}
uint32_t __cdecl H36(void* ecxv, uint32_t eaxIn, uint32_t a1) {
    lab::rec(36, ecxv, a1);
    return mode(eaxIn);
}
uint32_t __cdecl H37(void* ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(37, ecxv, a1, a2);
    if ((lab::ret32() & 7) == 0) lab::put32(ecxv, 8, 0);                              // cut the chain
    return mode(eaxIn);
}
__declspec(naked) void M36() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H36
        add  esp, 12
        ret  4
    }
}
__declspec(naked) void M37() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H37
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x00435490, 76, ZCAMERA_vf156) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);                               // RET 4: the float travels as its 4 bytes on the stack
    const Fn original = (Fn)0x00435490;
    lab::MockVT vtN;
    vtN.set(36, (void*)&M36);
    vtN.set(37, (void*)&M37);
    alignas(16) uint8_t self[0x80], node[4][0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (auto& n : node) sc.add(n, sizeof n);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        for (auto& n : node) lab::fill(c.rng, n, sizeof n);
        sys.fill(c.rng);
        const uint32_t len = c.rng.below(6) == 0 ? 0u : 1u + c.rng.below(4);
        for (uint32_t k = 0; k < 4; ++k) {
            lab::putp(node[k], 0, vtN.slot);
            lab::putp(node[k], 8, k + 1 < len ? node[k + 1] : nullptr);
        }
        lab::putp(sys.blk, 0x170C, len ? (void*)node[0] : nullptr);
        const uint32_t bits = lab::specialF32(c.rng);
        uint32_t swO = 0, swM = 0;
        Fnclex();
        c.eq32(FpuSw() & 0x3800, 0, "x87 TOP before");
        lab::Both(c, sc, c.rng.u32(),
                  [&] { Fnclex(); const uint32_t r = original(self, bits); swO = FpuSw(); return r; },
                  [&] { Fnclex(); const uint32_t r = h2::impl::ZCAMERA_vf156(self, nullptr, bits); swM = FpuSw(); return r; });
        c.eq32(swO, swM, "x87 status word after (TOP / exception flags)");
    }
}

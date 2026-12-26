// Differential test: ZOMNILIGHT_vf055 (0x00443660) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf): blk+0x18A0 -> X -> (+0x18) Y, a mock object whose vtable slot 22
// (2 stack args: the dword at this->0x8->0x68 and the address of the buffer inside the original's 0x38-byte frame) writes all 44 bytes of the buffer with scripted data, often with a special float
// (zeros, NaNs, signalling NaNs, infinities, denormals) at buffer+0x20 (= frame offset 0x2C, read back through FLD/FSTP). The first argument a1 is a mock object with vtable slots 115 (4 stack args,
// logged: the flag word is (this->0x14 >> 3) & 0xFFFFFF01), 117 and 116 (3 stack args each: a3, a4 and the address of the frame, which is a stack address and therefore logged BY VALUE: the three
// dwords it points at; slot 117 also scribbles over the frame, incl. offset 0x2C, so the re-read after the call is checked). EAX = the slot-116 result (full), or this->0x14 when bit 0 is clear.
// The x87 TOP field and exception flags after the call are compared.
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/ZOMNILIGHT_vf055.cpp"

namespace {
__declspec(noinline) void Fnclex() { __asm { fnclex } }
__declspec(noinline) uint32_t FpuSw() { uint16_t sw; __asm { fnstsw sw } return sw; }
uint32_t __fastcall Slot22(void* self, void*, uint32_t key, uint32_t* buf) {
    lab::rec(22, self, key);
    for (int i = 0; i < 11; ++i) buf[i] = lab::ret32();
    const uint32_t k = lab::ret32();
    if (k & 3) buf[8] = lab::specialF32(lab::g_env.ret);           // frame offset 0x2C
    return lab::ret32();
}
uint32_t __fastcall Slot117(void* self, void*, uint32_t a3, uint32_t a4, uint32_t* buf) {
    lab::rec(117, self, a3, a4);
    for (int i = 0; i < 3; ++i) lab::g_env.log.push_back(buf[i]);
    const uint32_t k = lab::ret32();
    for (int i = 0; i < 3; ++i) buf[i] = lab::ret32();
    if (k & 1) buf[11] = lab::specialF32(lab::g_env.ret);          // frame offset 0x2C
    if (k & 2) for (int i = 3; i < 14; ++i) buf[i] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall Slot116(void* self, void*, uint32_t a3, uint32_t a4, const uint32_t* buf) {
    lab::rec(116, self, a3, a4);
    for (int i = 0; i < 3; ++i) lab::g_env.log.push_back(buf[i]);
    return lab::ret32();
}
}

LAB_TEST(0x00443660, 178, ZOMNILIGHT_vf055) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t);   // RET 0x10
    const Fn original = (Fn)0x00443660;
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t tblk[0x100];
    alignas(16) uint8_t tgt[0x40];
    alignas(16) uint8_t xo[0x40], yo[0x40];
    lab::MockVT tgtVt, yVt;
    tgtVt.set(115, (void*)&lab::MockU32<115, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    tgtVt.set(117, (void*)&Slot117);
    tgtVt.set(116, (void*)&Slot116);
    yVt.set(22, (void*)&Slot22);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tblk, sizeof tblk);
    sc.add(tgt, sizeof tgt);
    sc.add(xo, sizeof xo);
    sc.add(yo, sizeof yo);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tblk, sizeof tblk);
        lab::fill(c.rng, tgt, sizeof tgt);
        lab::fill(c.rng, xo, sizeof xo);
        lab::fill(c.rng, yo, sizeof yo);
        sys.fill(c.rng);
        lab::putp(tgt, 0, tgtVt.slot);
        lab::putp(yo, 0, yVt.slot);
        lab::putp(xo, 0x18, yo);
        lab::putp(sys.blk, 0x18A0, xo);
        lab::putp(self, 0x8, tblk);
        if (c.rng.below(5) == 0) lab::put32(self, 0x14, lab::get32(self, 0x14) & ~1u);          // bit 0 clear: the early return
        else lab::put32(self, 0x14, lab::get32(self, 0x14) | 1u);
        const uint32_t a2 = c.rng.u32(), a3 = c.rng.u32(), a4 = c.rng.u32();
        Fnclex();
        uint32_t swO = 0, swM = 0;
        c.eq32(FpuSw() & 0x3800, 0, "x87 TOP before");
        lab::Both(c, sc, c.rng.u32(),
                  [&] { Fnclex(); const uint32_t r = original(self, tgt, a2, a3, a4); swO = FpuSw(); return r; },
                  [&] { Fnclex(); const uint32_t r = h2::impl::ZOMNILIGHT_vf055(self, nullptr, tgt, a2, a3, a4); swM = FpuSw(); return r; });
        c.eq32(swO, swM, "x87 status word after (TOP / exception flags)");
    }
}

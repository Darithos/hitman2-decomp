// Differential test: ZHM2NightvisionCamera_vf151 (0x004EEEA0) against the original code. Lab v2 + global fixture 0x006A8C64 (g_pSysInterface, tests/lab/sysif.h).
//   early path: the byte at this->0x192 is non-zero (usually 1/4 of the cases): the original returns (caller EAX & 0xFFFFFF00) | AL; called through an EaxThunk, full EAX compared.
//   0x005C4090  fastcall (ECX = &matrix, EDX = &axis) + one stack arg (0), RET 4: logs the stack arg, the offset matrix-axis (the frame layout) and the axis BY VALUE, writes all 9 dwords of the matrix
//   0x00424330  GeomRefToPtr, __thiscall(ECX = the helper object at sys+0x98, id), returns a mock object or null (MockPtr; the log shows ECX and the id read from this->0x19B)
//   slot 30     (this, &matrix, &pos), RET 8, on `this` and on the returned object: logs the offset matrix-pos, pos and the matrix BY VALUE (stack addresses differ), then scribbles over both
//   0x004354E0  __thiscall(this, a1, a2), RET 8, random full EAX (the original returns it; the callee never depends on its entry EAX, checked in the asm)
// this->0x193 (the float lifted into pos.z through FLD / FSTP) takes special values including signalling NaNs: the log shows whether they come out quiet.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/ZHM2NightvisionCamera_vf151.cpp"

namespace {
uint32_t __fastcall M5C4090(uint32_t* mat, uint32_t* axis, uint32_t zero) {
    lab::rec(0x005C4090, nullptr, (uint32_t)((uint8_t*)mat - (uint8_t*)axis), zero);
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(axis[k]);
    for (int k = 0; k < 9; ++k) mat[k] = lab::ret32();                       // the whole 36-byte matrix
    return lab::ret32();
}
uint32_t __fastcall S30(void* self, void*, uint32_t* mat, uint32_t* pos) {
    lab::rec(30, self, (uint32_t)((uint8_t*)mat - (uint8_t*)pos));
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(pos[k]);
    for (int k = 0; k < 9; ++k) lab::g_env.log.push_back(mat[k]);
    for (int k = 0; k < 3; ++k) pos[k] = lab::ret32();
    for (int k = 0; k < 9; ++k) mat[k] = lab::ret32();
    return lab::ret32();
}
}

LAB_TEST(0x004EEEA0, 238, ZHM2NightvisionCamera_vf151) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    lab::EaxThunk th(0x004EEEA0);
    const Fn original = th.as<Fn>();
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(30, (void*)&S30);
    vtObj.set(30, (void*)&S30);
    lab::CallMocks cm;
    cm.mock(0x005C4090, (void*)&M5C4090);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x004354E0, (void*)&lab::MockU32<0x004354E0, uint32_t, uint32_t>::fn);
    cm.sites({0x004EEED7, 0x004EEF18, 0x004EEF45, 0x004EEF81});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t objA[0x80];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sys.declare(sc);
    lab::g_retPtrs = {objA, nullptr};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        sys.fill(c.rng);
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(objA, 0, vtObj.slot);
        if (c.rng.below(4) != 0) self[0x192] = 0;                      // usually the main path
        lab::put32(self, 0x193, lab::specialF32(c.rng));
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32();
        const uint32_t k = c.rng.u32();                                 // the caller's EAX at entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2); }, [&] { return h2::impl::ZHM2NightvisionCamera_vf151(self, k, a1, a2); });
    }
}

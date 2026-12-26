// Differential test: ZAttachGeomToBone_FrameUpdate (0x004B28F0, __thiscall, no stack argument, plain RET, entry EAX, global g_pSysInterface) against the original code.
//  * this+0x82 (byte) non-zero about half of the time: EAX = (entry EAX & ~0xFF) | byte (compared through lab::EaxThunk).
//  * 0x00424330 (site 0x004B2915, __thiscall, one argument): returns the `obj` block (dereferenced at +8); 0x005BE310 (site 0x004B2927, __thiscall, RET 4) mocked.
//  * bone slot 157 (0x274, FOUR arguments, RET 0x10) and this.vf23 (0x5C, two arguments (0x10, 0), RET 8): NAKED pass-through mocks (entry EAX = obj[8] / the vf157 result); full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/engine/ZAttachGeomToBone_FrameUpdate.cpp"

namespace {
uint32_t fbu_pol(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl fbu_H157(void* self, uint32_t eaxIn, uint32_t a, uint32_t b, uint32_t c2, uint32_t d) {
    lab::rec(157, self, eaxIn, a, b, c2, d);
    return fbu_pol(eaxIn);
}
__declspec(naked) void fbu_M157() {
    __asm {
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        push eax
        push ecx
        call fbu_H157
        add  esp, 24
        ret  16
    }
}
uint32_t __cdecl fbu_H23(void* self, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(23, self, eaxIn, a, b);
    return fbu_pol(eaxIn);
}
__declspec(naked) void fbu_M23() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call fbu_H23
        add  esp, 16
        ret  8
    }
}
} // namespace

LAB_TEST(0x004B28F0, 100, ZAttachGeomToBone_FrameUpdate) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004B28F0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x005BE310, (void*)&lab::MockU32<0x005BE310, uint32_t>::fn);
    cm.sites({0x004B2915, 0x004B2927});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT bvt, svt;
    bvt.set(157, (void*)&fbu_M157);
    svt.set(23, (void*)&fbu_M23);
    alignas(16) uint8_t self[0xA0];
    alignas(16) uint8_t bone[0x20];
    alignas(16) uint8_t obj[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(bone, sizeof bone);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    lab::g_retPtrs = {obj};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, bone, sizeof bone);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(bone, 0, bvt.slot);
        lab::putp(self, 0, svt.slot);
        if (c.rng.below(2) == 0) self[0x82] = 0;
        lab::putp(self, 0x83, bone);
        if (c.rng.below(2) == 0) lab::put32(self, 0x7E, 1);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZAttachGeomToBone_FrameUpdate(self, k); });
    }
}

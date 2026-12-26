// Differential test: ZSoundVolumetricSource_SetSourceVolume (0x004A5160, __thiscall, (dword a1, float x), RET 8, x87) against the original code. The flag byte at this+0xFA is zero in about a
// third of the cases (then EAX = the caller's EAX with the low byte cleared: the original is entered through lab::EaxThunk with a random EAX passed as `entryEax`, upper bytes junk).
//   __ftol 0x005A145C (site 0x004A517E): NAKED mock, pops ST0 as a double, logs its exact bits (the FLD at the live precision) AND the dword at blk+0x78 (the original stores a1 BEFORE the call),
//   returns a scripted EAX k. In some cases it ALSO rewrites this+0x6E (another object) and/or obj+0x18 (another block), so the two pointers the original RE-READS after the call matter.
//   x: random floats, +-0, NaN / inf / denormal patterns (quiet only), values near integers. Compared: EAX, the call log, every block. Run at FNLAB_PC=24 and 53.
#include "lab.h"
#include "entry_eax.h"
#include "callmock.h"
#include "../../src/engine/ZSoundVolumetricSource_SetSourceVolume.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_objA = nullptr;
uint8_t* g_objB = nullptr;
uint8_t* g_blkA = nullptr;
uint8_t* g_blkB = nullptr;
uint32_t __cdecl Hftol(uint32_t lo, uint32_t hi) {
    uint32_t seen;
    memcpy(&seen, g_blkA + 0x78, 4);
    lab::rec(0x005A145Cu, nullptr, lo, hi, seen);
    const uint32_t r = lab::ret32();
    const uint32_t m = lab::ret32();
    if (m % 4 == 0) lab::putp(g_self, 0x6E, g_objB);          // this+0x6E now names another object (re-read after the call)
    if (m % 4 == 1) lab::putp(g_objA, 0x18, g_blkB);          // the first object's +0x18 now names another block
    return r;
}
__declspec(naked) void Mftol() {
    __asm {
        sub  esp, 8
        fstp qword ptr [esp]
        push dword ptr [esp + 4]
        push dword ptr [esp + 4]
        call Hftol
        add  esp, 16
        ret
    }
}
} // namespace

LAB_TEST(0x004A5160, 48, ZSoundVolumetricSource_SetSourceVolume) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, float);
    lab::EaxThunk th(0x004A5160);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005A145C, (void*)&Mftol);
    cm.sites({0x004A517E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    alignas(16) uint8_t blkA[0x100];
    alignas(16) uint8_t blkB[0x100];
    g_self = self; g_objA = objA; g_objB = objB; g_blkA = blkA; g_blkB = blkB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.add(blkA, sizeof blkA);
    sc.add(blkB, sizeof blkB);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, blkA, sizeof blkA);
        lab::fill(c.rng, blkB, sizeof blkB);
        lab::putp(self, 0x6E, objA);
        lab::putp(objA, 0x18, blkA);
        lab::putp(objB, 0x18, blkB);
        const uint32_t flagMode = c.rng.below(3);
        self[0xFA] = (flagMode == 0) ? 0 : (uint8_t)(1 + c.rng.below(255));
        uint32_t xb;
        if (i % 4 == 0) xb = lab::specialF32q(c.rng);
        else { const float f = c.rng.f(-5000.0f, 5000.0f); memcpy(&xb, &f, 4); }
        float x;
        memcpy(&x, &xb, 4);
        const uint32_t a1 = c.rng.u32();
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, x); }, [&] { return h2::impl::ZSoundVolumetricSource_SetSourceVolume(self, k, a1, x); });
    }
}

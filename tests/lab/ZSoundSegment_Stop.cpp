// Differential test: ZSoundSegment_Stop (0x004A7FB0) against the original code. The callee 0x00454950 (__thiscall, no stack argument, plain RET) is mocked; the mock logs ECX and, in about
// a third of the cases, REWRITES this+0x6E (to a second object) and this+0x72, so the re-reads after the call are exercised. The original is entered through lab::EaxThunk (null path
// returns the entry EAX); the full EAX is compared, plus the post-state of every block.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZSoundSegment_Stop.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_objB = nullptr;
uint32_t __fastcall M454950(void* ecxv, void*) {
    lab::rec(0x00454950, ecxv);
    const uint32_t r = lab::ret32();
    if (g_self && (r % 3) == 0) {
        lab::putp(g_self, 0x6E, g_objB);
        lab::put32(g_self, 0x72, lab::ret32());
    }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004A7FB0, 29, ZSoundSegment_Stop) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004A7FB0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00454950, (void*)&M454950);
    cm.sites({0x004A7FBA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    alignas(16) uint8_t tgtA[0x100];
    alignas(16) uint8_t tgtB[0x100];
    g_self = self;
    g_objB = objB;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.add(tgtA, sizeof tgtA);
    sc.add(tgtB, sizeof tgtB);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, tgtA, sizeof tgtA);
        lab::fill(c.rng, tgtB, sizeof tgtB);
        lab::putp(objA, 0x18, tgtA);
        lab::putp(objB, 0x18, tgtB);
        lab::putp(self, 0x6E, c.rng.below(4) == 0 ? nullptr : objA);   // null pointer: the early return path
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZSoundSegment_Stop(self, k); });
    }
    g_self = nullptr;
    g_objB = nullptr;
}

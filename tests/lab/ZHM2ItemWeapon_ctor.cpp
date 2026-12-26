// Differential test: ZHM2ItemWeapon_ctor (0x00503EA0) against the original code. Direct calls mocked (callmock.h):
//  * 0x004759D0 (base constructor, thiscall, 3 stack args): scribbles over the WHOLE object (0x105 bytes) with scripted dwords, so any store that the original makes AFTER it (all of them)
//    shows up as a post-state difference when it is moved before the call;
//  * 0x00503FC0 (init, thiscall, no args, plain RET): logs a hash of the object: the five stores the original makes before this call must precede it. Its result is dead in the original.
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZHM2ItemWeapon_ctor.cpp"

namespace {
constexpr size_t kObj = 0x105;
void* g_self = nullptr;
uint32_t __fastcall M4759D0(void* self, void*, uint32_t a, uint32_t b, uint32_t d) {
    lab::rec(0x004759D0, self, a, b, d);
    for (size_t k = 0; k + 4 <= kObj; k += 4) lab::put32(self, k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M503FC0(void* self, void*) {
    lab::rec(0x00503FC0, self);
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < kObj; ++i) h = (h ^ static_cast<const uint8_t*>(g_self)[i]) * 16777619u;
    lab::g_env.log.push_back(h);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00503EA0, 114, ZHM2ItemWeapon_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00503EA0;
    lab::CallMocks cm;
    cm.mock(0x004759D0, (void*)&M4759D0);
    cm.mock(0x00503FC0, (void*)&M503FC0);
    cm.sites({0x00503ECE, 0x00503EF9});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    alignas(16) uint8_t obj[2][kObj + 0x40];                    // a tail guard and a second object (EAX must follow ECX)
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        g_self = self;
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZHM2ItemWeapon_ctor(self, nullptr, a1, a2, a3); });
    }
}

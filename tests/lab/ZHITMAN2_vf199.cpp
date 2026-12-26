// Differential test: ZHITMAN2_vf199 (0x00521090) against the original code. Lab v2: the tail call 0x0045C2F0 is mocked (logs ECX and both arguments, returns a scripted full EAX).
// EAX is compared on both paths (flag bit 0x40000 set: the caller's EAX on entry via lab::EaxThunk; otherwise the mock result). The name argument is driven onto the three
// constant strings ("Stabbing", "Cut_Throat", "Place_Bomb_Under") and onto near misses (one byte changed at every position, shorter strings).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/player/ZHITMAN2_vf199.cpp"

LAB_TEST(0x00521090, 99, ZHITMAN2_vf199) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*, uint32_t);
    lab::EaxThunk th(0x00521090);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0045C2F0, (void*)&lab::MockU32<0x0045C2F0, const char*, uint32_t>::fn);       // __thiscall, 2 stack args, RET 8, full EAX result
    cm.sites({0x005210EB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x1200];
    alignas(16) char name[48];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(name, sizeof name);
    static const char* const k[3] = {"Stabbing", "Cut_Throat", "Place_Bomb_Under"};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, name, sizeof name);
        const uint32_t sel = c.rng.below(8);
        if (sel < 6) {
            const char* s = k[sel % 3];
            const size_t n = strlen(s) + 1;
            memcpy(name, s, n);
            memset(name + n, 'z' + (int)c.rng.below(3), 4);
            if (sel >= 3) {                                          // near miss: change one byte (possibly the terminator) or cut the string short
                const uint32_t pos = c.rng.below((uint32_t)n);
                name[pos] = (char)(name[pos] ^ (1 + c.rng.below(255)));
                if (c.rng.below(3) == 0) name[pos] = 0;
            }
        }
        if (c.rng.below(3) == 0) lab::put32(self, 0x440, lab::get32(self, 0x440) | 0x40000u);
        else lab::put32(self, 0x440, lab::get32(self, 0x440) & ~0x40000u);
        const uint32_t k2 = c.rng.u32();
        th.set(k2);
        const uint32_t arg2 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name, arg2); }, [&] { return h2::impl::ZHITMAN2_vf199(self, k2, name, arg2); });
    }
}

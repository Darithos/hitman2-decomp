// Differential test: ZActor_vf369 (0x00469FC0) against the original code. Lab v2: the direct call 0x005C4090 (ECX = &frame[3], EDX = b, one stack arg, RET 4) is mocked.
// The frame is a 48-byte local of the original (R2): the vf368 mock fills ALL 12 dwords (a too small local in the reimplementation would be overrun), the vf357 / vf355 mocks
// log the frame contents by value (stack addresses differ between the two runs), the 0x005C4090 mock logs the offset of its ECX inside the frame, EDX, the stack argument and
// the 9 dwords it can see, then overwrites all 9. EAX is compared in full (the 0x005C4090 result).
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZActor_vf369.cpp"

namespace {
uint32_t* g_frame = nullptr;
void logFrame() { for (int k = 0; k < 12; ++k) lab::g_env.log.push_back(g_frame[k]); }
void __fastcall Slot368(void* self, void*, uint32_t* out) {
    g_frame = out;
    lab::rec(368, self);
    for (int k = 0; k < 12; ++k) out[k] = lab::ret32();                          // the whole 48-byte frame
}
void __fastcall Slot357(void* self, void*, uint32_t b) { lab::rec(357, self, b); logFrame(); }
void __fastcall Slot355(void* self, void*, uint32_t* p, uint32_t a) {
    lab::rec(355, self, (uint32_t)((uint8_t*)p - (uint8_t*)g_frame), a);          // the frame pointer must be the frame's base
    logFrame();
    if (lab::ret32() & 1) p[lab::ret32() % 12] = lab::ret32();
}
uint32_t __fastcall M5C4090(uint32_t* ecx, uint32_t edx, uint32_t zero) {
    lab::rec(0x005C4090, nullptr, (uint32_t)((uint8_t*)ecx - (uint8_t*)g_frame), edx, zero);
    logFrame();
    for (int k = 0; k < 9; ++k) ecx[k] = lab::ret32();                           // everything from frame+12 to the end of the 48-byte frame
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00469FC0, 78, ZActor_vf369) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x00469FC0;
    lab::MockVT vt;
    vt.set(368, (void*)&Slot368);                                                // 0x5c0 (&frame)
    vt.set(357, (void*)&Slot357);                                                // 0x594 (b)
    vt.set(355, (void*)&Slot355);                                                // 0x58c (&frame, a)
    lab::CallMocks cm;
    cm.mock(0x005C4090, (void*)&M5C4090);
    cm.sites({0x0046A001});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 0, vt.slot);
        const uint32_t a = c.rng.u32();
        const uint32_t b = (c.rng.below(4) == 0) ? 0u : c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZActor_vf369(self, nullptr, a, b); });
    }
}

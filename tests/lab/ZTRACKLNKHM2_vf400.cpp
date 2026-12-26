// Differential test: ZTRACKLNKHM2_vf400 (0x0050B9D0, RET 8) against the original code.
// Globals: the two cheat bytes g_6AFB6D / g_6AFB6E (0 or not). Mocks: this->vf217 (logs the event pointers and a marker for the stack record, writes the 2-byte zone record and
// returns its pointer -- or a static record), 0x00484990 (logs the LOW WORD of its dword argument: the callee reads only the low byte; returns a scripted float in ST0).
// The real __ftol 0x005A145C runs on both sides. Event types 0..10 and random, the float at a2+0x21 drawn so that the damage crosses 9.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZTRACKLNKHM2_vf400.cpp"

namespace {
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
alignas(16) uint8_t g_self[0x10];
alignas(16) uint8_t g_a1[0x40];
alignas(16) uint8_t g_a2[0x40];
alignas(16) uint8_t g_w[0x10];

void* __fastcall M217(void* self, void*, void* z, void* p, void* q) {
    lab::rec(217, self, p, q, onStack(z) ? 0x57AC0000u : lab::u32Of(z));
    lab::put32(g_w, 0, lab::ret32());
    const uint32_t r = lab::ret32();
    const uint16_t w = (uint16_t)lab::ret32();
    memcpy(z, &w, 2);
    return (r & 3) == 0 ? (void*)g_w : z;
}
float __fastcall M484990(void* self, void*, uint32_t a) {
    lab::rec(0x00484990, self, a & 0xFFFFu);
    return lab::retF();
}
} // namespace

LAB_TEST(0x0050B9D0, 757, ZTRACKLNKHM2_vf400) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x0050B9D0;
    lab::CallMocks cm;
    cm.mock(0x00484990, (void*)&M484990);
    cm.sites({0x0050BA57, 0x0050BB3E, 0x0050BC6D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(217, (void*)&M217);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_a1, sizeof g_a1);
    sc.add(g_a2, sizeof g_a2);
    sc.add(g_w, sizeof g_w);
    sc.global(0x006AFB6D, 1);
    sc.global(0x006AFB6E, 1);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_a1, sizeof g_a1);
        lab::fill(c.rng, g_a2, sizeof g_a2);
        lab::fill(c.rng, g_w, sizeof g_w);
        sc.randomizeGlobals(c.rng);
        lab::putp(g_self, 0, vt.slot);
        const uint32_t x = c.rng.u32();
        const uint32_t ty = x % 14;
        lab::put32(g_a2, 0, ty < 11 ? ty : (ty == 11 ? 0xFFFFFFFFu : c.rng.u32()));
        const uint32_t s = (x >> 4) % 6;
        const float f = s == 0 ? 9.0f : s == 1 ? 10.0f : s == 2 ? 9.6f : s == 3 ? -12.0f : c.rng.f(-30.0f, 30.0f);
        lab::putF(g_a2, 0x21, f);
        if ((x >> 8) & 1) sc.setG<uint8_t>(0x006AFB6D, 0);
        if ((x >> 9) & 1) sc.setG<uint8_t>(0x006AFB6E, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, g_a1, g_a2); }, [&] { return h2::impl::ZTRACKLNKHM2_vf400(g_self, nullptr, g_a1, g_a2); });
    }
}

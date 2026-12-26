// Differential test: ZSlider_ctor (0x004C2EF0) against the original code. The two direct callees are mocked (tests/lab/callmock.h):
//   0x004BEF40  base constructor __thiscall(this, a1, a2, a3): scribbles random bytes over the base part [0, 0xF0) of the object (so the field/vtable stores must come AFTER it)
//   0x005ADE50  sub-object constructor __thiscall(this+0xC8, 4, 0): logs the values of the five fields stored before it and the vtable dword (not yet stored), then scribbles
//               over [0xC0, 0xF0) (so the byte store at +0xE8 must come AFTER it, and +0xC0/+0xC4 are stored BEFORE it)
// EAX = this (compared in full). The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSlider_ctor.cpp"

namespace {
alignas(16) uint8_t g_self[0x100];

uint32_t __fastcall M4BEF40(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x004BEF40, self, a1, a2, a3);
    for (uint32_t off = 0; off < 0xF0; off += 4) lab::put32(self, off, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5ADE50(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005ADE50, nullptr, a, b);                               // self = this + 0xC8 (the object itself is a fixed block: logged as an offset below)
    lab::g_env.log.push_back((uint32_t)((uint8_t*)self - g_self));
    static const uint32_t kOff[] = {0x00, 0xA4, 0xA8, 0xB4, 0xC0, 0xC4, 0xE8};
    for (uint32_t o : kOff) lab::g_env.log.push_back(lab::get32(g_self, o));      // fields stored before this call; vtable and +0xE8 not yet
    for (uint32_t off = 0xC0; off < 0xF0; off += 4) lab::put32(g_self, off, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004C2EF0, 139, ZSlider_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C2EF0;
    lab::CallMocks cm;
    cm.mock(0x004BEF40, (void*)&M4BEF40);
    cm.mock(0x005ADE50, (void*)&M5ADE50);
    cm.sites({0x004C2F1F, 0x004C2F55});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, a1, a2, a3); },
                  [&] { return h2::impl::ZSlider_ctor(g_self, nullptr, a1, a2, a3); });
    }
}

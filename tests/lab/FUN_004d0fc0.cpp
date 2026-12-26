// Differential test: FUN_004d0fc0 (0x004D0FC0) against the original code. Two callees are mocked at their call sites: 0x004D0F30 (__thiscall, RET 8, args (buf, a1); it writes ALL 36 bytes of the
// buffer with scripted data and logs ECX and a1 but not the buffer address: stack addresses differ between the runs) at 0x004D0FD2, and 0x005BC4B0 (__thiscall, RET 4, ECX = [this+8]) at
// 0x004D0FDF, which logs ECX and the 36 BYTES behind its pointer argument: a wrong buffer, a short buffer or a pointer to the wrong place shows as a different log. EAX = its result, compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_004d0fc0.cpp"

namespace {
uint32_t __fastcall M4D0F30(void* self, void*, void* buf, uint32_t a1) {
    lab::rec(0x004D0F30, self, a1);
    for (int i = 0; i < 9; ++i) { const uint32_t w = lab::ret32(); memcpy((uint8_t*)buf + 4 * i, &w, 4); }
    return lab::ret32();
}
uint32_t __fastcall M5BC4B0(void* self, void*, const void* buf) {
    lab::rec(0x005BC4B0, self);
    for (int i = 0; i < 9; ++i) { uint32_t w; memcpy(&w, (const uint8_t*)buf + 4 * i, 4); lab::g_env.log.push_back(w); }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004D0FC0, 43, FUN_004d0fc0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x004D0FC0;
    lab::CallMocks cm;
    cm.mock(0x004D0F30, (void*)&M4D0F30);
    cm.mock(0x005BC4B0, (void*)&M5BC4B0);
    cm.sites({0x004D0FD2, 0x004D0FDF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::FUN_004d0fc0(self, nullptr, a1); });
    }
}

// Differential test: ZOnScreenDisplay_ctor (0x00561860) against the original code. Lab v2: the base constructor 0x00455100 (__thiscall, RET 12 = 3 stack dwords) is mocked; it logs `this`,
// the three arguments (order and values) and the dwords the object holds AT the call (+0x000, +0x602, +0x611, +0x615, +0x671), then overwrites the whole 0x6B9+ byte object with a random
// non-trivial byte pattern (a real ZSTDOBJ constructor only writes the base part, but with a scribble every byte the ctor does NOT set must stay what the scribble left, and every byte
// it DOES set must change), so the post-state shows that the stores of the original come AFTER the call, which of them are bytes/dwords, their offsets and their values.
// The full EAX is compared (the original returns `this`; two different objects, so EAX must follow the pointer).
#include <cstring>
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZOnScreenDisplay_ctor.cpp"

namespace {
enum { kObj = 0x700 };
uint32_t __fastcall ZOSD_ctor_BaseMock(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00455100, self, a1, a2, a3);
    lab::g_env.log.push_back(lab::get32(self, 0x000));                  // the fields as they are AT the call (no store before it)
    lab::g_env.log.push_back(lab::get32(self, 0x602));
    lab::g_env.log.push_back(lab::get32(self, 0x611));
    lab::g_env.log.push_back(lab::get32(self, 0x615));
    lab::g_env.log.push_back(lab::get32(self, 0x671));
    const uint8_t b = static_cast<uint8_t>(2 + lab::ret32() % 0x3C);    // 2..0x3D: never one of the stored byte values 0, 1, 0xFF
    std::memset(self, b, kObj);
    lab::put32(self, 0x000, lab::ret32());                              // the real base constructor writes its own vtable
    lab::put32(self, 0x602, lab::ret32());
    lab::put32(self, 0x60C, lab::ret32());
    return lab::ret32();                                                // ignored by the original (it returns `this`)
}
} // namespace

LAB_TEST(0x00561860, 235, ZOnScreenDisplay_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);   // RET 12; EAX = this
    const Fn original = (Fn)0x00561860;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&ZOSD_ctor_BaseMock);
    cm.sites({0x00561874});                                            // the `call 0x00455100` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t obj[2][kObj];
    lab::Scene sc;
    sc.add(obj[0], sizeof obj[0]);
    sc.add(obj[1], sizeof obj[1]);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, obj[0], sizeof obj[0]);
        lab::fill(c.rng, obj[1], sizeof obj[1]);
        void* const self = obj[c.rng.u32() & 1];
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); },
                  [&] { return (uint32_t)(uintptr_t)h2::impl::ZOnScreenDisplay_ctor(self, nullptr, a1, a2, a3); });
    }
}

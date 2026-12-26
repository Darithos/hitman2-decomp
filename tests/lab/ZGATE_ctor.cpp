// Differential test: ZGATE_ctor (0x0043A5D0) against the original code. Lab v2: the base constructor 0x00455100 (__thiscall, 3 stack args, RET 12; site 0x0043A5FF) and 0x005BBFA0
// (__thiscall RET 8; site 0x0043A631) are mocked.
//   * the 0x00455100 mock logs a hash of the whole object BEFORE it writes (so the original must not have stored anything yet) and then fills the object with scripted random bytes
//     (the original must then store its fields over them, and read [this+8] AFTER that: the value is the mock's);
//   * the 0x005BBFA0 mock logs its `this` (= the dword read from [this+8]), both arguments and a hash of the whole object at that moment (every store the original does before the call
//     must already be there, every store it does after must not be);
//   * EAX must be `this` (full 32 bits) on the single path; the string op (rep stosd, 12 dwords at the odd address this+0x19) is checked byte for byte by the post-state compare of the
//     whole arena (a guard area around the object catches an over/under-run); the object is also placed at differently aligned addresses.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGATE_ctor.cpp"

namespace {
uint8_t* g_obj = nullptr;
uint32_t HashObj() {
    uint32_t h = 2166136261u;
    for (int i = 0; i < 0x80; ++i) h = (h ^ g_obj[i]) * 16777619u;
    return h;
}
uint32_t __fastcall Base(void* self, void*, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(0x00455100u, self, a1, a2, a3, HashObj());
    for (int i = 0; i < 0x70; i += 4) {
        const uint32_t v = lab::ret32();
        memcpy(static_cast<uint8_t*>(self) + i, &v, 4);
    }
    if ((lab::ret32() & 3) == 0) { const uint32_t z = 0; memcpy(static_cast<uint8_t*>(self) + 8, &z, 4); }       // also a null [this+8]
    return lab::ret32();
}
uint32_t __fastcall Sub(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005BBFA0u, self, a, b, HashObj());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0043A5D0, 142, ZGATE_ctor) {
    typedef void*(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);               // RET 12
    const Fn original = (Fn)0x0043A5D0;
    lab::CallMocks cm;
    cm.mock(0x00455100, (void*)&Base);
    cm.mock(0x005BBFA0, (void*)&Sub);
    cm.sites({0x0043A5FF, 0x0043A631});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t arena[0x200];
    lab::Scene sc;
    sc.add(arena, sizeof arena);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, arena, sizeof arena);
        uint8_t* const self = arena + 0x40 + (c.rng.u32() & 3);                          // unaligned this as well
        g_obj = self;
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3); }, [&] { return h2::impl::ZGATE_ctor(self, nullptr, a1, a2, a3); });
    }
}

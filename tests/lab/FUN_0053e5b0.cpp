// Differential test: FUN_0053e5b0 (0x0053E5B0, __thiscall, 1 stack arg, RET 4) against the original. Mocked (all __thiscall RET 4): 0x0042C0E0 / 0x0042BDE0 (write 4 scripted
// bytes through the pointer), 0x0042BE20 (writes 1 byte); each logs the stream and the pointer as an offset into `this` and returns a random EAX (the function's EAX is the last
// one with AL = 1). EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0053e5b0.cpp"

namespace {
uint8_t* T53E5B0_self = nullptr;
void T53E5B0_put(uint32_t id, void* self, uint8_t* p, int n) {
    lab::rec(id, self, (uint32_t)(p - T53E5B0_self));
    for (int i = 0; i < n; ++i) p[i] = (uint8_t)lab::ret32();
}
uint32_t __fastcall T53E5B0_M0E0(void* self, void*, uint8_t* p) { T53E5B0_put(0x0042C0E0, self, p, 4); return lab::ret32(); }
uint32_t __fastcall T53E5B0_MDE0(void* self, void*, uint8_t* p) { T53E5B0_put(0x0042BDE0, self, p, 4); return lab::ret32(); }
uint32_t __fastcall T53E5B0_ME20(void* self, void*, uint8_t* p) { T53E5B0_put(0x0042BE20, self, p, 1); return lab::ret32(); }
} // namespace

LAB_TEST(0x0053E5B0, 362, FUN_0053e5b0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0053E5B0;
    lab::CallMocks cm;
    cm.mock(0x0042C0E0, (void*)&T53E5B0_M0E0);
    cm.mock(0x0042BDE0, (void*)&T53E5B0_MDE0);
    cm.mock(0x0042BE20, (void*)&T53E5B0_ME20);
    cm.sites({0x0053E5D6, 0x0053E5DE, 0x0053E5E9, 0x0053E5F4, 0x0053E5FF, 0x0053E60A, 0x0053E61E, 0x0053E62C, 0x0053E63A, 0x0053E648, 0x0053E656, 0x0053E664,
              0x0053E672, 0x0053E680, 0x0053E68E, 0x0053E69C, 0x0053E6AA, 0x0053E6B8, 0x0053E6C6, 0x0053E6D4, 0x0053E6E2, 0x0053E6F0, 0x0053E6FE, 0x0053E70C});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x130];
    alignas(16) uint8_t strm[0x20];
    T53E5B0_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); }, [&] { return h2::impl::FUN_0053e5b0(self, nullptr, strm); });
    }
}

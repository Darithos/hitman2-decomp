// Differential test: ZPANEL_ctor (0x004C0DD0) against the original code. The ZWINGROUP constructor 0x004B9010 (__thiscall, 3 stack args, RET 12) is mocked: it logs `this` and the three
// arguments, and OVERWRITES the vtable dword and several other fields of the object with scripted values (like the real base constructor does), so a vtable store done before the
// call instead of after it shows up in the post-state. EAX must be exactly `this` (the original ends in `mov eax,esi`), compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZPANEL_ctor.cpp"

namespace {
uint32_t __fastcall M4B9010(void* self, void*, uint32_t a, uint32_t b, uint32_t c3) {
    lab::rec(0x004B9010, self, a, b, c3);
    lab::put32(self, 0, lab::ret32());                    // base vtable (the derived constructor must overwrite it afterwards)
    lab::put32(self, 0x5C, lab::ret32());                 // other base fields
    lab::put32(self, 8, lab::ret32());
    return lab::ret32();                                  // result unused by the caller (EAX is overwritten with `this`)
}
} // namespace

LAB_TEST(0x004C0DD0, 37, ZPANEL_ctor) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004C0DD0;
    lab::CallMocks cm;
    cm.mock(0x004B9010, (void*)&M4B9010);
    cm.sites({0x004C0DE4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t blk[0x90];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        uint8_t* const self = blk + c.rng.below(8);                  // odd / unaligned `this` too: EAX must be exactly the pointer
        const uint32_t a = c.rng.u32(), b = c.rng.u32(), d = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b, d); }, [&] { return h2::impl::ZPANEL_ctor(self, nullptr, a, b, d); });
    }
}

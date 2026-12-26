// Differential test: ZBUTTON_vf111 (0x004BEAF0) against the original code. Lab v2: the base copy 0x004BF080 (__thiscall, 1 stack arg, RET 4) is mocked; the mock logs
// this + other and scribbles scripted bytes over `this` AND over the four source fields of `other`, so the order (base call first; the sources are read afterwards, one
// dword at a time, each store before the next load) and the exact set of bytes written show up in the post-state. `other` is also tested equal to / overlapping `this`
// (same buffer at a 4-byte shift): then the load order matters. EAX (the last loaded dword, other->0xAC) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZBUTTON_vf111.cpp"

namespace {
uint32_t __fastcall Mock4BF080(void* self, void*, uint8_t* other) {
    lab::rec(0x004BF080, self, other);
    lab::put32(self, 0x6C, lab::ret32());
    lab::put32(self, 0x70, lab::ret32());
    if (lab::ret32() & 1) {                                              // sometimes the base copy changes `other` too: the sources must be read AFTER the call
        lab::put32(other, 0xA4, lab::ret32());
        lab::put32(other, 0xA8, lab::ret32());
        lab::put32(other, 0xAC, lab::ret32());
        lab::put32(other, 0xB0, lab::ret32());
    }
    if (lab::ret32() & 1) {                                              // ... or the destination fields
        lab::put32(self, 0xA4, lab::ret32());
        lab::put32(self, 0xAC, lab::ret32());
    }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004BEAF0, 67, ZBUTTON_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004BEAF0;
    lab::CallMocks cm;
    cm.mock(0x004BF080, (void*)&Mock4BF080);
    cm.sites({0x004BEAF9});                                                           // the `call 0x004bf080` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t buf[0x300];
    alignas(16) uint8_t oth[0x100];
    lab::Scene sc;
    sc.add(buf, sizeof buf);
    sc.add(oth, sizeof oth);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, buf, sizeof buf);
        lab::fill(c.rng, oth, sizeof oth);
        uint8_t* self = buf + 0x10;
        uint8_t* other = oth;
        switch (c.rng.below(6)) {
            case 0: case 1: break;                                                    // separate objects
            case 2: other = self; break;                                              // the same object
            case 3: other = self + 4; break;                                          // `other` shifted up: other->0xA4 is this->0xA8 ...
            case 4: other = self - 4; break;                                          // `other` shifted down
            default: other = self + 8; break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other); }, [&] { return h2::impl::ZBUTTON_vf111(self, nullptr, other); });
    }
}

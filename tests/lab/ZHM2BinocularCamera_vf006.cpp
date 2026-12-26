// Differential test: ZHM2BinocularCamera_vf006 (0x004EBFA0) against the original code. Lab v2: every direct call is mocked:
//   0x00435940  base load, __thiscall(this, stream) RET 4. Result: AL = 0 in a quarter of the cases (with random bits above: the original tests AL only), AL != 0 with the upper 24 bits
//               zero or random otherwise. On AL = 0 the original returns this result unchanged in EAX (full 32 bits compared), else (result of 0x004EBB10 & ~0xFF) | 1.
//   0x0042BE20 (bool*), 0x0042BDE0 (int*), 0x0042BEE0 (float*)  operator>> on the stream, __thiscall(stream, dest) RET 4: log stream and dest, write a scripted value of the right width into
//               dest (so the post-state shows that the right field address was passed), and return a random full EAX. The original uses the result of the FOURTH operator>> (0x0042BDE0 for
//               this+0x1CC) as the ECX of the fifth call, so the log (which holds `this` of every call) shows whether the result is chained.
//   0x004EBB10  __thiscall(this), no stack args, plain RET: logs this, writes scripted dwords into +0x192 / +0x196 and returns a random full EAX (it reaches EAX through `mov al,1`).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZHM2BinocularCamera_vf006.cpp"

namespace {
uint32_t __fastcall M435940(void* self, void*, void* stream) {
    lab::rec(0x00435940, self, stream);
    uint32_t r = lab::ret32();
    switch (lab::ret32() & 3) {
        case 0: r &= 0xFFFFFF00u; break;                        // AL = 0, junk above
        case 1: r = (r & 0xFFu) | 1u; break;                    // AL != 0, upper bits zero
        case 2: r = (r & 0xFFFFFF00u) | (1u + (lab::ret32() & 0x7Fu)); break;
        default: break;                                         // fully random (AL = 0 once in 256)
    }
    return r;
}
uint32_t __fastcall MBool(void* stream, void*, uint8_t* dest) {
    lab::rec(0x0042BE20, stream, dest);
    *dest = static_cast<uint8_t>(lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall MInt(void* stream, void*, uint32_t* dest) {
    lab::rec(0x0042BDE0, stream, dest);
    lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall MFloat(void* stream, void*, uint32_t* dest) {
    lab::rec(0x0042BEE0, stream, dest);
    lab::put32(dest, 0, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M4EBB10(void* self, void*) {
    lab::rec(0x004EBB10, self);
    lab::put32(self, 0x192, lab::ret32());
    lab::put32(self, 0x196, lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004EBFA0, 121, ZHM2BinocularCamera_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004EBFA0;
    lab::CallMocks cm;
    cm.mock(0x00435940, (void*)&M435940);
    cm.mock(0x0042BE20, (void*)&MBool);
    cm.mock(0x0042BDE0, (void*)&MInt);
    cm.mock(0x0042BEE0, (void*)&MFloat);
    cm.mock(0x004EBB10, (void*)&M4EBB10);
    cm.sites({0x004EBFA9, 0x004EBFC0, 0x004EBFCE, 0x004EBFDC, 0x004EBFF1, 0x004EBFF8, 0x004EC006, 0x004EC00D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZHM2BinocularCamera_vf006(self, nullptr, stream); });
    }
}

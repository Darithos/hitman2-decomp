// Differential test: ZBoxPrimitive_vf111 (0x0044BE70) against the original code. Lab v2: the direct call 0x0043C870 (a stub: mov eax,[ecx]; jmp [eax+0x4C]) is mocked,
// vtable slot 46 is a vtable mock.
//   The base-copy mock rewrites the source's 3 dwords at +0x18 and swaps the object's vtable half of the time: both are read AFTER the call in the original.
//   One third of the cases use an `other` that overlaps `this` (+-4, +-8): the interleaved load/store order shows.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBoxPrimitive_vf111.cpp"

namespace {
void* g_vtB = nullptr;                                                 // the second vtable (slot 46 logs a different id)
uint32_t __fastcall ZBoxPrimitive_vf111_Base(void* self, void*, uint32_t other) {   // __thiscall, 1 stack arg (RET 4)
    lab::rec(0x0043C870, self, other);
    const uint32_t r = lab::ret32();
    uint8_t* const o = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(other));
    if (r & 1u) for (unsigned k = 0; k < 3; ++k) lab::put32(o, 0x18 + 4 * k, lab::ret32());
    if (r & 2u) lab::putp(self, 0, g_vtB);
    return lab::ret32();
}
}

LAB_TEST(0x0044BE70, 49, ZBoxPrimitive_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, const void*);             // RET 4; EAX = the vf46 result
    const Fn original = (Fn)0x0044BE70;
    lab::MockVT vtA, vtB;
    vtA.set(46, (void*)&lab::MockU32<46, uint32_t>::fn);               // call [vtable+0xB8], 1 stack arg; random full EAX
    vtB.set(46, (void*)&lab::MockU32<0x1046, uint32_t>::fn);
    g_vtB = vtB.slot;
    lab::CallMocks cm;
    cm.mock(0x0043C870, (void*)&ZBoxPrimitive_vf111_Base);
    cm.sites({0x0044BE79});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t blk[0x100], oth[0x40];
    lab::Scene sc;
    sc.add(blk, sizeof blk);
    sc.add(oth, sizeof oth);
    uint8_t* const self = blk + 0x80;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, blk, sizeof blk);
        lab::fill(c.rng, oth, sizeof oth);
        lab::putp(self, 0, vtA.slot);
        const uint8_t* other = oth;
        switch (i % 6) {
            case 0: other = self + 4; break;
            case 1: other = self - 4; break;
            case 2: other = self + 8; break;
            case 3: other = self - 8; break;
            default: break;                                             // separate object
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, other); }, [&] { return h2::impl::ZBoxPrimitive_vf111(self, nullptr, other); });
    }
}

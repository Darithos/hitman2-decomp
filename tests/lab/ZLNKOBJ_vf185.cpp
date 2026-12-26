// Differential test: ZLNKOBJ_vf185 (0x0047F520) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, lab::SysIf; the engine object at +0x98 is only passed on).
// The 4th stack argument is a chunk list built by the test: header (+4 flags, +0xC count, +0x10 index), chunks of (tag, flags|size, data) where the tag is "EMAN" (0x4E414D45) at a random
// chunk, or random; flags in the top two bits of the chunk's second dword take every value (0, 0x40.., 0x80.., 0xC0..), sizes are in the low 30 bits. The count is <= 0 / smaller than the position
// of the EMAN chunk / larger. Direct call 0x004206E0 (RegisterZMsg, __thiscall, 4 stack args, RET 0x10) is mocked (logs ECX and the four arguments: the string pointer is the thing under test,
// the address of the .data global 0x006877F4 and 0x690 are constants); `this` has a mock vtable with slot 71 (3 stack args, receives the zero-extended low word of the mock's result, returns
// a full random EAX: the original keeps only bits 8..31 of it).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKOBJ_vf185.cpp"

namespace {
const uint32_t kEman = 0x4E414D45u;
}

LAB_TEST(0x0047F520, 179, ZLNKOBJ_vf185) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t, const void*);   // RET 0x10
    const Fn original = (Fn)0x0047F520;
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x0047F589});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t list[0x500];
    lab::MockVT selfVt;
    selfVt.set(71, (void*)&lab::MockU32<71, uint32_t, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list, sizeof list);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list, sizeof list);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        // ---- the chunk list
        const uint32_t mode = c.rng.below(10);
        const bool neg = mode >= 2;                                   // flags negative (has chunks): 80 %
        const bool b30 = (c.rng.u32() & 1) != 0;
        uint32_t fl = (c.rng.u32() & 0x3FFFFFFFu) | (neg ? 0x80000000u : 0u);
        fl = b30 ? (fl | 0x40000000u) : (fl & ~0x40000000u);
        lab::put32(list, 4, fl);
        const uint32_t m = c.rng.below(6);
        lab::put32(list, 0x10, m);
        uint32_t off = b30 ? 0x14u + 4u * m : 0x10u;
        const uint32_t nChunks = 1 + c.rng.below(7);
        const uint32_t eman = c.rng.below(nChunks + 2);              // index of the EMAN chunk (>= nChunks: none)
        for (uint32_t k = 0; k < nChunks + 3; ++k) {                // 3 filler chunks after the last real one: a count above nChunks never walks into unwritten data
            const uint32_t size = k < nChunks ? 8u + 4u * c.rng.below(11) : 8u;      // 8 .. 0x30
            lab::put32(list, off, k == eman ? kEman : (c.rng.u32() | 0x80000000u));  // never "EMAN" by accident
            lab::put32(list, off + 4, (c.rng.u32() & 0xC0000000u) | size);
            off += size;
        }
        // chunk count: <= 0, below / at / above the EMAN position
        switch (c.rng.below(8)) {
            case 0: lab::put32(list, 0xC, 0u); break;
            case 1: lab::put32(list, 0xC, 0x80000000u | c.rng.u32()); break;
            case 2: lab::put32(list, 0xC, eman); break;               // may be 0 or stop one before the EMAN chunk
            case 3: lab::put32(list, 0xC, eman + 1); break;           // exactly reaches the EMAN chunk
            default: lab::put32(list, 0xC, 1 + c.rng.below(nChunks + 2)); break;
        }
        const uint32_t a1 = c.rng.u32(), a2 = c.rng.u32(), a3 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1, a2, a3, list); }, [&] { return h2::impl::ZLNKOBJ_vf185(self, nullptr, a1, a2, a3, list); });
    }
}

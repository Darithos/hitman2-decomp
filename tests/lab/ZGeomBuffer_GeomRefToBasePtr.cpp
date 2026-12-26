// Differential test: ZGeomBuffer_GeomRefToBasePtr (0x00428400, __thiscall, 1 stack arg, RET 4) against the original. Direct call 0x00472240 (__thiscall, no stack args, returns a pointer
// into the test buffer) and virtual slot 5 of the handle object [this+8] (1 argument, MockBool: AL = 0/1 with junk in the upper bits) are mocked. Refs: 0, direct (bit 30) with small offsets whose
// flag dword has / has not bit 26, indexed (random low bits, the mask [obj+0x10] is 0..7).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGeomBuffer_GeomRefToBasePtr.cpp"

LAB_TEST(0x00428400, 101, ZGeomBuffer_GeomRefToBasePtr) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00428400;
    lab::MockVT vt;
    vt.set(5, (void*)&lab::MockBool<5, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t obj[0x40];
    alignas(16) uint8_t tbl[8 * 4];
    alignas(16) uint8_t buf[0x100];
    lab::g_retPtrs = {buf};
    lab::CallMocks cm;
    cm.mock(0x00472240, (void*)&lab::MockPtr<0x00472240>::fn);
    cm.sites({0x0042841E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(tbl, sizeof tbl);
    sc.add(buf, sizeof buf);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, tbl, sizeof tbl);
        lab::fill(c.rng, buf, sizeof buf);
        lab::putp(self, 8, obj);
        lab::putp(self, 0xC, tbl);
        lab::putp(obj, 0, vt.slot);
        lab::put32(obj, 0x10, c.rng.below(8));
        if (c.rng.below(2)) lab::put32(buf, 0x3C + (c.rng.below(0x40) & ~3u) , c.rng.u32());
        uint32_t ref;
        switch (c.rng.below(5)) {
            case 0: ref = 0; break;
            case 1: ref = 0x40000000u | c.rng.below(0x80); break;
            case 2: ref = 0x40000000u | 0x3Cu | (c.rng.below(2) ? 0u : 0u); break;
            default: ref = c.rng.u32() & 0xBFFFFFFFu; break;
        }
        // make the flag dword at the direct target sometimes carry bit 26 and sometimes not
        if ((ref & 0x40000000u) && (ref & 0x3FFFFFFFu) < 0xC0) {
            const uint32_t o = (ref & 0x3FFFFFFFu) + 0x3C;
            lab::put32(buf, o, c.rng.below(2) ? (lab::get32(buf, o) | 0x04000000u) : (lab::get32(buf, o) & ~0x04000000u));
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, ref); }, [&] { return h2::impl::ZGeomBuffer_GeomRefToBasePtr(self, nullptr, ref); });
    }
}

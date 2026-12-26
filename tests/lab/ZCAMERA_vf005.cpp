// Differential test: ZCAMERA_vf005 (0x00435730) against the original code (RET 4, a serialiser: EAX = (last operator<< result & ~0xFF) | 1, or the 0x0043BBF0 result when its AL is 0).
// Direct callees mocked: 0x0043BBF0 (base writer: AL random 0/1, upper bits random), 0x0042BDC0 / 0x0042BE00 / 0x0042BE80 (operator<<: log `this` = the stream, the value or pointer; random full EAX),
// 0x00424310 (GeomPtrToRef, ECX = sys->0x98); stream slot 4 (write n bytes: ptr, n). Global: g_pSysInterface (sysif.h). The array elements this+0x20+4*i are pointers to element blocks (+0x54 read);
// the count this+0x28 is 0..2 (the loop would walk onto the count itself beyond that, as in the original).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZCAMERA_vf005.cpp"

LAB_TEST(0x00435730, 520, ZCAMERA_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00435730;
    lab::MockVT svt;
    svt.set(4, (void*)&lab::MockU32<4, const void*, uint32_t>::fn);
    lab::CallMocks cm;
    cm.mock(0x0043BBF0, (void*)&lab::MockBool<0x0043BBF0, void*>::fn);
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);
    cm.mock(0x0042BE00, (void*)&lab::MockU32<0x0042BE00, uint32_t>::fn);
    cm.mock(0x0042BE80, (void*)&lab::MockU32<0x0042BE80, const void*>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x00435739, 0x0043574E, 0x00435772, 0x0043577A, 0x0043579B, 0x004357A3, 0x004357BB, 0x004357C3, 0x004357CE, 0x004357D9, 0x004357E4, 0x004357EF, 0x004357FA, 0x00435805, 0x00435810,
              0x0043581B, 0x00435826, 0x00435831, 0x0043583C, 0x00435847, 0x00435852, 0x0043585D, 0x00435868, 0x00435873, 0x0043587E, 0x00435889, 0x004358B9, 0x004358C7, 0x004358D5, 0x004358E3,
              0x004358F1, 0x004358FF, 0x0043590D, 0x0043591D, 0x0043592B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t strm[0x40];
    alignas(16) uint8_t el[2][0x60];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    for (auto& e : el) sc.add(e, sizeof e);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        for (auto& e : el) lab::fill(c.rng, e, sizeof e);
        sys.fill(c.rng);
        lab::putp(strm, 0, svt.slot);
        lab::putp(self, 0x20, el[0]);
        lab::putp(self, 0x24, el[1]);
        lab::put32(self, 0x28, c.rng.u32() % 3);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); }, [&] { return h2::impl::ZCAMERA_vf005(self, nullptr, strm); });
    }
}

// Differential test: ZCAMERA_vf006 (0x00435940) against the original code (RET 4, a deserialiser: EAX = (last operator>> result & ~0xFF) | 1, or the 0x0043BC30 result when its AL is 0).
// Direct callees mocked: 0x0043BC30 (base reader: AL random 0/1), 0x0042BDE0 / 0x0042BE20 / 0x0042BEA0 (operator>>: log `this` = the stream and WHICH FIELD OF THE CAMERA the pointer addresses
// (0xFFFFFFFF = not inside the camera block: the scratch dword on the original's stack), then WRITE the value into the pointer, 1 / 4 / 12 bytes; the count at this+0x28 reads as 0..2),
// 0x00424320 / 0x00424330 (ECX = sys->0x98); stream slot 6 (read n bytes: ptr, n). Global: g_pSysInterface (sysif.h).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZCAMERA_vf006.cpp"

namespace {
uint8_t* g_self = nullptr;
uint32_t offOf(const void* p) {
    const uint8_t* q = (const uint8_t*)p;
    return (q >= g_self && q < g_self + 0x200) ? (uint32_t)(q - g_self) : 0xFFFFFFFFu;
}
uint32_t __fastcall M42BDE0(void* self, void*, uint32_t* p) {
    const uint32_t off = offOf(p);
    lab::rec(0x0042BDE0u, self, off);
    if (off == 0x28) memcpy(p, &(const uint32_t&)(lab::ret32() % 3), 4);
    else { const uint32_t v = lab::ret32(); memcpy(p, &v, 4); }
    return lab::ret32();
}
uint32_t __fastcall M42BE20(void* self, void*, uint8_t* p) {
    lab::rec(0x0042BE20u, self, offOf(p));
    *p = (uint8_t)lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M42BEA0(void* self, void*, uint32_t* p) {
    lab::rec(0x0042BEA0u, self, offOf(p));
    for (int k = 0; k < 3; ++k) { const uint32_t v = lab::ret32(); memcpy((uint8_t*)p + 4 * k, &v, 4); }
    return lab::ret32();
}
uint32_t __fastcall MRead(void* self, void*, uint8_t* p, uint32_t n) {
    lab::rec(6, self, offOf(p), n);
    memset(p, (int)(lab::ret32() & 0xFF), n);
    for (int k = 0; k < 2; ++k) { const uint32_t v = lab::ret32(); memcpy(p + 4 * k, &v, 4); }
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00435940, 567, ZCAMERA_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00435940;
    lab::MockVT svt;
    svt.set(6, (void*)&MRead);
    lab::CallMocks cm;
    cm.mock(0x0043BC30, (void*)&lab::MockBool<0x0043BC30, void*>::fn);
    cm.mock(0x0042BDE0, (void*)&M42BDE0);
    cm.mock(0x0042BE20, (void*)&M42BE20);
    cm.mock(0x0042BEA0, (void*)&M42BEA0);
    cm.mock(0x00424320, (void*)&lab::MockU32<0x00424320, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x0043594A, 0x00435960, 0x00435979, 0x0043598F, 0x004359B2, 0x004359C8, 0x004359D7, 0x004359ED, 0x004359FE, 0x00435A09, 0x00435A14, 0x00435A1F, 0x00435A2A, 0x00435A35, 0x00435A40,
              0x00435A4B, 0x00435A56, 0x00435A61, 0x00435A6C, 0x00435A77, 0x00435A82, 0x00435A8D, 0x00435A98, 0x00435AA3, 0x00435AAE, 0x00435AB9, 0x00435AE7, 0x00435AF5, 0x00435B03, 0x00435B11,
              0x00435B1F, 0x00435B2D, 0x00435B3B, 0x00435B53, 0x00435B5F});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t strm[0x40];
    g_self = self;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(strm, sizeof strm);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, strm, sizeof strm);
        sys.fill(c.rng);
        lab::putp(strm, 0, svt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, strm); }, [&] { return h2::impl::ZCAMERA_vf006(self, nullptr, strm); });
    }
}

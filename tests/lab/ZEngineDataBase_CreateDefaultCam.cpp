// Differential test: ZEngineDataBase_CreateDefaultCam (0x0041F1C0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h); sys->0x98 (engine block)
// holds at +0xAD8 a factory object (vtable slot 158 returns one of two mock cameras). The camera mock objects have vtable slots 60 and 29 (29 gets the 12-byte local: logged by value).
// Direct call 0x005BBFA0 (ECX = cam->0x08) is mocked. cam == null drives the factory path, cam != null the direct path. The returned EAX (the camera) and every write to the
// camera block (+0x44 OR, +0x48, +0x68 from sys->0x84) are compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZEngineDataBase_CreateDefaultCam.cpp"

namespace {
uint32_t __fastcall M29(void* self, void*, const uint32_t* v) {             // __thiscall, 1 stack arg: logs the 12-byte local by value
    lab::rec(29, self, v[0], v[1], v[2]);
    return lab::ret32();
}
}

LAB_TEST(0x0041F1C0, 158, ZEngineDataBase_CreateDefaultCam) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0041F1C0;
    lab::CallMocks cm;
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, uint32_t, uint32_t>::fn);
    cm.sites({0x0041F250});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtFac, vtCam;
    vtFac.set(158, (void*)&lab::MockPtr<158, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    vtCam.set(60, (void*)&lab::MockU32<60, uint32_t, uint32_t>::fn);
    vtCam.set(29, (void*)&M29);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t fac[0x40];
    alignas(16) uint8_t cams[2][0x100];
    lab::g_retPtrs = {cams[0], cams[1]};
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(fac, sizeof fac);
    sc.add(cams, sizeof cams);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, fac, sizeof fac);
        lab::fill(c.rng, cams, sizeof cams);
        lab::putp(fac, 0, vtFac.slot);
        lab::putp(cams[0], 0, vtCam.slot);
        lab::putp(cams[1], 0, vtCam.slot);
        sys.fill(c.rng);
        lab::putp(sys.engine, 0xAD8, fac);
        void* const cam = c.rng.coin() ? nullptr : (void*)cams[c.rng.below(2)];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, cam); }, [&] { return (uint32_t)(uintptr_t)h2::impl::ZEngineDataBase_CreateDefaultCam(self, nullptr, cam); });
    }
}

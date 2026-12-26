// Differential test: FUN_005476b0 (0x005476B0; thiscall, one stack argument, RET 4) against the original. Global fixture: g_pSysInterface (lab::SysIf, the engine object at +0x98).
// Direct callees mocked (ECX = stream resp. engine object, one stack argument each, RET 4): 0x0042BDE0 (>>int*: writes a scripted dword THROUGH the pointer = the original's own argument slot, logs the
// dword, never the stack address), 0x0042BEE0 (>>float*: writes 0x24 bytes through the pointer, logs the pointer), 0x0042BE20 (>>bool*: writes one byte, logs the pointer),
// 0x00424330 (GeomRefToPtr: random full EAX; its real code writes all of EAX). The original ends `mov al,1` over the last GeomRefToPtr result: full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005476b0.cpp"

namespace {
alignas(16) uint8_t g_self_5476b0[0xA0];
uint32_t __fastcall MRI_5476b0(void* self, void*, uint32_t* p) {
    lab::rec(0x0042BDE0, self);
    const uint32_t v = lab::ret32();
    memcpy(p, &v, 4);
    lab::g_env.log.push_back(v);
    return lab::ret32();
}
uint32_t __fastcall MRF_5476b0(void* self, void*, uint8_t* p) {
    lab::rec(0x0042BEE0, self, (uint32_t)(uintptr_t)p);
    for (int k = 0; k < 0x24; ++k) p[k] = (uint8_t)lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall MRB_5476b0(void* self, void*, uint8_t* p) {
    lab::rec(0x0042BE20, self, (uint32_t)(uintptr_t)p);
    *p = (uint8_t)lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x005476B0, 310, FUN_005476b0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x005476B0;
    alignas(16) uint8_t stream[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(g_self_5476b0, sizeof g_self_5476b0);
    sc.add(stream, sizeof stream);
    sys.declare(sc);
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&MRI_5476b0);
    cm.mock(0x0042BEE0, (void*)&MRF_5476b0);
    cm.mock(0x0042BE20, (void*)&MRB_5476b0);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x005476C1, 0x005476D7, 0x005476E6, 0x005476FC, 0x0054770B, 0x00547721, 0x0054772F, 0x0054773A, 0x00547745, 0x00547750, 0x00547767, 0x0054777C, 0x00547790, 0x005477A5, 0x005477BD,
              0x005477D2});
    if (!cm.ok()) { c.fail("call mock setup"); return; }
    lab::g_env.log.reserve(1 << 16);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self_5476b0, sizeof g_self_5476b0);
        lab::fill(c.rng, stream, sizeof stream);
        sys.fill(c.rng);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self_5476b0, stream); }, [&] { return h2::impl::FUN_005476b0(g_self_5476b0, nullptr, stream); });
    }
}

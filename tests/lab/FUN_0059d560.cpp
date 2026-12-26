// Differential test: FUN_0059d560 (0x0059D560, thiscall, RET 0xC) against the original code. Direct callees mocked (callmock.h): 0x0059C890 (RET 8: out buffer + value; fills the whole 8-byte local
// with scripted bytes) and 0x0059C9C0 (__thiscall, RET 0x14: 5 stack arguments; logs the buffer BYTES (the local's address differs between the runs) and answers zero about half of the time),
// so the first-query, second-query-true and second-query-false paths are all driven. The flag byte (arg 3) lives in a Scene block and is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0059d560.cpp"

namespace {
uint32_t __fastcall M_59C890(void* ecxv, void*, uint8_t* buf, uint32_t a1) {
    lab::rec(0x0059C890, ecxv, a1);
    for (int k = 0; k < 8; ++k) buf[k] = (uint8_t)lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M_59C9C0(void* ecxv, void*, uint32_t a0, const uint8_t* buf, uint32_t a2, uint32_t a3, uint32_t a4) {
    lab::rec(0x0059C9C0, ecxv, a0, a2, a3, a4);
    for (int k = 0; k < 8; ++k) lab::g_env.log.push_back(buf[k]);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
} // namespace

LAB_TEST(0x0059D560, 116, FUN_0059d560) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint8_t*);
    const Fn original = (Fn)0x0059D560;
    lab::CallMocks cm;
    cm.mock(0x0059C890, (void*)&M_59C890);
    cm.mock(0x0059C9C0, (void*)&M_59C9C0);
    cm.sites({0x0059D57B, 0x0059D595, 0x0059D5C0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t obj[0x20];
    alignas(16) uint8_t flag[8];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(flag, sizeof flag);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, flag, sizeof flag);
        lab::putp(self, 0, obj);
        const uint32_t a0 = c.rng.u32(), a1 = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a0, a1, flag); }, [&] { return h2::impl::FUN_0059d560(self, nullptr, a0, a1, flag); });
    }
}

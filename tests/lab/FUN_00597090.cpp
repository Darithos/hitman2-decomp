// Differential test: FUN_00597090 (0x00597090, __thiscall(stream), RET 4) against the original code. Direct callees mocked (thiscall, ECX = stream, ONE stack argument = a destination pointer,
// RET 4): 0x0042BDE0 (writes a scripted dword through the pointer; logs the pointer when it lies in this, else a stack marker: the original reads two values into stack slots), 0x0042BEA0 (vector),
// 0x0042BE20 (byte; both write scripted bytes); 0x00424330 (thiscall, ECX = [g_pSysInterface+0x98], one stack arg = the value read, random EAX stored into this). Stream slot 6 (two stack args)
// via MockVT. g_pSysInterface = lab::SysIf. EAX compared in full ((last R32 EAX & ~0xFF) | 1).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00597090.cpp"

namespace {
uint8_t* g7090Self = nullptr;
uint32_t k7090_Where(void* p) {
    const uint8_t* b = (const uint8_t*)p;
    return (b >= g7090Self && b < g7090Self + 0x80) ? (uint32_t)(uintptr_t)p : 0x57AC0000u;
}
uint32_t __fastcall k7090_R32(void* self, void*, void* p) {
    lab::rec(0x0042BDE0, self, k7090_Where(p));
    const uint32_t v = lab::ret32(); memcpy(p, &v, 4);
    return lab::ret32();
}
uint32_t __fastcall k7090_RVec(void* self, void*, void* p) {
    lab::rec(0x0042BEA0, self, k7090_Where(p));
    for (int k = 0; k < 3; ++k) { const uint32_t v = lab::ret32(); memcpy((uint8_t*)p + 4 * k, &v, 4); }
    return lab::ret32();
}
uint32_t __fastcall k7090_R8(void* self, void*, void* p) {
    lab::rec(0x0042BE20, self, k7090_Where(p));
    *(uint8_t*)p = (uint8_t)lab::ret32();
    return lab::ret32();
}
}

LAB_TEST(0x00597090, 337, FUN_00597090) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x00597090;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&k7090_R32);
    cm.mock(0x0042BEA0, (void*)&k7090_RVec);
    cm.mock(0x0042BE20, (void*)&k7090_R8);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x0059709F, 0x005970AA, 0x005970B5, 0x005970C0, 0x005970CB, 0x005970D6, 0x005970E1, 0x005970EC, 0x005970F7, 0x00597102, 0x00597127, 0x00597132,
              0x0059713D, 0x00597148, 0x00597153, 0x0059715F, 0x00597175, 0x00597184, 0x0059719A, 0x005971A8, 0x005971B3, 0x005971BE, 0x005971C9, 0x005971D4});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80], stream[0x20];
    g7090Self = self;
    lab::MockVT vt;
    vt.set(6, (void*)&lab::MockU32<6, uint32_t, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(stream, sizeof stream);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        sys.fill(c.rng);
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, stream); }, [&] { return h2::impl::FUN_00597090(self, nullptr, stream); });
    }
}

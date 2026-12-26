// Differential test: ZLIST_ActionController_ClassInfo_init (0x00488910) against the original code. The only call, 0x00447B50 (__thiscall, 13 stack dwords, RET 52), is mocked:
// the mock logs `this` (the static ClassInfo address) and all 13 arguments (including the 16-byte record passed by value) and returns a full random 32-bit EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLIST_ActionController_ClassInfo_init.cpp"

LAB_TEST(0x00488910, 72, ZLIST_ActionController_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x00488910;
    lab::CallMocks cm;
    cm.mock(0x00447B50, (void*)&lab::MockU32<0x00447B50, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00488950});                                                          // the `call 0x00447b50` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006ABD90), 0x40);                               // the static ClassInfo object (the call's `this`): neither side may write it directly
    for (int i = 0; i < 3000; ++i)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::ZLIST_ActionController_ClassInfo_init(nullptr, nullptr); });
}

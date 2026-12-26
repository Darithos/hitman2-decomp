// Differential test: ZPICOBJ_CameraFog_ClassInfo_init (0x004AE7D0) against the original code. The extended ClassInfo constructor 0x00447B50 is mocked (ECX = static ClassInfo 0x006AD3C0,
// 13 stack dwords = RET 52: the original passes a 16-byte struct by value among them). The mock logs `this` and all 13 arguments (so the argument ORDER and the struct contents are
// compared) and returns a random full EAX, which must come back unchanged (the original returns the callee's EAX).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZPICOBJ_CameraFog_ClassInfo_init.cpp"

LAB_TEST(0x004AE7D0, 69, ZPICOBJ_CameraFog_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();                         // void(void) in the source; EAX is whatever the last call left there
    const Fn original = (Fn)0x004AE7D0;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x00447B50, (void*)&lab::MockU32<0x00447B50, U, U, U, U, U, U, U, U, U, U, U, U, U>::fn);   // __thiscall, 13 stack args (RET 52), result in EAX
    cm.sites({0x004AE80D});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006AD3C0), 0x30);      // the static ClassInfo object: neither side may write it directly
    for (int i = 0; i < 3000; ++i) {
        void* const junkEcx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));   // our version ignores ECX/EDX
        void* const junkEdx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); },
                  [&] { return h2::impl::ZPICOBJ_CameraFog_ClassInfo_init(junkEcx, junkEdx); });
    }
}

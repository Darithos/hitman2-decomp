// Differential test: ZSNDOBJ_SoundAmbient_ClassInfo_init (0x004AA400) against the original code. The only call, 0x00447B50 (__thiscall, 13 stack dwords, RET 52), is mocked:
// the mock logs `this` (the static ClassInfo address) and all 13 arguments (including the 16-byte record the original builds on its stack and passes by value) and returns a
// full random 32-bit EAX, which must come back unchanged. (ESI/EDI are saved and restored by the original; the lab does not compare callee-saved registers.)
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSNDOBJ_SoundAmbient_ClassInfo_init.cpp"

LAB_TEST(0x004AA400, 72, ZSNDOBJ_SoundAmbient_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x004AA400;
    lab::g_env.log.reserve(1u << 14);                                          // pre-size the mock log: a heap growth (syscall) inside the single-stepped original can kill the lab host
    lab::CallMocks cm;
    cm.mock(0x00447B50, (void*)&lab::MockU32<0x00447B50, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004AA440});                                                       // the `call 0x00447b50` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006ACD80), 0x50);                           // the static ClassInfo object (the call's `this`): neither side may write it directly
    for (int i = 0; i < 3000; ++i) {
        void* const junkEcx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));   // our version ignores ECX/EDX
        void* const junkEdx = reinterpret_cast<void*>(static_cast<uintptr_t>(c.rng.u32()));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); },
                  [&] { return h2::impl::ZSNDOBJ_SoundAmbient_ClassInfo_init(junkEcx, junkEdx); });
    }
}

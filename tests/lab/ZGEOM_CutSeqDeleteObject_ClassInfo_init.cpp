// Differential test: ZGEOM_CutSeqDeleteObject_ClassInfo_init (0x004970B0) against the original code. The only call, 0x00447B50 (__thiscall, 13 stack dwords, RET 52), is mocked:
// the mock logs `this` (the static ClassInfo address) and all 13 arguments (including the 16-byte record passed by value) and returns a full random 32-bit EAX,
// which must come back unchanged (the original is NOT void). The real callee writes EAX once (`mov eax, ecx`, first instruction) and never again,
// so it cannot hand back the caller's EAX; the straight-line body means every instruction runs on every case.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_CutSeqDeleteObject_ClassInfo_init.cpp"

LAB_TEST(0x004970B0, 69, ZGEOM_CutSeqDeleteObject_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x004970B0;
    lab::CallMocks cm;
    cm.mock(0x00447B50, (void*)&lab::MockU32<0x00447B50, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004970ED});                                                          // the `call 0x00447b50` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t dummy[16] = {};
    lab::Scene sc;
    sc.add(dummy, sizeof dummy);
    sc.add(reinterpret_cast<void*>(0x006AC168), 0x50);                               // the static ClassInfo object (the call's `this`): neither side may write it directly
    for (int i = 0; i < 3000; ++i)
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::ZGEOM_CutSeqDeleteObject_ClassInfo_init(nullptr, nullptr); });
}

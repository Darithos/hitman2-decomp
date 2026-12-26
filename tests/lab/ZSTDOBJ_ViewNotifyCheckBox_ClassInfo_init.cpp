// Differential test: ZSTDOBJ_ViewNotifyCheckBox_ClassInfo_init (0x004B0510) against the original code. The ClassInfo constructor 0x00447B50 is mocked (tests/lab/callmock.h):
// the mock logs ECX (the static ClassInfo object 0x006AD640) and all 13 stack arguments, and returns a scripted value that must come out in EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSTDOBJ_ViewNotifyCheckBox_ClassInfo_init.cpp"

LAB_TEST(0x004B0510, 72, ZSTDOBJ_ViewNotifyCheckBox_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();                                    // no this, no arguments; EAX = the constructor's result
    const Fn original = (Fn)0x004B0510;
    lab::CallMocks cm;
    cm.mock(0x00447B50, (void*)&lab::MockU32<0x00447B50, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                                             uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);   // __thiscall, 13 stack args (RET 52)
    cm.sites({0x004B0550});                                              // the `call 0x00447b50` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006AD640), 0x40);                   // the static ClassInfo object (the call's `this`): neither side may write it directly
    for (int i = 0; i < 3000; ++i) {
        // ECX/EDX at entry are ignored by the original; ours gets null/null. The mock EAX differs per case, so the full 32-bit result is compared.
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::ZSTDOBJ_ViewNotifyCheckBox_ClassInfo_init(nullptr, nullptr); });
    }
}

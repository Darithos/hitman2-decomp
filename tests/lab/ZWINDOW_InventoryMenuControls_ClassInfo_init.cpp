// Differential test: ZWINDOW_InventoryMenuControls_ClassInfo_init (0x00547860) against the original code. The only call (0x00447B50, __thiscall, RET 52 = 13 stack dwords) is mocked: both sides log its
// `this` and all 13 arguments (including the 16-byte block passed by value) and get the same scripted EAX, which must come back unchanged.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZWINDOW_InventoryMenuControls_ClassInfo_init.cpp"

LAB_TEST(0x00547860, 76, ZWINDOW_InventoryMenuControls_ClassInfo_init) {
    typedef uint32_t(__cdecl * Fn)();
    const Fn original = (Fn)0x00547860;
    lab::CallMocks cm;
    cm.mock(0x00447B50, (void*)&lab::MockU32<0x00447B50, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x005478A4});                                                       // the `call 0x00447b50` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006B0400), 0x40);                           // the static ClassInfo object (the call's `this`): neither side may write it directly
    for (int i = 0; i < 4000; ++i) {
        // ECX/EDX at entry are ignored by the original; ours gets null/null. The mock EAX differs per case, so the full 32-bit result is compared.
        lab::Both(c, sc, c.rng.u32(), [&] { return original(); }, [&] { return h2::impl::ZWINDOW_InventoryMenuControls_ClassInfo_init(nullptr, nullptr); });
    }
}

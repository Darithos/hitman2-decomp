// Differential test: ZWINDOW_ConfirmationDialog_ClassInfo_init (0x00543530) against the original code. The only call, 0x00447B50 (__thiscall, 13 stack dwords, RET 52), is mocked:
// the mock logs `this` (the static ClassInfo address 0x006B0308) and all 13 arguments (including the 16-byte record passed by value) and returns a full random 32-bit EAX,
// which must come back unchanged. The original ignores ECX/EDX at entry (it overwrites both): they are random here and passed identically to both sides.
#include "lab.h"
#include "callmock.h"
#include "../../src/ui/ZWINDOW_ConfirmationDialog_ClassInfo_init.cpp"

LAB_TEST(0x00543530, 75, ZWINDOW_ConfirmationDialog_ClassInfo_init) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t);                           // plain RET, no stack args: a __fastcall pointer only loads ECX/EDX
    const Fn original = (Fn)0x00543530;
    lab::CallMocks cm;
    cm.mock(0x00447B50, (void*)&lab::MockU32<0x00447B50, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x00543573});                                                          // the `call 0x00447b50` inside the original
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(reinterpret_cast<void*>(0x006B0308), 0x40);                               // the static ClassInfo object (the call's `this`): neither side may write it directly
    for (int i = 0; i < 3000; ++i) {
        const uint32_t ecx = c.rng.u32(), edx = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(ecx, edx); },
                  [&] { return h2::impl::ZWINDOW_ConfirmationDialog_ClassInfo_init(reinterpret_cast<void*>(ecx), reinterpret_cast<void*>(edx)); });
    }
}

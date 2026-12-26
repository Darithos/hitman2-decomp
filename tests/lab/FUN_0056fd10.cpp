// Differential test: FUN_0056fd10 (0x0056FD10): comma splitter with a TRUE REGISTER convention (ECX = string, EDX = output array of 4 dwords, plain RET, no stack argument), EAX = number of values != -1.
// Direct callees mocked: 0x005A0ED0 at site 0x0056FD28 (__cdecl, 2 stack arguments the caller pops: returns 0 (-> the original's `repne scasb` strlen path) or a pointer inside the string buffer)
// and 0x0056FD70 at site 0x0056FD4A (ECX = piece start, EDX = piece length, plain RET; returns -1 or a random value). The string is a real 64-byte buffer of 0 / ',' / 'a' bytes ending in 0, so the
// real `repne scasb` runs on it in the original. Compared: EAX, the output array (6 dwords, 2 beyond the 4 written ones), the call log (arguments, ECX, EDX).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0056fd10.cpp"

namespace {
uint8_t* g_sre56fd10buf = nullptr;
uint32_t __cdecl M_sre56fd10_5A0ED0(uint32_t a, uint32_t b) {
    lab::rec(0x005A0ED0, nullptr, a, b);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_sre56fd10buf + ((r >> 2) % 64)));
}
uint32_t __fastcall M_sre56fd10_56FD70(void* ecx, uint32_t edx) {
    lab::rec(0x0056FD70, ecx, edx);
    const uint32_t r = lab::ret32();
    return (r % 3) == 0 ? 0xFFFFFFFFu : r;
}
} // namespace

LAB_TEST(0x0056FD10, 94, FUN_0056fd10) {
    typedef uint32_t(__fastcall * Fn)(const char* ecx, uint32_t* edx);
    const Fn original = (Fn)0x0056FD10;
    lab::CallMocks cm;
    cm.mock(0x005A0ED0, (void*)&M_sre56fd10_5A0ED0);
    cm.mock(0x0056FD70, (void*)&M_sre56fd10_56FD70);
    cm.sites({0x0056FD28, 0x0056FD4A});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t buf[64];
    alignas(16) uint32_t out[6];
    g_sre56fd10buf = buf;
    lab::Scene sc;
    sc.add(buf, sizeof buf);
    sc.add(out, sizeof out);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, out, sizeof out);
        for (int k = 0; k < 64; ++k) {
            const uint32_t r = c.rng.u32() % 16;
            buf[k] = r < 2 ? 0 : (r < 6 ? ',' : 'a');
        }
        buf[63] = 0;
        if ((c.rng.u32() % 8) == 0) buf[0] = 0;                              // empty string: no round at all
        lab::Both(c, sc, c.rng.u32(), [&] { return original(reinterpret_cast<const char*>(buf), out); }, [&] { return h2::impl::FUN_0056fd10(reinterpret_cast<const char*>(buf), out); });
    }
}

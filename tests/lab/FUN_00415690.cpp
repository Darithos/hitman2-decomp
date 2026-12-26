// Differential test: FUN_00415690 (0x00415690) against the original code. Register argument ECX = string: p = str + strlen(str), then (when p != str) test *p with 0x00415630 and
// zero it while it is "white space", walking back to str. 0x00415630 is mocked as a naked register-argument function that logs CL, preserves ECX/EDX, and writes ONLY AL (bits 8..31 are
// its entry EAX, like the real one); the original's EAX chain starts at 0 (xor eax,eax), so a reimplementation that does not preload EAX for the call returns junk upper bits.
// AL is "white space" about 3 times in 4, so the loop runs to the start of the string often; the empty string takes the early exit (EAX = 0).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00415690.cpp"

namespace {
uint32_t __cdecl H415630(uint32_t eaxIn, uint32_t ch) {
    lab::rec(0x00415630, nullptr, ch);
    const uint32_t r = lab::ret32();
    const uint32_t al = (r & 3u) ? (((r >> 8) & 0xFFu) | 1u) : 0u;
    // like the real function the upper 24 bits are the entry EAX; a little noise is added in 1 case in 8 to make a missing preload visible even when the chain is all zero
    return (r & 0x70000u) == 0x70000u ? (((r >> 20) << 8) | al) : ((eaxIn & 0xFFFFFF00u) | al);
}
__declspec(naked) void M415630() {
    __asm {
        push edx
        push ecx
        movzx ecx, cl
        push ecx
        push eax
        call H415630
        add  esp, 8
        pop  ecx
        pop  edx
        ret
    }
}
} // namespace

LAB_TEST(0x00415690, 46, FUN_00415690) {
    typedef uint32_t(__fastcall * Fn)(void*);
    const Fn original = (Fn)0x00415690;
    lab::CallMocks cm;
    cm.mock(0x00415630, (void*)&M415630);
    cm.sites({0x004156AA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t str[0x100];
    lab::Scene sc;
    sc.add(str, sizeof str);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, str, sizeof str);
        const uint32_t len = (i & 7) == 0 ? 0u : (c.rng.u32() % 40u);
        for (uint32_t k = 0; k < len; ++k) if (str[k] == 0) str[k] = 'a';
        str[len] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(str); }, [&] { return h2::impl::FUN_00415690(str, nullptr); });
    }
}

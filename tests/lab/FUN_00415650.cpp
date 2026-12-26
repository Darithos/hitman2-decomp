// Differential test: FUN_00415650 (0x00415650) against the original code. Register arguments ECX = dst, EDX = src: skip leading white space (0x00415630 on the character, mocked),
// copy the rest up to the NUL, terminate dst, EAX = the advanced src pointer. 0x00415630 is mocked as a naked register-argument function that logs CL and preserves EDX (the
// original keeps its source pointer in EDX across the call, as it does with the real callee), returns its entry EAX with AL replaced; AL is "white space" about 3 times in 4.
// Source strings have NULs at random places; both buffers are part of the compared state.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00415650.cpp"

namespace {
uint32_t __cdecl H415630(uint32_t eaxIn, uint32_t ch) {
    lab::rec(0x00415630, nullptr, ch);
    const uint32_t r = lab::ret32();
    const uint32_t al = (r & 3u) ? (((r >> 8) & 0xFFu) | 1u) : 0u;
    return (eaxIn & 0xFFFFFF00u) | al;
}
__declspec(naked) void M415630() {                           // register argument CL, no stack argument, preserves ECX/EDX like the real function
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

LAB_TEST(0x00415650, 53, FUN_00415650) {
    typedef uint32_t(__fastcall * Fn)(void*, void*);
    const Fn original = (Fn)0x00415650;
    lab::CallMocks cm;
    cm.mock(0x00415630, (void*)&M415630);
    cm.sites({0x00415655, 0x00415664});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t src[0x200], dst[0x240];
    lab::Scene sc;
    sc.add(src, sizeof src);
    sc.add(dst, sizeof dst);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, src, sizeof src);
        lab::fill(c.rng, dst, sizeof dst);
        for (int k = 0; k < (int)sizeof src; ++k) if ((c.rng.u32() % 9u) == 0) src[k] = 0;        // NULs at random places
        if ((i & 3) == 0) src[0] = 0;
        src[sizeof src - 1] = 0;
        uint8_t* s = src + (c.rng.u32() % 24u);
        // the destination must not overlap the source (the original never aliases them: stack buffer vs caller buffer)
        uint8_t* d = dst + (c.rng.u32() % 16u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(d, s); }, [&] { return h2::impl::FUN_00415650(d, s); });
    }
}

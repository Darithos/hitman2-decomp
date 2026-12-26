// Differential test: ZGEOM_vf091 (0x0043CF40) against the original code; the full EAX is compared.
// The only callee, 0x005D6090 (__thiscall: this = this->0x8, two stack arguments, RET 8; in the real exe it is `xor al,al; ret 8`), is mocked with a NAKED pass-through that logs this, both arguments
// and the EAX it is entered with (the original enters it with EAX = the second argument), and then, like a callee that can return without writing all of EAX, either returns with EAX untouched
// (a bare ret), writes only AL (bits 8..31 stay as they came in), or writes a full random EAX. The function's own final `xor al,al` clears AL, so the result is only right when the reimplementation
// enters the callee with EAX = b (preloaded by its naked thunk): a plain C++ call would return whatever the compiler held in EAX.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf091.cpp"

namespace {
uint32_t __cdecl H5D6090(void* ecxv, uint32_t eaxIn, const uint32_t* a) {
    lab::rec(0x005D6090, ecxv, a[0], a[1], eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
    case 0: return eaxIn;                                                      // returns without writing EAX
    case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);            // writes only AL (like `xor al,al` / `mov al,x`)
    default: return lab::ret32();                                              // writes all of EAX
    }
}
__declspec(naked) void M5D6090() {          // __thiscall, two stack arguments, RET 8: calls H5D6090(ecx, eax, &args) and returns its result in EAX
    __asm {
        lea  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H5D6090
        add  esp, 12
        ret  8
    }
}
} // namespace

LAB_TEST(0x0043CF40, 23, ZGEOM_vf091) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0043CF40;
    lab::CallMocks cm;
    cm.mock(0x005D6090, (void*)&M5D6090);
    cm.sites({0x0043CF4D});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a, b); }, [&] { return h2::impl::ZGEOM_vf091(self, nullptr, a, b); });
    }
}

// Differential test: FUN_005ba970 (0x005BA970): 0x005C2080(ECX = this, EDX = src) then this->0x3C |= 0x100000; EAX = the caller's EAX on entry (the original is called through lab::EaxThunk).
// The callee (register convention, plain RET, call site 0x005BA977) is a NAKED mock: it logs ECX and EDX, fills 36 bytes at [ECX] with scripted bytes (the real one copies [EDX] there) and returns
// with EAX exactly as entered (like the real callee, which never writes EAX).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/FUN_005ba970.cpp"

namespace {
void __cdecl H5C2080(void* ecxv, void* edxv) {
    lab::rec(0x005C2080, ecxv, edxv);
    for (int k = 0; k < 9; ++k) lab::put32(ecxv, 4 * k, lab::ret32());
}
__declspec(naked) void M5C2080() {
    __asm {
        push eax
        push edx
        push ecx
        call H5C2080
        add  esp, 8
        pop  eax
        ret
    }
}
} // namespace

LAB_TEST(0x005BA970, 23, FUN_005ba970) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x005BA970);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x005C2080, (void*)&M5C2080);
    cm.sites({0x005BA977});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x60];
    alignas(16) uint8_t src[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(src, sizeof src);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, src, sizeof src);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, src); }, [&] { return h2::impl::FUN_005ba970(self, k, src); });
    }
}

// Differential test: GetDefaultDLCFiles (0x0044B5C0): `jmp 0x0047E340` (mocked at the jmp site 0x0044B5C0), one stack argument. The real callee is a bare `ret 4`,
// so the mock is a naked pass-through that returns its entry EAX unchanged (and logs EAX, ECX and the argument). The original runs through lab::EaxThunk.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/GetDefaultDLCFiles.cpp"

namespace {
uint32_t __cdecl H47E340(void* ecxv, uint32_t eaxIn, uint32_t a0) {
    lab::rec(0x0047E340, ecxv, eaxIn, a0);
    return eaxIn;
}
__declspec(naked) void M47E340() {          // __thiscall, one stack argument, RET 4
    __asm {
        mov  edx, [esp + 4]
        push edx
        push eax
        push ecx
        call H47E340
        add  esp, 12
        ret  4
    }
}
} // namespace

LAB_TEST(0x0044B5C0, 5, GetDefaultDLCFiles) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x0044B5C0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&M47E340);
    cm.sites({0x0044B5C0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t tab[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tab, sizeof tab);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tab, sizeof tab);
        const uint32_t k = c.rng.u32();
        th.set(k);
        void* param = (c.rng.below(4) == 0) ? nullptr : (void*)tab;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, param); }, [&] { return h2::impl::GetDefaultDLCFiles(self, k, param); });
    }
}

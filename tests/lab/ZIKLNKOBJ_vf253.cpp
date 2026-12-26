// Differential test: ZIKLNKOBJ_vf253 (0x00471820) against the original code. `call 0x00471350` then `jmp 0x00471030`, never writing EAX itself: the function returns the CALLER's
// EAX whenever both callees return without writing it. Both callees are mocked by naked stubs that sometimes return their entry EAX unchanged (like the real ones on their early
// exits) and otherwise a scripted value; the original is called through lab::EaxThunk with a random entry EAX K, ours gets the same K as `entryEax`; the full EAX is compared.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZIKLNKOBJ_vf253.cpp"

namespace {
uint32_t __cdecl H(uint32_t addr, uint32_t ecxv, uint32_t eaxIn) {
    lab::rec(addr, reinterpret_cast<void*>(static_cast<uintptr_t>(ecxv)));
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                       // early exit: EAX untouched
    return lab::ret32();
}
uint32_t __cdecl H471350(uint32_t ecxv, uint32_t eaxIn) { return H(0x00471350, ecxv, eaxIn); }
uint32_t __cdecl H471030(uint32_t ecxv, uint32_t eaxIn) { return H(0x00471030, ecxv, eaxIn); }
__declspec(naked) void M471350() { __asm { push eax
                                           push ecx
                                           call H471350
                                           add  esp, 8
                                           ret } }
__declspec(naked) void M471030() { __asm { push eax
                                           push ecx
                                           call H471030
                                           add  esp, 8
                                           ret } }
} // namespace

LAB_TEST(0x00471820, 16, ZIKLNKOBJ_vf253) {
    lab::EaxThunk th(0x00471820);
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00471350, (void*)&M471350);
    cm.mock(0x00471030, (void*)&M471030);
    cm.sites({0x00471823, 0x0047182B});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZIKLNKOBJ_vf253(self, k); });
    }
}

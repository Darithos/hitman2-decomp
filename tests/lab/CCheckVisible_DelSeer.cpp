// Differential test: CCheckVisible_DelSeer (0x0048E7A0, __thiscall, one argument, RET 4) against the original code. 0x0048E760 (GetSeer, __thiscall, out pointer + key, RET 8) is mocked
// with a hand-written __fastcall mock: it logs ECX, the key and the VALUE the out slot holds on entry (the original passes the address of its own argument slot, which holds the key),
// writes a scripted index (0, 199 or random < 200) through the out pointer and returns a result with JUNK in bits 8..31 and a random AL. The pointer itself is not logged (it is a stack
// address that differs between the two runs). Both sides must clear the record dword at this+0x6BE+idx*0x1B0 only when AL != 0, and return the callee's full EAX.
// (The real GetSeer returns exactly 0 or 1; the junk upper bits make sure the reimplementation returns the callee's whole EAX rather than a rebuilt bool.)
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/CCheckVisible_DelSeer.cpp"

namespace {
uint32_t __fastcall MGetSeer(void* self, void*, uint32_t* out, uint32_t key) {
    lab::rec(0x0048E760u, self, key, *out);
    const uint32_t r = lab::ret32();
    *out = ((r & 3u) == 0u) ? 0u : ((r & 3u) == 1u) ? 199u : (r >> 2) % 200u;
    return (lab::ret32() & 0xFFFFFF00u) | lab::retBool();
}
} // namespace

LAB_TEST(0x0048E7A0, 49, CCheckVisible_DelSeer) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0048E7A0;
    lab::CallMocks cm;
    cm.mock(0x0048E760, (void*)&MGetSeer);
    cm.sites({0x0048E7AF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x15900];
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        if (i % 20 == 0) lab::fill(c.rng, self, sizeof self);
        else for (uint32_t r = 0; r < 200; ++r) lab::put32(self, 0x6BE + r * 0x1B0, c.rng.u32() | 1u);   // non-zero ids: the cleared dword is visible
        const uint32_t key = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key); }, [&] { return h2::impl::CCheckVisible_DelSeer(self, nullptr, key); });
    }
}

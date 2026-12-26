// Differential test: ZActionChamberItem_Load (0x00485D90, __thiscall, one stack argument = the ZLoadGame stream, RET 4) against the original code. Direct callees (mocked, ECX = the stream, one pointer
// argument, RET 4): 0x0042BDE0 (dword operator>>, sites 0x00485D9F / 0x00485DBF: into this+0x2C a random dword; into the stack local (a pointer outside `this`) a slot number 0..7 so the six jump-table cases
// AND the default (hook) case are driven) and 0x0042BE20 (byte operator>> into the stack flag local, site 0x00485DAB: zero / one / junk byte; junk upper bytes of the result). The stack pointers are
// never logged: a pointer inside `this` is logged as its offset, any other as a marker. The hook at [0x006A8C88] is a NAKED pass-through mock (returns its entry EAX = its own address unchanged / with
// only AL replaced / random); its null path (INT3, +0x9E) is not driven: cov_waiver +0x9E. EAX compared in full. g_pSysInterface is not touched.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZActionChamberItem_Load.cpp"

namespace {
uint8_t* g_syf_5d90_self = nullptr;
uint32_t syf_5d90_norm(uint32_t p) {
    const uint32_t b = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_syf_5d90_self));
    return (p - b < 0x100u) ? (0xC0DE0000u + (p - b)) : 0xDEAD0000u;
}
uint32_t __fastcall syf_5d90_Dw(void* self, void*, uint32_t dest) {
    const uint32_t n = syf_5d90_norm(dest);
    lab::rec(0x0042BDE0, self, n);
    uint32_t* const p = reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(dest));
    *p = (n == 0xDEAD0000u) ? (lab::ret32() % 8u) : lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall syf_5d90_By(void* self, void*, uint32_t dest) {
    const uint32_t n = syf_5d90_norm(dest);
    lab::rec(0x0042BE20, self, n);
    const uint32_t r = lab::ret32();
    *reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(dest)) = static_cast<uint8_t>((r % 4u == 0u) ? 0u : (r >> 8));
    return lab::ret32();
}
uint32_t __cdecl syf_5d90_H(uint32_t eaxIn) {
    lab::rec(0x006A8C88, nullptr, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void syf_5d90_Hook() { __asm { push eax
                                                 call syf_5d90_H
                                                 add  esp, 4
                                                 ret } }
} // namespace

LAB_TEST(0x00485D90, 165, ZActionChamberItem_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00485D90;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&syf_5d90_Dw);
    cm.mock(0x0042BE20, (void*)&syf_5d90_By);
    cm.sites({0x00485D9F, 0x00485DAB, 0x00485DBF});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    g_syf_5d90_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.global(0x006A8C88, 4);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        sc.setG<uint32_t>(0x006A8C88, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&syf_5d90_Hook)));
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZActionChamberItem_Load(self, nullptr, stream); });
    }
}

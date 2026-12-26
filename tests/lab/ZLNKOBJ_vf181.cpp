// Differential test: ZLNKOBJ_vf181 (0x0047F480) against the original code, entry EAX included (lab::EaxThunk: the original returns the caller's EAX bits 8..31 when the flag byte is
// non-zero, `mov al,[esp+4]` being its only EAX write on that path). Globals: 0x006A8C64 (g_pSysInterface, sysif.h; +0x98 = the engine object, whose +0x1C4B is the scene COM:
// the real 0x00422270 (`lea eax,[ecx+0x1C4B]`) runs and the COM object has a mock vtable with slot 34 = 0x88). Mocked: the direct RegisterZMsg 0x004206E0 (RET 0x10, 4 args), the
// direct GeomPtrToRef 0x00424310 (RET 4), COM slot 34 (writes the out-parameter, logs its initial value: must be 0) and `this` slot 71 = 0x11C (RET 0xC, 3 args). Mocks may randomly
// CHANGE what the function reads again: g_pSysInterface (to a second block with another +0x98 object) and this's vtable pointer (two vtables whose slot 71 log different ids: the
// function must use the vtable it read BEFORE the GeomPtrToRef call). The flag argument covers 0, 0x100 (low byte 0, other bits set: the original tests AL only), 1, 0x80, random.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/ZLNKOBJ_vf181.cpp"

namespace {
struct Chaos {
    lab::Scene* sc = nullptr;
    uint8_t* self = nullptr;
    uint8_t* blk2 = nullptr;
    lab::MockVT* vtA = nullptr;
    lab::MockVT* vtB = nullptr;
    void apply(uint32_t r) {
        if (r & 1) lab::putp(self, 0, (lab::get32(self, 0) == (uint32_t)(uintptr_t)vtA->slot) ? (void*)vtB->slot : (void*)vtA->slot);
        if (r & 2) sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)blk2);
    }
} g_ch;

uint32_t __fastcall M88(void* self, void*, uint32_t a1, uint32_t* out) {            // COM slot 34 (RET 8): (name, &out)
    lab::rec(34, self, a1, *out);                                                    // *out must still be 0 here
    const uint32_t r = lab::ret32();
    *out = (r & 1) ? 0u : lab::ret32();
    g_ch.apply(lab::ret32() & lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M4206E0(void* self, void*, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(0x4206E0, self, a, b, c, d);
    return lab::ret32();
}
uint32_t __fastcall M424310(void* self, void*, void* p) {
    lab::rec(0x424310, self, p);
    g_ch.apply(lab::ret32() & lab::ret32());                                         // may switch this's vtable / the global just before the vf71 call
    return lab::ret32();
}
uint32_t __fastcall M71A(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(71, self, a, b, c);
    return lab::ret32();
}
uint32_t __fastcall M71B(void* self, void*, uint32_t a, uint32_t b, uint32_t c) {
    lab::rec(0x171, self, a, b, c);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0047F480, 137, ZLNKOBJ_vf181) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x0047F480);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x004206E0, (void*)&M4206E0);
    cm.mock(0x00424310, (void*)&M424310);
    cm.sites({0x0047F4AC, 0x0047F4EF});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB, comVT;
    vtA.set(71, (void*)&M71A);
    vtB.set(71, (void*)&M71B);
    comVT.set(34, (void*)&M88);
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t blk2[0x200];
    alignas(16) uint8_t engine2[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(blk2, sizeof blk2);
    sc.add(engine2, sizeof engine2);
    sys.declare(sc);
    g_ch.sc = &sc; g_ch.self = self; g_ch.blk2 = blk2; g_ch.vtA = &vtA; g_ch.vtB = &vtB;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, blk2, sizeof blk2);
        lab::fill(c.rng, engine2, sizeof engine2);
        sys.fill(c.rng);
        lab::putp(blk2, 0x98, engine2);
        lab::putp(sys.engine, 0x1C4B, comVT.slot);                                   // the scene COM object (engine + 0x1C4B): its dword 0 is the mock vtable
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);                 // a mock may have switched the global in the previous case
        lab::putp(self, 0, (c.rng.u32() & 1) ? (void*)vtA.slot : (void*)vtB.slot);
        const uint32_t k = c.rng.below(8);
        const uint32_t flag = k == 0 ? 0u : k == 1 ? 0x100u : k == 2 ? 1u : k == 3 ? 0x80u : k == 4 ? (c.rng.u32() & ~0xFFu) : k == 5 ? 0xFFFFFFFFu : c.rng.u32();
        const uint32_t ke = c.rng.u32();
        th.set(ke);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, flag); }, [&] { return h2::impl::ZLNKOBJ_vf181(self, ke, flag); });
    }
}

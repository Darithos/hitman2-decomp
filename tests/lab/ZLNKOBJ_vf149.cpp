// Differential test: ZLNKOBJ_vf149 (0x0047FD90) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h; +0x98 = the engine object, only passed to the
// mocked GeomRefToPtr 0x00424330). Mocked: 0x00424330 (three call sites; returns null or one of two mock objects, so every branch is driven) and the virtual method vf127 (index 127,
// the objects' vtable; returns a full random EAX, logs this + argument). Each vf127 mock may randomly CHANGE state the function reads again afterwards: the next reference fields
// (this+0xFD / +0x101: the original reads each one at the start of its own block) and g_pSysInterface (switched to a second block with another +0x98 object: the original re-reads
// the global in every block, a version that reads it once logs another engine pointer for the later blocks).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKOBJ_vf149.cpp"

namespace {
struct Chaos {
    lab::Scene* sc = nullptr;
    uint8_t* self = nullptr;
    uint8_t* blk2 = nullptr;
    void apply(uint32_t r) {
        if (r & 1) lab::put32(self, 0xFD, (r & 2) ? 0u : (lab::ret32() | 1u));
        if (r & 4) lab::put32(self, 0x101, (r & 8) ? 0u : (lab::ret32() | 1u));
        if (r & 16) sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)blk2);
    }
} g_ch;

uint32_t __fastcall M127(void* self, void*, uint32_t a) {
    lab::rec(127, self, a);
    g_ch.apply(lab::ret32() & lab::ret32());
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0047FD90, 164, ZLNKOBJ_vf149) {
    typedef uint32_t(__thiscall * Fn)(void*);                                        // EAX = 0 or the result of vf127 of the last block
    const Fn original = (Fn)0x0047FD90;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);              // __thiscall(engine, ref), RET 4: a pointer from g_retPtrs (or null)
    cm.sites({0x0047FDA9, 0x0047FDDE, 0x0047FE13});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(127, (void*)&M127);
    alignas(16) uint8_t self[0x110];
    alignas(16) uint8_t objA[0x40];
    alignas(16) uint8_t objB[0x40];
    alignas(16) uint8_t blk2[0x200];
    alignas(16) uint8_t engine2[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(objA, sizeof objA);
    sc.add(objB, sizeof objB);
    sc.add(blk2, sizeof blk2);
    sc.add(engine2, sizeof engine2);
    sys.declare(sc);
    g_ch.sc = &sc; g_ch.self = self; g_ch.blk2 = blk2;
    lab::g_retPtrs = {nullptr, objA, objB, objA};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, objA, sizeof objA);
        lab::fill(c.rng, objB, sizeof objB);
        lab::fill(c.rng, blk2, sizeof blk2);
        lab::fill(c.rng, engine2, sizeof engine2);
        sys.fill(c.rng);
        lab::putp(objA, 0, vt.slot);
        lab::putp(objB, 0, vt.slot);
        lab::putp(blk2, 0x98, engine2);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);                 // a mock may have switched the global in the previous case
        const uint32_t k = c.rng.below(8);                                           // which references are set (0 = none)
        lab::put32(self, 0xF9, (k & 1) ? (c.rng.u32() | 1u) : 0u);
        lab::put32(self, 0xFD, (k & 2) ? (c.rng.u32() | 1u) : 0u);
        lab::put32(self, 0x101, (k & 4) ? (c.rng.u32() | 1u) : 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZLNKOBJ_vf149(self, nullptr); });
    }
}

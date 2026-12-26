// Differential test: ZWINDOWS_vf185 (0x004BE000) against the original code, entered through lab::EaxThunk (the only path that returns the caller's EAX, this+0xC4 == 0, cannot be driven).
//  * the list is the embedded object at self+0xC4 (own vtable pointer): slot 19 (begin) and slot 22 (next, returns a scripted FULL EAX = the entry value) fill the 12-byte iterator frame; the frame
//    CONTENTS are logged by slot 22 / slot 17 (erase), so the very same frame must be handed to every call; slot 22 clears it[0] (end of the list) one time in four;
//  * 0x00424330 (GeomRefToPtr, __thiscall, 1 stack arg) is mocked: 0 or a non-zero scripted pointer (the first non-zero result becomes EBX, the second EBP); it logs ECX = g_pSysInterface->0x98 and the
//    argument, and sometimes re-points the global at a second system-interface block (the original re-reads the global at every use; the Scene is reset every case with globalPtr);
//  * 0x00424310 (GeomPtrToRef) is mocked likewise; 0x004BE970 (message constructor, RET 4) writes only [this] = its argument and sometimes swaps this's vtable pointer for another table
//    (slot 176 under another tag: the original reads the vtable before the constructor calls of each message);
//  * this->vf176 (four stack dwords) logs (this, flag, dwords): the by-value message layouts are compared; the result is scripted full EAX (the function returns it, or the last vf22 value).
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOWS_vf185.cpp"

namespace {
uint8_t* g_self = nullptr;
lab::Scene* g_sc = nullptr;
lab::SysIf* g_sys2 = nullptr;
void* g_altSlots = nullptr;

void MaybeRepoint(uint32_t r) {
    if ((r & 0x30u) == 0u) g_sc->setG<uint32_t>(0x006A8C64, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_sys2->blk)));
}
uint32_t __fastcall L19(void* self, void*, uint32_t* it) {
    lab::rec(19, self);
    it[0] = lab::ret32();
    it[1] = lab::ret32();
    it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall L22(void* self, void*, uint32_t* it) {
    lab::rec(22, self, it[0], it[1], it[2]);
    const uint32_t r = lab::ret32();
    it[0] = (r & 3u) == 0u ? 0u : (lab::ret32() | 1u);
    return lab::ret32();
}
uint32_t __fastcall L17(void* self, void*, uint32_t* it) {
    lab::rec(17, self, it[0], it[1], it[2]);
    return lab::ret32();
}
uint32_t __fastcall M424330(void* ecxv, void*, uint32_t a) {
    lab::rec(0x00424330, ecxv, a);
    const uint32_t r = lab::ret32();
    MaybeRepoint(r >> 8);
    return (r & 3u) == 0u ? 0u : (lab::ret32() | 1u);
}
uint32_t __fastcall M424310(void* ecxv, void*, uint32_t a) {
    lab::rec(0x00424310, ecxv, a);
    MaybeRepoint(lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M4BE970(void* msg, void*, uint32_t a) {
    lab::rec(0x004BE970, nullptr, a);
    lab::put32(msg, 0, a);
    if ((lab::ret32() & 7u) == 0u) lab::putp(g_self, 0, g_altSlots);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(msg));
}
} // namespace

LAB_TEST(0x004BE000, 274, ZWINDOWS_vf185) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004BE000);
    const Fn original = th.as<Fn>();
    lab::MockVT selfVt, altVt, listVt;
    selfVt.set(176, (void*)&lab::MockU32<176, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    altVt.set(176, (void*)&lab::MockU32<9176, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    listVt.set(19, (void*)&L19);
    listVt.set(22, (void*)&L22);
    listVt.set(17, (void*)&L17);
    g_altSlots = altVt.slot;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x00424310, (void*)&M424310);
    cm.mock(0x004BE970, (void*)&M4BE970);
    cm.sites({0x004BE051, 0x004BE06A, 0x004BE09D, 0x004BE0AF, 0x004BE0B8, 0x004BE0D6, 0x004BE0E8, 0x004BE0F1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x640];
    g_self = self;
    lab::SysIf sys, sys2;
    g_sys2 = &sys2;
    lab::Scene sc;
    g_sc = &sc;
    sc.add(self, sizeof self);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);                                          // undo a re-pointing of the previous case
        lab::putp(self, 0, selfVt.slot);
        lab::putp(self, 0xC4, listVt.slot);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZWINDOWS_vf185(self, k); });
    }
    g_sc = nullptr;
}

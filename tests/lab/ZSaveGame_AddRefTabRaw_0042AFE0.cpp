// Differential test: ZSaveGame_AddRefTabRaw_0042AFE0 (LINKSORTTIMEPRIOREFTAB variant) against the original code. Lab v2: the virtual slots of the save object and of the
// table are mocked and the three direct calls of 0x0042BDC0 (operator<<, __thiscall, RET 4) per entry are mocked.
//
// Slot 33 returns a pointer to a 2-dword record; the original reads [entry] after slot 33 returns, then [rec+4] after the first operator<< and [rec] after the second.
// The slot-33 mock and the operator<< mock rewrite those dwords, so a reimplementation that reads them in another order (or earlier) logs different arguments.
// The iterator is 12 bytes (sub esp,0xC): slots 18 / 21 write all three dwords, and slot 21 logs the three dwords it finds (so the same buffer must be passed every time).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSaveGame_AddRefTabRaw_0042AFE0.cpp"

namespace {
std::vector<void*> g_items;
size_t g_itemPos = 0;
uint8_t* g_rec = nullptr;                                   // the record slot 33 handed out last
uint8_t* g_recs = nullptr;                                  // base of the record array (8 bytes each)
void __fastcall Slot18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    it[0] = lab::ret32();
    it[1] = lab::ret32();
    it[2] = lab::ret32();
}
void* __fastcall Slot21(void* self, void*, uint32_t* it) {
    lab::rec(21, self, it[0], it[1], it[2]);
    it[0] = lab::ret32();
    it[1] = lab::ret32();
    it[2] = lab::ret32();
    return g_itemPos < g_items.size() ? g_items[g_itemPos++] : nullptr;
}
void* __fastcall Slot33(void* self, void*, uint32_t* e) {
    lab::rec(33, self, e);
    if (lab::ret32() & 1) *e = lab::ret32();                 // [entry] is read after this call
    g_rec = g_recs + 8 * (lab::ret32() % 6);
    return g_rec;
}
void* __fastcall OpShl(void* self, void*, uint32_t v) {     // 0x0042BDC0: rewrites both record dwords after every call, sometimes
    lab::rec(0x0042BDC0, self, v);
    if (g_rec != nullptr) {
        if (lab::ret32() & 1) lab::put32(g_rec, 4, lab::ret32());
        if (lab::ret32() & 1) lab::put32(g_rec, 0, lab::ret32());
    }
    return self;
}
} // namespace

LAB_TEST(0x0042AFE0, 137, ZSaveGame_AddRefTabRaw_0042AFE0) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0042AFE0;
    lab::MockVT vtSave, vtTab;
    vtSave.set(3, (void*)&lab::MockVoid<3, uint32_t>::fn);
    vtTab.set(5, (void*)&lab::MockU32<5>::fn);
    vtTab.set(18, (void*)&Slot18);
    vtTab.set(21, (void*)&Slot21);
    vtTab.set(33, (void*)&Slot33);
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&OpShl);
    cm.sites({0x0042B032, 0x0042B03D, 0x0042B048});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], tab[0x40], ent[6][0x10], recs[6 * 8];
    g_recs = recs;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tab, sizeof tab);
    for (auto& e : ent) sc.add(e, sizeof e);
    sc.add(recs, sizeof recs);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tab, sizeof tab);
        for (auto& e : ent) lab::fill(c.rng, e, sizeof e);
        lab::fill(c.rng, recs, sizeof recs);
        lab::putp(self, 0, vtSave.slot);
        lab::putp(tab, 0, vtTab.slot);
        g_items.clear();
        const uint32_t n = c.rng.below(7);                          // 0 .. 6 entries
        for (uint32_t k = 0; k < n && k < 6; ++k) g_items.push_back(ent[k]);
        auto runOrig = [&] { g_itemPos = 0; g_rec = nullptr; return original(self, tab); };
        auto runMine = [&] { g_itemPos = 0; g_rec = nullptr; return h2::impl::ZSaveGame_AddRefTabRaw_0042AFE0(self, nullptr, tab); };
        lab::Both(c, sc, c.rng.u32(), runOrig, runMine);
    }
    g_recs = nullptr;
    g_rec = nullptr;
}

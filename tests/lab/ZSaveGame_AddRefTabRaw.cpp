// Differential test: ZSaveGame_AddRefTabRaw (0x0042AF60, LINKSORTREFTAB variant) against the original code. Lab v2: the virtual slots of the save object and of the
// table are mocked and the two direct calls of 0x0042BDC0 (operator<<, __thiscall, RET 4) per entry are mocked.
//
// x87: slot 33 returns a float in ST0 (the original stores it with FSTP right after the call and passes its bit pattern); the mock returns special values
// (+-0, denormals, infinities, NaNs). Quiet NaNs / signalling NaNs go through the same FLD / FSTP in both versions. The x87 stack must stay balanced: the TOP field of
// the status word is read before and after each run and must be identical (a missing pop would leak a register per entry).
// Slot 33 also rewrites the first dword of the entry it was given, sometimes: the original reads [entry] only AFTER the call returned.
// The iterator is 12 bytes (sub esp,0xC): slots 18 / 21 write all three dwords, and slot 21 logs the three dwords it finds (so the same buffer must be passed every time).
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ZSaveGame_AddRefTabRaw.cpp"

namespace {
std::vector<void*> g_items;
size_t g_itemPos = 0;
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
float __fastcall Slot33(void* self, void*, uint32_t* e) {
    lab::rec(33, self, e);
    if (lab::ret32() & 1) *e = lab::ret32();                 // the entry changes under the original's feet: [entry] is read after this call
    const uint32_t bits = lab::specialF32(lab::g_env.ret);
    float f;
    memcpy(&f, &bits, 4);
    return f;
}
__declspec(noinline) uint32_t x87Top() {                      // TOP field of the x87 status word (inline asm is not allowed inside a lambda)
    uint16_t sw;
    __asm { fnstsw sw }
    return (sw >> 11) & 7u;
}
} // namespace

LAB_TEST(0x0042AF60, 128, ZSaveGame_AddRefTabRaw) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0042AF60;
    lab::MockVT vtSave, vtTab;
    vtSave.set(3, (void*)&lab::MockVoid<3, uint32_t>::fn);
    vtTab.set(5, (void*)&lab::MockU32<5>::fn);
    vtTab.set(18, (void*)&Slot18);
    vtTab.set(21, (void*)&Slot21);
    vtTab.set(33, (void*)&Slot33);
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&lab::MockU32<0x0042BDC0, uint32_t>::fn);              // __thiscall, 1 stack arg
    cm.sites({0x0042AFB4, 0x0042AFC0});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], tab[0x40], ent[6][0x10];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tab, sizeof tab);
    for (auto& e : ent) sc.add(e, sizeof e);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tab, sizeof tab);
        for (auto& e : ent) lab::fill(c.rng, e, sizeof e);
        lab::putp(self, 0, vtSave.slot);
        lab::putp(tab, 0, vtTab.slot);
        g_items.clear();
        const uint32_t n = c.rng.below(7);                          // 0 .. 6 entries
        for (uint32_t k = 0; k < n && k < 6; ++k) g_items.push_back(ent[k]);
        uint32_t top0 = 0, topO = 0, topM = 0;
        auto runOrig = [&] { g_itemPos = 0; top0 = x87Top(); const uint32_t r = original(self, tab); topO = x87Top(); return r; };
        auto runMine = [&] { g_itemPos = 0; const uint32_t r = h2::impl::ZSaveGame_AddRefTabRaw(self, nullptr, tab); topM = x87Top(); return r; };
        lab::Both(c, sc, c.rng.u32(), runOrig, runMine);
        c.eq32(topO, topM, "x87 TOP after the call");
        c.eq32(top0, topM, "x87 TOP balanced");
    }
}

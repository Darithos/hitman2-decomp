// Differential test: ZBreath::AddBreath (0x0042DD40) against the original code. __thiscall, one stack argument (RET 4); EAX = r (0x0042D020's index), -1, the vf157 result (partial EAX) or sys+0x38.
// Global fixture g_pSysInterface (lab::SysIf: the time field sys+0x38 is random, +0x98 the engine object). Mocks: 0x0042D0B0 (RET 4; sometimes decrements [this+0x1C] like a record removal), 0x005BE310
// (RET 4), 0x0042D020 (RET 8: -1 half of the time, else a small index), 0x00424310 (RET 4: the id that is stored into the record), vf157 of a1 (+0x274, 4 args, naked pass-through: entry EAX = [this+8],
// low byte zero or not). Record timestamps are placed around the 0x888 limit; one table entry may alias sys+0x38 (the original's `cmp edi,eax`).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZBreath_AddBreath.cpp"

namespace {
uint8_t* Tbreath_self = nullptr;
void __fastcall Tbreath_M42d0b0(void* self, void*, uint32_t i) {
    lab::rec(0x0042D0B0u, self, i);
    const uint32_t r = lab::ret32();
    const uint32_t n = lab::get32(Tbreath_self, 0x1C);
    if ((r & 3) == 0 && n > 0) lab::put32(Tbreath_self, 0x1C, n - 1);
}
uint32_t __fastcall Tbreath_M5be310(void* self, void*, uint32_t a) { lab::rec(0x005BE310u, self, a); return lab::ret32(); }
uint32_t __fastcall Tbreath_M42d020(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x0042D020u, self, a, b);
    const uint32_t r = lab::ret32();
    return (r & 1) ? 0xFFFFFFFFu : (r >> 4) & 7;
}
uint32_t __fastcall Tbreath_M424310(void* self, void*, uint32_t a) { lab::rec(0x00424310u, self, a); return lab::ret32(); }
uint32_t __cdecl Tbreath_H157(uint32_t eaxIn, void* ecxIn, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(157u, ecxIn, a, b, c, d);
    lab::g_env.log.push_back(eaxIn);
    const uint32_t r = lab::ret32();
    uint32_t lowbyte = (r & 1) ? 0u : ((r >> 8) & 0xFFu) | 1u;
    switch ((r >> 20) % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | lowbyte;
        default: return (lab::ret32() & 0xFFFFFF00u) | lowbyte;
    }
}
__declspec(naked) void Tbreath_M157() { __asm { push dword ptr [esp + 16]
                                               push dword ptr [esp + 16]
                                               push dword ptr [esp + 16]
                                               push dword ptr [esp + 16]
                                               push ecx
                                               push eax
                                               call Tbreath_H157
                                               add  esp, 24
                                               ret  16 } }
} // namespace

LAB_TEST(0x0042DD40, 203, ZBreath_AddBreath) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0042DD40;
    lab::CallMocks cm;
    cm.mock(0x0042D0B0, (void*)&Tbreath_M42d0b0);
    cm.mock(0x005BE310, (void*)&Tbreath_M5be310);
    cm.mock(0x0042D020, (void*)&Tbreath_M42d020);
    cm.mock(0x00424310, (void*)&Tbreath_M424310);
    cm.sites({0x0042DD6E, 0x0042DD86, 0x0042DD97, 0x0042DDDA});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x40], tab[0x40], a1[0x20], recs[10][0x20];
    static lab::MockVT avt;
    avt.set(157, (void*)&Tbreath_M157);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(tab, sizeof tab);
    sc.add(a1, sizeof a1);
    for (auto& r : recs) sc.add(r, sizeof r);
    sys.declare(sc);
    Tbreath_self = self;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, tab, sizeof tab);
        lab::fill(c.rng, a1, sizeof a1);
        for (auto& r : recs) lab::fill(c.rng, r, sizeof r);
        sys.fill(c.rng);
        lab::putp(a1, 0, avt.slot);
        lab::putp(self, 0x20, tab);
        const uint32_t cnt = c.rng.below(10);
        lab::put32(self, 0x1C, cnt);
        const uint32_t now = lab::get32(sys.blk, 0x38);
        for (int k = 0; k < 10; ++k) {
            lab::putp(tab, 4 * k, recs[k]);
            static const int32_t d[] = {0x887, 0x888, 0x889, 0, -1, 0x7FFFFFFF, (int32_t)0x80000000, 5000};
            lab::put32(recs[k], 0, now - (uint32_t)(c.rng.below(3) == 0 ? (int32_t)c.rng.u32() : d[c.rng.below(8)]));
        }
        if (c.rng.below(4) == 0) lab::putp(tab, 4 * (cnt < 10 ? cnt : 0), sys.blk + 0x38);   // alias with the time field
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a1); }, [&] { return h2::impl::ZBreath_AddBreath(self, nullptr, a1); });
    }
}

// Differential test: ZTreeGroup_vf185 (0x004567B0) against the original code. Lab v2: this has vtable mocks for slots 9 (owner getter: three different owner blocks for the
// first / second / third call), 189 (AL = 0/1 with junk above: the original tests only AL and leaves the whole result in EAX when it is non-zero) and 197; the registry lookup
// 0x005BDA60 and the per-child calls 0x00455A10 / 0x00455B00 are call mocks. The per-child mocks sometimes repoint this+0x7B at the OTHER list (same count, different
// elements), so the test fails if this+0x7B is not re-read after every call. The original returns (caller's EAX & ~0xFF) | AL on the equal-flag path (lab::EaxThunk) and
// several other kinds of values elsewhere; EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZTreeGroup_vf185.cpp"

namespace {
alignas(16) uint8_t g_self[0x100];
alignas(16) uint8_t g_owner[3][0x40];
alignas(16) uint8_t g_objB[0x40];                     // result of 0x005BDA60
alignas(16) uint8_t g_list[2][0x40];
int g_n9 = 0;
bool g_firstNull = false;

void swapList() {
    lab::putp(g_self, 0x7B, lab::get32(g_self, 0x7B) == (uint32_t)(uintptr_t)g_list[0] ? (void*)g_list[1] : (void*)g_list[0]);
}
void* __fastcall Slot9(void* self, void*) {
    lab::rec(9, self, g_self[0x75]);
    const int n = g_n9++;
    if (n == 0 && g_firstNull) return nullptr;
    return g_owner[n > 2 ? 2 : n];
}
void* __fastcall RegistryB(void* self, void*) { lab::rec(0x005BDA60, self, g_self[0x75]); return (lab::ret32() & 3) ? (void*)g_objB : nullptr; }
// vf189 / vf197 log the flag byte too: the original writes it BEFORE vf189 and (flag == 0) AFTER vf197
uint32_t __fastcall Slot189(void* self, void*) {
    lab::rec(189, self, g_self[0x75]);
    return (lab::ret32() & 0xFFFFFF00u) | lab::retBool();
}
uint32_t __fastcall Slot197(void* self, void*) { lab::rec(197, self, g_self[0x75]); return lab::ret32(); }
uint32_t __fastcall Child55B00(void* self, void*, uint32_t elem) {
    lab::rec(0x00455B00, self, elem, g_self[0x75]);
    if (lab::ret32() & 1) swapList();
    return lab::ret32();
}
uint32_t __fastcall Child55A10(void* self, void*, uint32_t elem) {
    lab::rec(0x00455A10, self, elem, g_self[0x75]);
    if (lab::ret32() & 1) swapList();
    return lab::ret32();
}
}

LAB_TEST(0x004567B0, 253, ZTreeGroup_vf185) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x004567B0);
    const Fn original = th.as<Fn>();
    lab::MockVT vtSelf;
    vtSelf.set(9, (void*)&Slot9);
    vtSelf.set(189, (void*)&Slot189);
    vtSelf.set(197, (void*)&Slot197);
    lab::CallMocks cm;
    cm.mock(0x005BDA60, (void*)&RegistryB);
    cm.mock(0x00455B00, (void*)&Child55B00);
    cm.mock(0x00455A10, (void*)&Child55A10);
    cm.sites({0x004567F5, 0x00456807, 0x00456829, 0x0045686C, 0x0045687A, 0x00456897});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    for (auto& o : g_owner) sc.add(o, sizeof o);
    sc.add(g_objB, sizeof g_objB);
    for (auto& l : g_list) sc.add(l, sizeof l);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        for (auto& o : g_owner) lab::fill(c.rng, o, sizeof o);
        lab::fill(c.rng, g_objB, sizeof g_objB);
        for (auto& l : g_list) lab::fill(c.rng, l, sizeof l);
        lab::putp(g_self, 0, vtSelf.slot);
        const uint32_t cnt = c.rng.below(7) == 0 ? 0 : 1 + c.rng.below(5);       // both lists have the same count (the loop ends when the index reaches it)
        uint16_t cw = (uint16_t)cnt;
        memcpy(g_list[0], &cw, 2);
        memcpy(g_list[1], &cw, 2);
        const uint32_t ls = c.rng.below(6) == 0 ? 2 : c.rng.below(2);
        lab::putp(g_self, 0x7B, ls == 0 ? (void*)g_list[0] : ls == 1 ? (void*)g_list[1] : nullptr);
        g_firstNull = c.rng.below(6) == 0;
        const uint32_t sel = c.rng.below(3);
        const uint8_t al = sel == 0 ? 0 : sel == 1 ? 1 : (uint8_t)(1 + c.rng.below(255));
        const uint32_t flag = (c.rng.u32() & 0xFFFFFF00u) | al;
        if (c.rng.below(6) == 0) g_self[0x75] = al; else g_self[0x75] = (uint8_t)(al ^ (1 + c.rng.below(255)));
        const uint32_t k = c.rng.u32();                                             // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { g_n9 = 0; return original(g_self, flag); },
                  [&] { g_n9 = 0; return h2::impl::ZTreeGroup_vf185(g_self, k, flag); });
    }
}

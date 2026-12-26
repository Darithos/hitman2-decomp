// Differential test: ZTreeGroup_vf170 (0x00455800) against the original code. Lab v2:
//   * this has a vtable mock for slot 9 (the owner getter; three different owner blocks are returned by the first / second / third call, the first may be null),
//   * the two registries (direct calls 0x005BDAC0 / 0x005BDA60, __thiscall without stack args) are call mocks that return a mock object with a vtable or null,
//   * the registry objects have mocks for slots 181 / 182 / 171 / 172, the per-child calls 0x00455A10 / 0x00455B00 are call mocks.
// The mocks sometimes repoint this+0x7B at the OTHER child list (same count, different elements) or at null, so the test fails if the reimplementation does not re-read
// this+0x7B after every call. The original returns the caller's EAX on the early path (lab::EaxThunk) and pointers / 0 elsewhere; EAX is compared in full.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "../../src/engine/ZTreeGroup_vf170.cpp"

namespace {
alignas(16) uint8_t g_self[0x100];
alignas(16) uint8_t g_owner[3][0x40];                 // what the first / second / third call of this.vf9() returns
alignas(16) uint8_t g_objA[0x40], g_objB[0x40];       // results of 0x005BDAC0 / 0x005BDA60
alignas(16) uint8_t g_list[2][0x40];                  // child lists: word count, then dwords
int g_n9 = 0;
bool g_firstNull = false;

void setList(uint32_t sel) {                          // 0 / 1 -> list 0 / 1, otherwise null
    lab::putp(g_self, 0x7B, sel == 0 ? (void*)g_list[0] : sel == 1 ? (void*)g_list[1] : nullptr);
}
void swapList() {                                     // to the other list (never null): the original keeps reading the count and the elements through it
    lab::putp(g_self, 0x7B, lab::get32(g_self, 0x7B) == (uint32_t)(uintptr_t)g_list[0] ? (void*)g_list[1] : (void*)g_list[0]);
}

void* __fastcall Slot9(void* self, void*) {
    lab::rec(9, self, g_self[0x5C]);
    const int n = g_n9++;
    if (n == 0 && g_firstNull) return nullptr;
    return g_owner[n > 2 ? 2 : n];
}
void* __fastcall RegistryA(void* self, void*) { lab::rec(0x005BDAC0, self, g_self[0x5C]); return (lab::ret32() & 3) ? (void*)g_objA : nullptr; }
void* __fastcall RegistryB(void* self, void*) { lab::rec(0x005BDA60, self, g_self[0x5C]); return (lab::ret32() & 3) ? (void*)g_objB : nullptr; }
uint32_t __fastcall Slot181(void* self, void*, uint32_t arg) { lab::rec(181, self, arg, g_self[0x5C]); return lab::ret32(); }
uint32_t __fastcall Slot182(void* self, void*, uint32_t arg) { lab::rec(182, self, arg, g_self[0x5C]); return lab::ret32(); }
// B.vf171(this) / B.vf172(this): sometimes repoint this+0x7B at a list / null before the original reads it
uint32_t __fastcall Slot171(void* self, void*, void* arg) {
    lab::rec(171, self, arg, g_self[0x5C]);
    const uint32_t r = lab::ret32();
    if (r & 1) setList((r >> 1) % 3);
    return lab::ret32();
}
uint32_t __fastcall Slot172(void* self, void*, void* arg) {
    lab::rec(172, self, arg, g_self[0x5C]);
    const uint32_t r = lab::ret32();
    if (r & 1) setList((r >> 1) % 3);
    return lab::ret32();
}
// the per-child calls: sometimes switch to the other list
uint32_t __fastcall Child55B00(void* self, void*, uint32_t elem) {
    lab::rec(0x00455B00, self, elem, g_self[0x5C]);
    if (lab::ret32() & 1) swapList();
    return lab::ret32();
}
uint32_t __fastcall Child55A10(void* self, void*, uint32_t elem) {
    lab::rec(0x00455A10, self, elem, g_self[0x5C]);
    if (lab::ret32() & 1) swapList();
    return lab::ret32();
}
}

LAB_TEST(0x00455800, 214, ZTreeGroup_vf170) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    lab::EaxThunk th(0x00455800);
    const Fn original = th.as<Fn>();
    lab::MockVT vtSelf, vtObj;
    vtSelf.set(9, (void*)&Slot9);
    vtObj.set(181, (void*)&Slot181);
    vtObj.set(182, (void*)&Slot182);
    vtObj.set(171, (void*)&Slot171);
    vtObj.set(172, (void*)&Slot172);
    lab::CallMocks cm;
    cm.mock(0x005BDAC0, (void*)&RegistryA);
    cm.mock(0x005BDA60, (void*)&RegistryB);
    cm.mock(0x00455B00, (void*)&Child55B00);
    cm.mock(0x00455A10, (void*)&Child55A10);
    cm.sites({0x0045582A, 0x00455857, 0x00455887, 0x004558BC});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    for (auto& o : g_owner) sc.add(o, sizeof o);
    sc.add(g_objA, sizeof g_objA);
    sc.add(g_objB, sizeof g_objB);
    for (auto& l : g_list) sc.add(l, sizeof l);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        for (auto& o : g_owner) lab::fill(c.rng, o, sizeof o);
        lab::fill(c.rng, g_objA, sizeof g_objA);
        lab::fill(c.rng, g_objB, sizeof g_objB);
        for (auto& l : g_list) lab::fill(c.rng, l, sizeof l);
        lab::putp(g_self, 0, vtSelf.slot);
        lab::putp(g_objA, 0, vtObj.slot);
        lab::putp(g_objB, 0, vtObj.slot);
        const uint32_t cnt = c.rng.below(7) == 0 ? 0 : 1 + c.rng.below(5);       // both lists have the same count (the loop ends when the index reaches it)
        uint16_t cw = (uint16_t)cnt;
        memcpy(g_list[0], &cw, 2);
        memcpy(g_list[1], &cw, 2);
        setList(c.rng.below(6) == 0 ? 2 : c.rng.below(2));
        g_firstNull = c.rng.below(6) == 0;
        // flag: low byte decides (0 / 1 / any non-zero), upper bytes are junk; the stored byte equals it about one time in six
        const uint32_t sel = c.rng.below(3);
        const uint8_t bl = sel == 0 ? 0 : sel == 1 ? 1 : (uint8_t)(1 + c.rng.below(255));
        const uint32_t flag = (c.rng.u32() & 0xFFFFFF00u) | bl;
        if (c.rng.below(6) == 0) g_self[0x5C] = bl; else g_self[0x5C] = (uint8_t)(bl ^ (1 + c.rng.below(255)));
        const uint32_t k = c.rng.u32();                                             // the caller's EAX on entry
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { g_n9 = 0; return original(g_self, flag); },
                  [&] { g_n9 = 0; return h2::impl::ZTreeGroup_vf170(g_self, k, flag); });
    }
}

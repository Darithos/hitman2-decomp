// Differential test: ZHITMAN2_UpdateRecoilInfo (0x0051E7E0) against the original code. __thiscall, one stack argument (the item), RET 4.
// Mocks: item.vf115 (+0x1CC, 1 arg) is a NAKED pass-through (logs the entry EAX = the vtable pointer, returns it with AL 0/1, or random with AL 0/1), item.vf203 (+0x32C, 0 args) returns
// the template block, item.vf195 (+0x30C, 0 args) a random value, template.vf196 (+0x310, 0 args) 0..8 or random (every jump-table index 0..6 and the default), _strcmpi 0x00619070
// (__cdecl, 2 args, site 0x0051E830) 0 a quarter of the time. The global recoil table 0x0068EA68 is declared over 8 records (random contents, a null name at a random record 0..7).
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZHITMAN2_UpdateRecoilInfo.cpp"

namespace {
void* ue7e0_tmpl = nullptr;
uint32_t __cdecl ue7e0_HK(uint32_t eaxIn, void* ecxIn, uint32_t a) {
    lab::rec(115, ecxIn, eaxIn, a);
    const uint32_t al = lab::ret32() % 3 == 0 ? 0u : 1u;
    return (lab::ret32() & 1) ? ((eaxIn & 0xFFFFFF00u) | al) : ((lab::ret32() & 0xFFFFFF00u) | al);
}
__declspec(naked) void ue7e0_MK() { __asm { push dword ptr [esp + 4]
                                            push ecx
                                            push eax
                                            call ue7e0_HK
                                            add  esp, 12
                                            ret  4 } }
void* __fastcall ue7e0_M203(void* self, void*) { lab::rec(203, self); return ue7e0_tmpl; }
uint32_t __fastcall ue7e0_M196(void* self, void*) {
    lab::rec(196, self);
    const uint32_t r = lab::ret32();
    return (r & 7) == 7 ? lab::ret32() : (r >> 3) % 9;
}
uint32_t __cdecl ue7e0_Cmp(uint32_t a, uint32_t b) {
    lab::rec(0x00619070, nullptr, a, b);
    return (lab::ret32() % 4 == 0) ? 0u : lab::ret32() | 1u;
}
} // namespace

LAB_TEST(0x0051E7E0, 326, ZHITMAN2_UpdateRecoilInfo) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, void*);
    const Fn original = (Fn)0x0051E7E0;
    lab::CallMocks cm;
    cm.mock(0x00619070, (void*)&ue7e0_Cmp);
    cm.sites({0x0051E830});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x1200];
    alignas(16) static uint8_t item[0x40], tmpl[0x40];
    lab::MockVT vt;
    vt.set(115, (void*)&ue7e0_MK);
    vt.set(203, (void*)&ue7e0_M203);
    vt.set(195, (void*)&lab::MockU32<195>::fn);
    vt.set(196, (void*)&ue7e0_M196);
    ue7e0_tmpl = tmpl;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(item, sizeof item);
    sc.add(tmpl, sizeof tmpl);
    sc.global(0x0068EA68, 24 * 8);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, item, sizeof item);
        lab::fill(c.rng, tmpl, sizeof tmpl);
        lab::putp(item, 0, vt.slot);
        lab::putp(tmpl, 0, vt.slot);
        if (c.rng.u32() % 4 == 0) lab::put32(tmpl, 4, 0);
        sc.randomizeGlobals(c.rng);
        const uint32_t end = (c.rng.u32() % 3 == 0) ? 0u : c.rng.u32() % 8;
        for (uint32_t k = 0; k < 8; ++k)
            if (sc.getG<uint32_t>(0x0068EA68 + 24 * k) == 0) sc.setG<uint32_t>(0x0068EA68 + 24 * k, 1);
        sc.setG<uint32_t>(0x0068EA68 + 24 * end, 0);
        sc.setG<uint32_t>(0x0068EA68 + 24 * 7, 0);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, nullptr, item); },
                  [&] { return h2::impl::ZHITMAN2_UpdateRecoilInfo(self, nullptr, item); });
    }
}

// Differential test: ZLNKWHANDS_vf324 (0x00481180) against the original code. Lab v2 + global 0x006A8C64 (g_pSysInterface, lab::SysIf; +0x98 = the engine object).
//   Virtual calls: this.vf313 (scripted: 0 / 1 / other / a value with a zero low byte), this.vf317 and this.vf275 (NAKED pass-through mocks, RET 4), the sub-objects at this+0x374 / this+0x30C
//   (slot 4 returns a pool object or null; slot 2 = NAKED pass-through, RET 8), pool objects' slot 171 (NAKED pass-through, RET 8). Direct calls mocked: 0x0046FF80 (six stack
//   dwords, RET 24) and 0x00424310 (GeomPtrToRef, one stack arg). Each pass-through mock returns its ENTRY EAX unchanged half of the time: the original's EAX at each call is
//   [sub] / [this] / r1 / [obj] respectively, so the full-EAX compare only passes when the reimplementation preloads the same values. `flag` has random bits 8..31 (only the low byte counts).
//   Paths driven: r1 == 0 / 1 / other x flag low byte zero / non-zero x sub getter null / non-null x obj null / non-null. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLNKWHANDS_vf324.cpp"

namespace {
alignas(16) uint8_t g_pool[4][0x40];

uint32_t __fastcall MFirst(void* self, void*) {                                  // this.vf313: the scripted switch value
    lab::rec(313, self);
    static const uint32_t v[] = {0, 1, 1, 2, 3, 0x100, 0x80000001u, 0xFFFFFFFFu, 1, 0};
    return v[lab::ret32() % (sizeof v / sizeof v[0])];
}
void* __fastcall MGet(void* self, void*) {                                       // sub.vf4: a pool object or null
    lab::rec(4, self);
    const uint32_t r = lab::ret32() % 5;
    return r >= 4 ? nullptr : g_pool[r];
}
uint32_t __cdecl H1(uint32_t id, void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(id, self, a);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
uint32_t __cdecl H2(uint32_t id, void* self, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(id, self, a, b);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M317() { __asm { push dword ptr [esp + 4]
                                         push eax
                                         push ecx
                                         push 317
                                         call H1
                                         add  esp, 16
                                         ret  4 } }
__declspec(naked) void M275() { __asm { push dword ptr [esp + 4]
                                        push eax
                                        push ecx
                                        push 275
                                        call H1
                                        add  esp, 16
                                        ret  4 } }
__declspec(naked) void M2() { __asm { push dword ptr [esp + 8]
                                       push dword ptr [esp + 8]
                                       push eax
                                       push ecx
                                       push 2
                                       call H2
                                       add  esp, 20
                                       ret  8 } }
__declspec(naked) void M171() { __asm { push dword ptr [esp + 8]
                                         push dword ptr [esp + 8]
                                         push eax
                                         push ecx
                                         push 171
                                         call H2
                                         add  esp, 20
                                         ret  8 } }
} // namespace

LAB_TEST(0x00481180, 317, ZLNKWHANDS_vf324) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x00481180;
    lab::CallMocks cm;
    cm.mock(0x0046FF80, (void*)&lab::MockU32<0x0046FF80, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.sites({0x004811F0, 0x00481243, 0x00481298});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelfA, vtSelfB, vtSubA, vtSubB, vtPoolA, vtPoolB;
    for (lab::MockVT* v : {&vtSelfA, &vtSelfB}) {
        v->set(313, (void*)&MFirst);
        v->set(317, (void*)&M317);
        v->set(275, (void*)&M275);
    }
    for (lab::MockVT* v : {&vtSubA, &vtSubB}) {
        v->set(4, (void*)&MGet);
        v->set(2, (void*)&M2);
    }
    for (lab::MockVT* v : {&vtPoolA, &vtPoolB}) v->set(171, (void*)&M171);
    alignas(16) uint8_t self[0x480];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(g_pool, sizeof g_pool);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_pool, sizeof g_pool);
        sys.fill(c.rng);
        lab::putp(self, 0, (i & 4) ? vtSelfA.slot : vtSelfB.slot);
        lab::putp(self, 0x374, (i & 1) ? vtSubA.slot : vtSubB.slot);
        lab::putp(self, 0x30C, (i & 2) ? vtSubA.slot : vtSubB.slot);
        for (int k = 0; k < 4; ++k) lab::putp(g_pool[k], 0, ((i >> k) & 1) ? vtPoolA.slot : vtPoolB.slot);
        void* const obj = (c.rng.u32() & 3) ? (void*)g_pool[c.rng.below(4)] : nullptr;
        const uint32_t flag = (c.rng.u32() & 0xFFFFFF00u) | ((c.rng.u32() & 3) ? 0u : (c.rng.u32() & 0xFFu));      // low byte mostly zero
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, obj, flag); }, [&] { return h2::impl::ZLNKWHANDS_vf324(self, nullptr, obj, flag); });
    }
}

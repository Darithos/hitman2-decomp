// Differential test: CCutSequenceCharacterSound_RemoveText (0x004968B0, __thiscall, plain RET, `entryEax` path) against the original code, called through lab::EaxThunk with a random entry EAX.
// Direct callees (mocked): 0x00422270 (RET 0, returns the scene block; site 0x004968CD), 0x00424330 (RET 4, site 0x004968FE; returns the geom block or null), 0x004206E0 (RET 0x10, site
// 0x00496926, random full EAX: the whole EAX reaches the vf72 call, the word store keeps only AX). Virtual: the scene block's slot 34 (2 stack args, custom mock that fills the local id and logs
// its value, not the stack address) and the geom's slot 72 (3 stack args, NAKED pass-through that returns its entry EAX unchanged / with only AL replaced / random). The flag byte is zero in
// some cases. g_pSysInterface = lab::SysIf.
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/CCutSequenceCharacterSound_RemoveText.cpp"

namespace {
void* g_syb_68b0_scene = nullptr;
void* g_syb_68b0_geom = nullptr;
void* __fastcall syb_68b0_D2270(void*, void*) { lab::rec(0x00422270, nullptr); return g_syb_68b0_scene; }
void* __fastcall syb_68b0_D4330(void* self, void*, uint32_t id) { lab::rec(0x00424330, self, id); return (lab::ret32() % 3u == 0u) ? nullptr : g_syb_68b0_geom; }
uint32_t __fastcall syb_68b0_V34(void* self, void*, uint32_t name, uint32_t* out) { lab::rec(34, self, name, *out); *out = lab::ret32(); return lab::ret32(); }
uint32_t __cdecl syb_68b0_H72(uint32_t eaxIn, void* self, uint32_t a, uint32_t b, uint32_t c3) {
    lab::rec(72, self, a, b, c3);
    lab::rec(0xEA0, nullptr, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void syb_68b0_M72() { __asm { push dword ptr [esp + 12]
                                                push dword ptr [esp + 12]
                                                push dword ptr [esp + 12]
                                                push ecx
                                                push eax
                                                call syb_68b0_H72
                                                add  esp, 20
                                                ret  12 } }
} // namespace

LAB_TEST(0x004968B0, 162, CCutSequenceCharacterSound_RemoveText) {
    typedef uint32_t(__thiscall * Fn)(void*);
    lab::EaxThunk th(0x004968B0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&syb_68b0_D2270);
    cm.mock(0x00424330, (void*)&syb_68b0_D4330);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004968CD, 0x004968FE, 0x00496926});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x300];
    alignas(16) uint8_t scene[0x40];
    alignas(16) uint8_t geom[0x40];
    lab::MockVT svt, gvt;
    svt.set(34, (void*)&syb_68b0_V34);
    gvt.set(72, (void*)&syb_68b0_M72);
    g_syb_68b0_scene = scene;
    g_syb_68b0_geom = geom;
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(scene, sizeof scene);
    sc.add(geom, sizeof geom);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, scene, sizeof scene);
        lab::fill(c.rng, geom, sizeof geom);
        sys.fill(c.rng);
        lab::putp(scene, 0, svt.slot);
        lab::putp(geom, 0, gvt.slot);
        if (c.rng.below(4) == 0) self[0x1AD] = 0;
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::CCutSequenceCharacterSound_RemoveText(self, k); });
    }
}

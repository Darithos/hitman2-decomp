// Differential test: FUN_0053b6a0 (0x0053B6A0, __stdcall-shaped: 3 stack args, RET 12, ECX / EDX unread) against the original. g_pSysInterface = the SysIf fixture.
// Lists A / B are blocks with a mock vtable: slot 18 (begin) fills the 3-dword iterator, slot 20 (next) decrements a per-list counter kept in the list block (part of the Scene,
// so both runs see the same sequence) and writes it[0] = 0 at the end (rule (z)), returning a scripted reference. 0x00424330 returns one of three geometry blocks (slot 177 ->
// one of three template blocks, slot 12 logged); templates: name pointer at +4 from {"ab","abc","abd","ac",null}, slot 193 (AL zero a quarter of the time), slot 200 (1 arg ->
// a template). 0x005B22E0 is a __fastcall mock (ECX name, EDX key; non-zero a third of the time). Null A / null B driven. EAX compared in full.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_0053b6a0.cpp"

namespace {
alignas(16) uint8_t T53B6A0_list[2][0x20];
alignas(16) uint8_t T53B6A0_geom[3][0x20];
alignas(16) uint8_t T53B6A0_tmpl[3][0x20];
lab::MockVT T53B6A0_lvt, T53B6A0_gvt, T53B6A0_tvt;
const char* const T53B6A0_names[5] = {"ab", "abc", "abd", "ac", nullptr};

uint32_t __fastcall T53B6A0_M18(void* self, void*, uint32_t* it) {
    lab::rec(18, self);
    it[0] = lab::ret32(); it[1] = lab::ret32(); it[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall T53B6A0_M20(void* self, void*, uint32_t* it) {
    lab::rec(20, self, it[0], it[1], it[2]);
    uint32_t* const cnt = (uint32_t*)((uint8_t*)self + 0x10);
    if (*cnt == 0) it[0] = 0;
    else { --*cnt; it[0] = lab::ret32() | 1u; }
    return lab::ret32();
}
uint32_t __fastcall T53B6A0_M424330(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    return (uint32_t)(uintptr_t)T53B6A0_geom[lab::ret32() % 3];
}
uint32_t __fastcall T53B6A0_M177(void* self, void*) {
    lab::rec(177, self);
    return (uint32_t)(uintptr_t)T53B6A0_tmpl[lab::ret32() % 3];
}
uint32_t __fastcall T53B6A0_M193(void* self, void*) {
    lab::rec(193, self);
    const uint32_t r = lab::ret32();
    return (r & 3) ? r : (r & 0xFFFFFF00u);
}
uint32_t __fastcall T53B6A0_M200(void* self, void*, uint32_t x) {
    lab::rec(200, self, x);
    return (uint32_t)(uintptr_t)T53B6A0_tmpl[lab::ret32() % 3];
}
uint32_t __fastcall T53B6A0_M5B22E0(const char* n, const char* key) {
    lab::rec(0x005B22E0, nullptr, (uint32_t)(uintptr_t)n, (uint32_t)(uintptr_t)key);
    const uint32_t r = lab::ret32();
    return (r % 3 == 0) ? (r | 1u) : 0u;
}
} // namespace

LAB_TEST(0x0053B6A0, 377, FUN_0053b6a0) {
    typedef uint32_t(__stdcall * Fn)(void*, void*, const char*);
    const Fn original = (Fn)0x0053B6A0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&T53B6A0_M424330);
    cm.mock(0x005B22E0, (void*)&T53B6A0_M5B22E0);
    cm.sites({0x0053B6E0, 0x0053B708, 0x0053B79D});
    if (!cm.ok()) c.fail("call mock setup failed");
    T53B6A0_lvt.set(18, (void*)&T53B6A0_M18);
    T53B6A0_lvt.set(20, (void*)&T53B6A0_M20);
    T53B6A0_gvt.set(177, (void*)&T53B6A0_M177);
    T53B6A0_gvt.set(12, (void*)&lab::MockU32<12>::fn);
    T53B6A0_tvt.set(193, (void*)&T53B6A0_M193);
    T53B6A0_tvt.set(200, (void*)&T53B6A0_M200);
    lab::SysIf sys;
    lab::Scene sc;
    for (int k = 0; k < 2; ++k) sc.add(T53B6A0_list[k], sizeof T53B6A0_list[k]);
    for (int k = 0; k < 3; ++k) sc.add(T53B6A0_geom[k], sizeof T53B6A0_geom[k]);
    for (int k = 0; k < 3; ++k) sc.add(T53B6A0_tmpl[k], sizeof T53B6A0_tmpl[k]);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        for (int k = 0; k < 2; ++k) {
            lab::fill(c.rng, T53B6A0_list[k], sizeof T53B6A0_list[k]);
            lab::putp(T53B6A0_list[k], 0, T53B6A0_lvt.slot);
            lab::put32(T53B6A0_list[k], 0x10, c.rng.below(k == 0 ? 5 : 6));
        }
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, T53B6A0_geom[k], sizeof T53B6A0_geom[k]);
            lab::putp(T53B6A0_geom[k], 0, T53B6A0_gvt.slot);
            lab::fill(c.rng, T53B6A0_tmpl[k], sizeof T53B6A0_tmpl[k]);
            lab::putp(T53B6A0_tmpl[k], 0, T53B6A0_tvt.slot);
            lab::putp(T53B6A0_tmpl[k], 4, (void*)T53B6A0_names[c.rng.below(5)]);
        }
        sys.fill(c.rng);
        void* a = c.rng.below(10) == 0 ? nullptr : (void*)T53B6A0_list[0];
        void* b = c.rng.below(8) == 0 ? nullptr : (void*)T53B6A0_list[1];
        const char* key = T53B6A0_names[c.rng.below(4)];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(a, b, key); }, [&] { return h2::impl::FUN_0053b6a0(nullptr, nullptr, a, b, key); });
    }
}

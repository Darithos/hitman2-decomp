// Differential test: ZActionArbiter_vf140 (0x00462260) against the original code. Lab v2 + global fixture g_pSysInterface (sysif.h).
//   Mocked direct callees: 0x462140 (logs the 5 dwords of the rec buffer it is given), 0x424330, 0x5B24F0, 0x5B2B60, 0x4206E0. 0x422270 (lea) and 0x5B3060 (mov eax,[ecx]) run for real.
//   Virtual: scene object at engine+0x1C4B slot 34 (writes the out id), geometry objects slot 265 (naked EAX pass-through) and slot 70 (naked, 3 stack args, RET 0xC).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZActionArbiter_vf140.cpp"

namespace {
int g_cnt = 0;
alignas(256) uint8_t g_geom[0x400];
const uint8_t g_str0[8] = {0};
const uint8_t g_str1[8] = {'a', 'b', 'c', 'd', 'e', 0, 0, 0};

uint32_t __fastcall M462140(void* self, void*, const uint32_t* p) {
    lab::rec(0x00462140u, self);
    for (int i = 0; i < 5; ++i) lab::g_env.log.push_back(p[i]);
    const uint32_t r = lab::ret32();
    return (lab::ret32() % 6 == 0) ? (r & 0xFFFFFF00u) : ((r & 0xFFFFFF00u) | (1 + (r & 0x7F)));
}
uint32_t __fastcall M424330(void* self, void*, uint32_t id) {
    lab::rec(0x00424330u, self, id);
    ++g_cnt;
    const uint32_t r = lab::ret32();
    if (g_cnt == 1 && r % 5 == 0) return 0;
    return (uint32_t)(uintptr_t)(g_geom + 0x10 * (r % 3));
}
uint32_t __fastcall M5B24F0(void* self, void*, void* p) {
    lab::rec(0x005B24F0u, self, p);
    const uint32_t r = lab::ret32();
    return ((r >> 8) % 4 == 0) ? ((r & 0xFFFFFF00u) | 1u) : (r & 0xFFFFFF00u);
}
uint32_t __fastcall M34(void* self, void*, uint32_t str, uint32_t* out) {
    lab::rec(34, self, str);
    if (lab::ret32() & 3) *out = lab::ret32();
    return lab::ret32();
}
uint32_t __cdecl H265c(uint32_t eaxIn, void* ecxIn) {
    lab::rec(265, ecxIn, eaxIn);
    const uint32_t r = lab::ret32();
    switch (r & 3) {
        case 0: return eaxIn;
        case 2: return (r & 0xFFFFFF00u) | (1 + ((r >> 8) & 0x7F));
        default: return r & 0xFFFFFF00u;
    }
}
__declspec(naked) void H265() {
    __asm {
        push ecx
        push eax
        call H265c
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H70c(uint32_t eaxIn, void* ecxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(70, ecxIn, eaxIn, a1, a2, a3);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void H70() {
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push ecx
        push eax
        call H70c
        add  esp, 20
        ret  12
    }
}
} // namespace

LAB_TEST(0x00462260, 491, ZActionArbiter_vf140) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00462260;
    static lab::MockVT sceneVt, geomVt;
    sceneVt.set(34, (void*)&M34);
    geomVt.set(265, (void*)&H265);
    geomVt.set(70, (void*)&H70);
    lab::CallMocks cm;
    cm.mock(0x00462140, (void*)&M462140);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005B24F0, (void*)&M5B24F0);
    cm.mock(0x005B2B60, (void*)&lab::MockU32<0x005B2B60, void*>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.sites({0x004622B7, 0x0046235C, 0x00462396, 0x004623A6, 0x00462404, 0x00462434});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x200];
    alignas(16) uint8_t req[0x100];
    alignas(16) uint8_t ring[0x400];
    static lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(req, sizeof req);
    sc.add(ring, sizeof ring);
    sc.add(g_geom, sizeof g_geom);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, req, sizeof req);
        lab::fill(c.rng, ring, sizeof ring);
        sys.fill(c.rng);
        memset(g_geom, 0, sizeof g_geom);
        for (int k = 0; k < 3; ++k) lab::putp(g_geom, 0x10 * k, geomVt.slot);
        lab::putp(sys.engine, 0x1C4B, sceneVt.slot);
        lab::putp(req, 0, (c.rng.below(5) == 0) ? g_str0 : g_str1);
        lab::putp(self, 0x34, ring + 0x200);
        static const int32_t kIdx[] = {0, 9, -1, -10, 8, 12, -12, 5};
        lab::put32(self, 0x38, (uint32_t)((c.rng.below(3) == 0) ? kIdx[c.rng.below(8)] : (int32_t)c.rng.below(10)));
        static const int32_t kCnt[] = {0, 9, 10, 11, -1, 3, (int32_t)0x80000000, 0x7FFFFFFF};
        lab::put32(self, 0x3C, (uint32_t)kCnt[c.rng.below(8)]);
        if (c.rng.below(7) == 0) self[0x1AD] = 0; else if (self[0x1AD] == 0) self[0x1AD] = 1 + (uint8_t)c.rng.below(200);
        const uint32_t seed = c.rng.u32();
        lab::Both(c, sc, seed, [&] { g_cnt = 0; return original(self, req); }, [&] { g_cnt = 0; return h2::impl::ZActionArbiter_vf140(self, nullptr, req); });
    }
}

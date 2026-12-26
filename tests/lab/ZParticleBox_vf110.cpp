// Differential test: ZParticleBox_vf110 (0x0044A190) against the original code. Lab v2 (tier 4, no globals).
// Mocked: 0x0047E340 (__stdcall, 1 arg), the stream readers 0x005C0150 / 0x005C0240 (__thiscall(ptr, count): they write count dwords of scripted data through the pointer and log the pointer
// as an offset into `this` or as a stack marker, because the stack addresses differ between the two runs), 0x005C06F0 (writes one dword), 0x005C1F50 ((ecx, edx): logs ecx and the vec3 BY VALUE),
// 0x005BF8E0 (AL = 0..3 with junk upper bits), 0x005BF900, and the allocator 0x004DFA10 (__cdecl; non-null blocks of 0x100 bytes).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZParticleBox_vf110.cpp"

namespace {
uint8_t* g_zpbSelf = nullptr;
uint32_t zpbOff(const void* p) {
    const uint8_t* q = static_cast<const uint8_t*>(p);
    return (q >= g_zpbSelf && q < g_zpbSelf + 0x100) ? static_cast<uint32_t>(q - g_zpbSelf) : 0xFFFFFFFFu;
}
template <uint32_t ADDR> struct ZpbRd {
    static uint32_t __fastcall fn(void* self, void*, void* p, uint32_t n) {
        lab::rec(ADDR, self, zpbOff(p), n);
        for (uint32_t i = 0; i < n; ++i) { const uint32_t v = lab::specialF32q(lab::g_env.ret); memcpy(static_cast<uint8_t*>(p) + 4 * i, &v, 4); }
        return lab::ret32();
    }
};
uint32_t __fastcall ZpbM06F0(void* self, void*, void* p) {
    lab::rec(0x005C06F0, self, zpbOff(p));
    const uint32_t v = lab::ret32();
    memcpy(p, &v, 4);
    return lab::ret32();
}
void __fastcall ZpbM1F50(void* self, void* edx) {
    lab::rec(0x005C1F50, self);
    const uint32_t* v = static_cast<const uint32_t*>(edx);
    lab::rec(0x005C1F50, nullptr, v[0], v[1], v[2]);
}
uint32_t __fastcall ZpbMF8E0(void* self, void*) {
    lab::rec(0x005BF8E0, self);
    const uint32_t r = lab::ret32();
    return (r & 0xFFFFFF00u) | (r & 3u);
}
uint32_t __stdcall ZpbM340(uint32_t a) { lab::rec(0x0047E340, nullptr, a); return lab::ret32(); }
uint32_t __cdecl ZpbMAlloc(uint32_t n) { lab::rec(0x004DFA10, nullptr, n); return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(lab::retPtr())); }
}

LAB_TEST(0x0044A190, 453, ZParticleBox_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0044A190;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&ZpbM340);
    cm.mock(0x005C0150, (void*)&ZpbRd<0x005C0150>::fn);
    cm.mock(0x005C0240, (void*)&ZpbRd<0x005C0240>::fn);
    cm.mock(0x005C06F0, (void*)&ZpbM06F0);
    cm.mock(0x005C1F50, (void*)&ZpbM1F50);
    cm.mock(0x005BF8E0, (void*)&ZpbMF8E0);
    cm.mock(0x005BF900, (void*)&lab::MockU32<0x005BF900>::fn);
    cm.mock(0x004DFA10, (void*)&ZpbMAlloc);
    cm.sites({0x0044A19E, 0x0044A1AB, 0x0044A1B8, 0x0044A1C5, 0x0044A1F6, 0x0044A202, 0x0044A209, 0x0044A21A, 0x0044A227, 0x0044A22E, 0x0044A23F, 0x0044A24C, 0x0044A259, 0x0044A260,
              0x0044A272, 0x0044A280, 0x0044A28E, 0x0044A29C, 0x0044A2AA, 0x0044A2BE, 0x0044A2CB, 0x0044A2D2, 0x0044A2DC, 0x0044A32C, 0x0044A340});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100];
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t b1[0x100], b2[0x100], b3[0x100];
    g_zpbSelf = self;
    lab::g_retPtrs = {b1, b2, b3};
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(b1, sizeof b1);
    sc.add(b2, sizeof b2);
    sc.add(b3, sizeof b3);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, b1, sizeof b1);
        lab::fill(c.rng, b2, sizeof b2);
        lab::fill(c.rng, b3, sizeof b3);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZParticleBox_vf110(self, nullptr, stream); });
    }
    lab::g_retPtrs.clear();
}

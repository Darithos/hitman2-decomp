// Differential test: ZCar_vf006 (0x0058FF40) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h; +0x98 = ECX of GetSceneCom and GeomRefToPtr).
//   Mocked direct calls (all 30 sites): 0x00595370 (parent loader: AL = 0 about 1/4 of the time with random upper EAX bits -> that path returns the callee's FULL EAX), 0x00593950 (sub-object
//   loader, logs its ECX offset), the stream readers 0x0042BEA0 (vec3: writes 12 random bytes through the pointer), 0x0042BEE0 (36 bytes), 0x0042BDE0 (4), 0x0042BE20 (1) - each logs the pointer
//   as an OFFSET into `this` and writes exactly the size the real reader writes, so a wrong field / order / pointer shows up in the post-state and the log -, 0x00422270 (GetSceneCom: returns
//   one of two CCom blocks as a full EAX), 0x00424330 (GeomRefToPtr: full random EAX that must come back in bits 8..31 of the result). Mocked virtual calls: the stream's slot 6 (ptr, 4 bytes) and
//   the CCom's slot 34 (a string constant and the out pointer: writes one dword through it, the original's argument slot). The stream has TWO vtables with different log tags and every mock may
//   switch them (re-read before each slot-6 call) and may switch g_pSysInterface to a second block (read #1 after the readers, read #2 after slot 34).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/player/ZCar_vf006.cpp"

namespace {
enum { kSelf = 0x1100 };
struct Chaos {
    lab::Scene* sc = nullptr;
    uint8_t* self = nullptr;
    uint8_t* stream = nullptr;
    lab::MockVT* vtA = nullptr; lab::MockVT* vtB = nullptr;
    uint8_t* sysA = nullptr; uint8_t* sysB = nullptr;
    void apply() {
        const uint32_t r = lab::ret32() & lab::ret32();
        if (r & 0x01) lab::putp(stream, 0, (r & 0x100) ? vtB->slot : vtA->slot);
        if (r & 0x02) sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)((r & 0x200) ? sysB : sysA));
    }
} g_ch;
uint32_t off(const void* p) { return (uint32_t)((const uint8_t*)p - g_ch.self); }
void fillN(void* p, uint32_t n) { uint8_t* b = (uint8_t*)p; for (uint32_t i = 0; i < n; ++i) b[i] = (uint8_t)lab::ret32(); }

uint8_t* g_com[2];
uint32_t __fastcall M595370(void* s, void*, void* stream) {
    lab::rec(0x00595370u, s, (uint32_t)(uintptr_t)stream);
    g_ch.apply();
    const uint32_t r = lab::ret32();
    uint32_t al = (r & 3) == 0 ? 0u : ((r >> 8) & 0xFFu);
    if (al == 0 && (r & 3) != 0) al = 1;
    return (lab::ret32() & 0xFFFFFF00u) | al;
}
uint32_t __fastcall M593950(void* s, void*, void* stream) { lab::rec(0x00593950u, nullptr, off(s), (uint32_t)(uintptr_t)stream); g_ch.apply(); return lab::ret32(); }
template <uint32_t ADDR, uint32_t N> uint32_t __fastcall MRead(void* s, void*, void* p) {
    lab::rec(ADDR, s, off(p));
    fillN(p, N);
    g_ch.apply();
    return lab::ret32();
}
uint32_t __fastcall M422270(void* s, void*) { lab::rec(0x00422270u, s); g_ch.apply(); return (uint32_t)(uintptr_t)g_com[lab::ret32() & 1]; }
uint32_t __fastcall M424330(void* s, void*, uint32_t a) { lab::rec(0x00424330u, s, a); g_ch.apply(); return lab::ret32(); }
uint32_t __fastcall M6(void* s, void*, void* p, uint32_t n) { lab::rec(0x2006u, s, off(p), n); fillN(p, n); g_ch.apply(); return lab::ret32(); }
uint32_t __fastcall M6B(void* s, void*, void* p, uint32_t n) { lab::rec(0x3006u, s, off(p), n); fillN(p, n); g_ch.apply(); return lab::ret32(); }
uint32_t __fastcall M34(void* s, void*, uint32_t a, uint32_t* p) { lab::rec(0x1022u, s, a); *p = lab::ret32(); g_ch.apply(); return lab::ret32(); }
} // namespace

LAB_TEST(0x0058FF40, 503, ZCar_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0058FF40;
    static lab::MockVT vtA, vtB, vtCom;
    vtA.set(6, (void*)&M6);
    vtB.set(6, (void*)&M6B);
    vtCom.set(34, (void*)&M34);
    lab::CallMocks cm;
    cm.mock(0x00595370, (void*)&M595370);
    cm.mock(0x00593950, (void*)&M593950);
    cm.mock(0x0042BEA0, (void*)&MRead<0x0042BEA0, 12>);
    cm.mock(0x0042BEE0, (void*)&MRead<0x0042BEE0, 36>);
    cm.mock(0x0042BDE0, (void*)&MRead<0x0042BDE0, 4>);
    cm.mock(0x0042BE20, (void*)&MRead<0x0042BE20, 1>);
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x0058FF49, 0x0058FF5E, 0x0058FF69, 0x0058FF74, 0x0058FF82, 0x0058FF90, 0x0058FF9E, 0x0058FFAC, 0x0058FFBA, 0x0058FFC8, 0x0058FFE6, 0x0058FFF4,
              0x00590012, 0x00590020, 0x0059002E, 0x0059003C, 0x0059004A, 0x00590058, 0x00590066, 0x00590074, 0x00590082, 0x00590090, 0x0059009E, 0x005900AC,
              0x005900BA, 0x005900C8, 0x005900D6, 0x005900E4, 0x005900F4, 0x00590125});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[kSelf];
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t com0[0x40], com1[0x40];
    g_com[0] = com0; g_com[1] = com1;
    alignas(16) uint8_t sysB[0x2000], engineB[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(com0, sizeof com0); sc.add(com1, sizeof com1);
    sc.add(sysB, sizeof sysB); sc.add(engineB, sizeof engineB);
    sys.declare(sc);
    g_ch.sc = &sc; g_ch.self = self; g_ch.stream = stream; g_ch.vtA = &vtA; g_ch.vtB = &vtB; g_ch.sysA = sys.blk; g_ch.sysB = sysB;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, com0, sizeof com0); lab::fill(c.rng, com1, sizeof com1);
        lab::putp(com0, 0, vtCom.slot); lab::putp(com1, 0, vtCom.slot);
        lab::fill(c.rng, sysB, sizeof sysB); lab::fill(c.rng, engineB, sizeof engineB);
        lab::putp(sysB, 0x98, engineB);
        sys.fill(c.rng);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);          // a mock may have switched the global in the previous case
        lab::putp(stream, 0, c.rng.coin() ? vtA.slot : vtB.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZCar_vf006(self, nullptr, stream); });
    }
}

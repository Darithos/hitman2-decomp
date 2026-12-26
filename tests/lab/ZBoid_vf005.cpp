// Differential test: ZBoid_vf005 (0x004F5940, __thiscall, one stack argument = the stream, RET 4) against the original code. All 85 direct call sites are mocked (callmock.h):
//   0x0047C0E0 (base-class save, ECX = this, RET 4): scripted full EAX whose AL is 0 about a quarter of the time (the early return hands that full EAX back);
//   0x0042BDC0 (dword) / 0x0042BE00 (byte): log the stream and the VALUE; 0x0042BE80 (12 bytes) / 0x0042BEC0 (36 bytes): log the stream and the ADDRESS as an offset into this
//   (all __thiscall on the stream, RET 4, random full EAX: the last 0x0042BDC0 result reaches EAX bits 8..31);
//   0x00424310 (GeomPtrToRef, ECX = engine, RET 4): logs the engine and the pointer, random result (which the next 0x0042BDC0 logs).
// Every stream mock may also overwrite a random dword of the boid's field range (so a field read early, before the call before it, gives another value) and may swap
// [sys+0x98] between two engine blocks (so the global and the engine pointer must be re-read before every lookup). [0x006A8C64] is a declared pointer global (sys block).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZBoid_vf005.cpp"

namespace {
uint8_t* bv5_self = nullptr;
uint8_t* bv5_sys = nullptr;
uint8_t* bv5_eng[2] = {nullptr, nullptr};
bool bv5_poke = false;
uint32_t bv5_off(const void* p) { const uint8_t* q = static_cast<const uint8_t*>(p); return (q >= bv5_self && q < bv5_self + 0x2C0) ? (uint32_t)(q - bv5_self) : 0xFFFFFFFFu; }
void bv5_disturb() {
    if (!bv5_poke) return;
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::put32(bv5_self, 0x105 + (lab::ret32() % (0x2A9 - 0x105)), lab::ret32());
    if ((r & 0x30) == 0) lab::putp(bv5_sys, 0x98, (lab::get32(bv5_sys, 0x98) == (uint32_t)(uintptr_t)bv5_eng[0]) ? (void*)bv5_eng[1] : (void*)bv5_eng[0]);
}
uint32_t __fastcall bv5_Hdr(void* self, void*, void* s) {
    lab::rec(0x0047C0E0u, self, s);
    const uint32_t r = lab::ret32();
    const uint32_t v = lab::ret32();
    return ((r & 3) == 0) ? (v & 0xFFFFFF00u) : ((v & 0xFFFFFF00u) | (1u + ((v & 0xFF) % 255u)));
}
template <unsigned ADDR> uint32_t __fastcall bv5_Val(void* s, void*, uint32_t v) {
    lab::rec(ADDR, s, v);
    bv5_disturb();
    return lab::ret32();
}
template <unsigned ADDR> uint32_t __fastcall bv5_Ptr(void* s, void*, void* p) {
    lab::rec(ADDR, s, bv5_off(p));
    bv5_disturb();
    return lab::ret32();
}
uint32_t __fastcall bv5_Ref(void* eng, void*, uint32_t p) {
    lab::rec(0x00424310u, eng, p);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004F5940, 1252, ZBoid_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004F5940;
    lab::CallMocks cm;
    cm.mock(0x0047C0E0, (void*)&bv5_Hdr);
    cm.mock(0x0042BDC0, (void*)&bv5_Val<0x0042BDC0>);
    cm.mock(0x0042BE00, (void*)&bv5_Val<0x0042BE00>);
    cm.mock(0x0042BE80, (void*)&bv5_Ptr<0x0042BE80>);
    cm.mock(0x0042BEC0, (void*)&bv5_Ptr<0x0042BEC0>);
    cm.mock(0x00424310, (void*)&bv5_Ref);
    cm.sites({0x004F5949, 0x004F5960, 0x004F596E, 0x004F597C, 0x004F598A, 0x004F5998, 0x004F59A6, 0x004F59B4, 0x004F59C2, 0x004F59D2, 0x004F59E2, 0x004F59FA, 0x004F5A02, 0x004F5A1A,
              0x004F5A22, 0x004F5A30, 0x004F5A3E, 0x004F5A4C, 0x004F5A5A, 0x004F5A68, 0x004F5A76, 0x004F5A84, 0x004F5A92, 0x004F5AA0, 0x004F5AAE, 0x004F5ABC, 0x004F5ACA, 0x004F5ADA,
              0x004F5AEA, 0x004F5AF8, 0x004F5B06, 0x004F5B14, 0x004F5B22, 0x004F5B30, 0x004F5B3E, 0x004F5B4C, 0x004F5B5A, 0x004F5B72, 0x004F5B7A, 0x004F5B88, 0x004F5B96, 0x004F5BAE,
              0x004F5BB6, 0x004F5BC4, 0x004F5BD2, 0x004F5BE0, 0x004F5BEE, 0x004F5BFC, 0x004F5C0A, 0x004F5C18, 0x004F5C26, 0x004F5C34, 0x004F5C42, 0x004F5C50, 0x004F5C5E, 0x004F5C76,
              0x004F5C7E, 0x004F5C8C, 0x004F5C9A, 0x004F5CA8, 0x004F5CB6, 0x004F5CC4, 0x004F5CDC, 0x004F5CE4, 0x004F5CF2, 0x004F5D00, 0x004F5D17, 0x004F5D1F, 0x004F5D2D, 0x004F5D3B,
              0x004F5D49, 0x004F5D61, 0x004F5D69, 0x004F5D77, 0x004F5D85, 0x004F5D93, 0x004F5DAB, 0x004F5DB3, 0x004F5DCA, 0x004F5DD2, 0x004F5DE0, 0x004F5DEE, 0x004F5DFC, 0x004F5E0A,
              0x004F5E18});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x2C0];
    alignas(16) static uint8_t stream[0x40];
    alignas(16) static uint8_t sysblk[0x2000];
    alignas(16) static uint8_t eng0[0x40];
    alignas(16) static uint8_t eng1[0x40];
    bv5_self = self;
    bv5_sys = sysblk;
    bv5_eng[0] = eng0;
    bv5_eng[1] = eng1;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(eng0, sizeof eng0);
    sc.add(eng1, sizeof eng1);
    sc.globalPtr(0x006A8C64, sysblk, sizeof sysblk);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, sysblk, sizeof sysblk);
        lab::fill(c.rng, eng0, sizeof eng0);
        lab::fill(c.rng, eng1, sizeof eng1);
        lab::putp(sysblk, 0x98, (c.rng.u32() & 1) ? (void*)eng1 : (void*)eng0);
        bv5_poke = c.rng.below(3) != 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZBoid_vf005(self, nullptr, stream); });
    }
}

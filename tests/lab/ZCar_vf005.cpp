// Differential test: ZCar_vf005 (0x0058FD80, RET 4): save-game writer of a car. Lab v2. Mocked: the base 0x005952F0 (site 0x0058FD89; AL = 0 about a quarter of the time, junk in bits 8..31: the
// function returns that EAX untouched on failure), 0x00593760 (member, ECX = this+0x32E), the operator<< helpers 0x0042BE80 / 0x0042BEC0 (pointer argument), 0x0042BDC0 (dword value),
// 0x0042BE00 (zero-extended byte; random FULL EAX: on success the function returns (that EAX & ~0xFF) | 1) and the stream's virtual slot 4 (+0x10, (ptr, 4)).
// The call log records every argument VALUE (pointers into `this` are logged as is: the same in both runs), in order, so the exact field offsets, the zero-extension of the two byte fields and
// the unaligned dword at +0x1031 are checked. Every helper mock also CHANGES a random field of `this` (a third of the time): the original reads each field right before its call, so a
// reimplementation that reads ahead would log a different value.
#include "lab.h"
#include "callmock.h"
#include "../../src/player/ZCar_vf005.cpp"

namespace {
alignas(16) uint8_t g_self[0x1060];
void Mutate() {
    static const uint16_t kOffs[] = {0xFDE, 0xFE2, 0xFE6, 0xFEF, 0xFF3, 0xFF8, 0xFFC, 0x1000, 0x1004, 0x1008, 0x100C, 0x1010, 0x1014, 0x1018, 0x101C, 0x1020, 0x1024, 0x1028, 0x102C, 0x1031, 0xFEA};
    const uint32_t r = lab::ret32();
    if (r % 3 != 0) return;
    lab::put32(g_self, kOffs[(r >> 4) % (sizeof kOffs / sizeof kOffs[0])], lab::ret32());
}
uint32_t __fastcall M5952F0(void* self, void*, void* stream) {
    lab::rec(0x005952F0u, self, stream);
    const uint32_t r = lab::ret32();
    const uint32_t full = lab::ret32();
    const uint32_t al = (r & 3) == 0 ? 0u : (((r >> 8) & 0xFFu) | 1u);
    return (full & 0xFFFFFF00u) | al;
}
uint32_t __fastcall M593760(void* self, void*, void* stream) { lab::rec(0x00593760u, self, stream); return lab::ret32(); }
template <unsigned ADDR> uint32_t __fastcall MPtr(void* stream, void*, void* p) { lab::rec(ADDR, stream, p); Mutate(); return lab::ret32(); }
template <unsigned ADDR> uint32_t __fastcall MVal(void* stream, void*, uint32_t v) { lab::rec(ADDR, stream, v); Mutate(); return lab::ret32(); }
uint32_t __fastcall MSlot4(void* stream, void*, uint32_t p, uint32_t n) { lab::rec(4, stream, p, n); Mutate(); return lab::ret32(); }
} // namespace

LAB_TEST(0x0058FD80, 440, ZCar_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0058FD80;
    lab::CallMocks cm;
    cm.mock(0x005952F0, (void*)&M5952F0);
    cm.mock(0x00593760, (void*)&M593760);
    cm.mock(0x0042BE80, (void*)&MPtr<0x0042BE80>);
    cm.mock(0x0042BEC0, (void*)&MPtr<0x0042BEC0>);
    cm.mock(0x0042BDC0, (void*)&MVal<0x0042BDC0>);
    cm.mock(0x0042BE00, (void*)&MVal<0x0042BE00>);
    cm.sites({0x0058FD89, 0x0058FD9E, 0x0058FDA9, 0x0058FDB4, 0x0058FDC2, 0x0058FDD0, 0x0058FDDE, 0x0058FDEC, 0x0058FDFA, 0x0058FE08, 0x0058FE26, 0x0058FE36, 0x0058FE54, 0x0058FE62,
              0x0058FE70, 0x0058FE7E, 0x0058FE8C, 0x0058FE9A, 0x0058FEA8, 0x0058FEB6, 0x0058FEC4, 0x0058FED2, 0x0058FEE0, 0x0058FEEE, 0x0058FEFC, 0x0058FF0A, 0x0058FF1C, 0x0058FF2C});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtStream;
    vtStream.set(4, (void*)&MSlot4);
    alignas(16) uint8_t stream[0x40];
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(stream, 0, vtStream.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, stream); }, [&] { return h2::impl::ZCar_vf005(g_self, nullptr, stream); });
    }
}

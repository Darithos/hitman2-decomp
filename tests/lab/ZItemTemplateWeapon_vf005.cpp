// Differential test: ZItemTemplateWeapon_vf005 (0x00475490) against the original code. The five direct callees are mocked (tests/lab/callmock.h) and return random
// full 32-bit values: EAX at the RET is (last 0x0042BDC0 result & 0xFFFFFF00) | 1 and the lab compares all 32 bits. The two 0x0042BDC0 arguments are VALUES read
// from this+0x123 / +0x127 right before each call; the mocks sometimes rewrite those fields, so reading them too early would be a MISMATCH.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemTemplateWeapon_vf005.cpp"

namespace {

uint8_t* g_self = nullptr;

void poke() {                                                             // a scripted write into the fields the original reads later
    const uint32_t r = lab::ret32();
    if (r & 1) lab::put32(g_self, 0x123, lab::ret32());
    if (r & 2) lab::put32(g_self, 0x127, lab::ret32());
}
uint32_t __fastcall M472C10(void* self, void*, uint32_t save) { lab::rec(0x00472C10, self, save); poke(); return lab::ret32(); }
uint32_t __fastcall M42BEC0(void* self, void*, uint32_t p)    { lab::rec(0x0042BEC0, self, p);    poke(); return lab::ret32(); }
uint32_t __fastcall M42BE80(void* self, void*, uint32_t p)    { lab::rec(0x0042BE80, self, p);    poke(); return lab::ret32(); }
uint32_t __fastcall M42BDC0(void* self, void*, uint32_t v)    { lab::rec(0x0042BDC0, self, v);    poke(); return lab::ret32(); }

} // namespace

LAB_TEST(0x00475490, 77, ZItemTemplateWeapon_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00475490;
    lab::CallMocks cm;
    cm.mock(0x00472C10, (void*)&M472C10);
    cm.mock(0x0042BEC0, (void*)&M42BEC0);
    cm.mock(0x0042BE80, (void*)&M42BE80);
    cm.mock(0x0042BDC0, (void*)&M42BDC0);
    cm.sites({0x00475499, 0x004754A7, 0x004754B5, 0x004754C3, 0x004754D1});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x140];
    alignas(16) uint8_t save[0x40];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(save, sizeof save);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, save, sizeof save);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, save); }, [&] { return h2::impl::ZItemTemplateWeapon_vf005(self, nullptr, save); });
    }
}

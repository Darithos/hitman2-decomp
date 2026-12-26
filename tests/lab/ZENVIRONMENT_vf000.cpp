// Differential test: ZENVIRONMENT_vf000 (0x0043A370) against the original code. Lab v2: its three direct calls (all __thiscall, RET 4, `this` = this->8) are mocked.
//   0x005BBD00(this->8, &v)   0x005BA9B0(this->8, &v)   0x005BBCC0(this->8, 0)       EAX of the original = the result of the LAST call
// v is the original's 12-byte local (zeroed before the first call): the mocks log its three dwords BY VALUE (its address differs between the two runs),
// the first mock fills all 12 bytes, and the first two mocks re-point this->8 (the original re-reads it before every call).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZENVIRONMENT_vf000.cpp"

namespace {
uint8_t* g_self = nullptr;
alignas(16) uint8_t g_x[3][16];                                          // three distinct "light" objects (never dereferenced by the mocks)
void Repoint() {
    const uint32_t r = lab::ret32();
    if (r & 4) lab::putp(g_self, 8, g_x[(r >> 3) % 3]);                  // sometimes switch this->8, sometimes keep it
}
uint32_t __fastcall M5BBD00(void* x, void*, uint32_t* v) {
    lab::rec(0x005BBD00, x, v[0], v[1], v[2]);                           // the zeros the original stored before the call
    for (int k = 0; k < 3; ++k) v[k] = lab::ret32();                     // writes the WHOLE 12-byte region
    Repoint();
    return lab::ret32();
}
uint32_t __fastcall M5BA9B0(void* x, void*, uint32_t* v) {
    lab::rec(0x005BA9B0, x, v[0], v[1], v[2]);                           // same buffer, as the first callee left it
    Repoint();
    return lab::ret32();
}
}

LAB_TEST(0x0043A370, 71, ZENVIRONMENT_vf000) {
    typedef uint32_t(__thiscall * Fn)(void*);                            // plain RET; EAX = the 0x005BBCC0 result
    const Fn original = (Fn)0x0043A370;
    lab::CallMocks cm;
    cm.mock(0x005BBD00, (void*)&M5BBD00);
    cm.mock(0x005BA9B0, (void*)&M5BA9B0);
    cm.mock(0x005BBCC0, (void*)&lab::MockU32<0x005BBCC0, uint32_t>::fn);
    cm.sites({0x0043A396, 0x0043A3A3, 0x0043A3AD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::putp(self, 8, g_x[c.rng.below(3)]);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self); }, [&] { return h2::impl::ZENVIRONMENT_vf000(self, nullptr); });
    }
}

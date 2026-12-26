// Differential test: ZItemWeapon_vf006 (0x00475F50) against the original code. All 31 direct calls are mocked (callmock.h): the base loader 0x00473660 (logs this + stream), the stream
// operators 0x0042BDE0 (int, writes 4 bytes), 0x0042BE20 (bool, 1 byte), 0x0042BEA0 (float[3], 12 bytes) through their destination pointer (logged as an offset inside `this`; the one local
// destination, the original's own argument slot, is logged as a marker, and is written only 3 times out of 4 so the original's initial slot value S shows up too), and 0x0042C010 (logs the
// REFTAB* dword read from this+0xBB). Every operator returns either its receiver (as the real ones do) or a random value, so a wrong receiver chain (`mov ecx,eax`) is visible in the
// log, and the final EAX (callee result with AL forced to 1) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/weapons/ZItemWeapon_vf006.cpp"

namespace {
uint8_t* g_self = nullptr;
constexpr uint32_t kSelf = 0x110;
template <unsigned ADDR, unsigned N> struct Rd {
    static uint32_t __fastcall fn(void* self, void*, void* dest) {
        const uint8_t* d = static_cast<const uint8_t*>(dest);
        const bool in = d >= g_self && d < g_self + kSelf;
        lab::rec(ADDR, self, in ? (uint32_t)(d - g_self) : 0xFFFF0000u);
        if (in || (lab::ret32() & 3) != 0) {
            for (unsigned n = 0; n < N; n += 4) {
                const uint32_t v = lab::ret32();
                memcpy(dest, &v, (N - n) < 4 ? (N - n) : 4);
                dest = static_cast<uint8_t*>(dest) + 4;
            }
        }
        const uint32_t r = lab::ret32();
        return (r & 1) ? (uint32_t)(uintptr_t)self : (r | 2);
    }
};
} // namespace

LAB_TEST(0x00475F50, 446, ZItemWeapon_vf006) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00475F50;
    lab::CallMocks cm;
    cm.mock(0x00473660, (void*)&lab::MockU32<0x00473660, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&Rd<0x0042BDE0, 4>::fn);
    cm.mock(0x0042BE20, (void*)&Rd<0x0042BE20, 1>::fn);
    cm.mock(0x0042BEA0, (void*)&Rd<0x0042BEA0, 12>::fn);
    cm.mock(0x0042C010, (void*)&lab::MockU32<0x0042C010, uint32_t>::fn);
    cm.sites({0x00475F59, 0x00475F67, 0x00475F75, 0x00475F83, 0x00475F98, 0x00475F9F, 0x00475FB9, 0x00475FC0, 0x00475FC7, 0x00475FED, 0x00475FF4, 0x00475FFB, 0x00476009, 0x00476017, 0x0047603A, 0x00476041, 0x00476048, 0x0047604F, 0x0047605D, 0x00476072, 0x00476079, 0x0047608E, 0x00476095, 0x004760BF, 0x004760C6, 0x004760CD, 0x004760D4, 0x004760DB, 0x004760E9, 0x004760F4, 0x00476102});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[kSelf];
    g_self = self;
    lab::Scene sc;
    sc.add(self, sizeof self);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        void* stream = (void*)(uintptr_t)(c.rng.u32() | 0x100u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); },
                  [&] { return h2::impl::ZItemWeapon_vf006(self, nullptr, stream); });
    }
}

// Differential test: ZTRACKLNKHM2_vf413 (0x0050AC10) against the original code. EAX is compared in all 32 bits.
//
// Global fixture: 0x006A8C64 (lab::SysIf). 0x00424330 is mocked: returns the object R or 0 (1 in 5). The object has a mock vtable:
//   slot 309 (no args)  -> R about half of the time, else another pointer value (compared with R only)
//   slot 9 (no args), 239 (1 arg), 271 (2 args), and R's slot 177 (no args) are NAKED EAX pass-throughs that log their entry EAX and then, like real methods may, return it unchanged,
//   write only AL (zero / non-zero), or a full value. The original calls them with EAX = R's vtable pointer (slot 177), the slot-177 result (slot 9), the vtable pointer of the object (slot 239)
//   and the slot-239 result (slot 271): the full-EAX comparison (and the logged entry EAX) fails unless the reimplementation preloads exactly that.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZTRACKLNKHM2_vf413.cpp"

namespace {
uint8_t* g_R = nullptr;
uint32_t EaxBody(uint32_t slot, uint32_t nargs, void* self, uint32_t eaxIn, const uint32_t* a) {
    lab::g_env.log.push_back(slot);
    lab::g_env.log.push_back(lab::u32Of(self));
    lab::g_env.log.push_back(eaxIn);
    for (uint32_t i = 0; i < nargs; ++i) lab::g_env.log.push_back(a[i]);
    const uint32_t k = lab::ret32();
    switch (k % 6) {
        case 0: return eaxIn;                                                        // returns without writing EAX
        case 1: return eaxIn & 0xFFFFFF00u;                                          // only AL written (0)
        case 2: return (eaxIn & 0xFFFFFF00u) | (1u + (k >> 8) % 255u);               // only AL written (non-zero)
        case 3: return lab::ret32();                                                 // full EAX
        case 4: return 0u;
        default: return lab::ret32() & 0xFFFFFF00u;                                  // full EAX with AL == 0
    }
}
}
#define EAX_MOCK(NAME, SLOT, NARGS, RETBYTES)                                                                                           \
    namespace {                                                                                                                         \
    uint32_t __cdecl NAME##_H(void* self, uint32_t eaxIn, const uint32_t* a) { return EaxBody(SLOT, NARGS, self, eaxIn, a); }          \
    __declspec(naked) void NAME() {                                                                                                     \
        __asm lea edx, [esp + 4]                                                                                                        \
        __asm push edx                                                                                                                  \
        __asm push eax                                                                                                                  \
        __asm push ecx                                                                                                                  \
        __asm call NAME##_H                                                                                                             \
        __asm add esp, 12                                                                                                               \
        __asm ret RETBYTES                                                                                                              \
    }                                                                                                                                   \
    }
EAX_MOCK(M9, 9, 0, 0)
EAX_MOCK(M177, 177, 0, 0)
EAX_MOCK(M239, 239, 1, 4)
EAX_MOCK(M271, 271, 2, 8)
namespace {
uint32_t __fastcall M424330(void* self, void*, uint32_t v) {
    lab::rec(0x00424330, self, v);
    const uint32_t r = lab::ret32();
    return (r % 5 == 0) ? 0u : (uint32_t)(uintptr_t)g_R;
}
uint32_t __fastcall M309(void* self, void*) {
    lab::rec(309, self);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (uint32_t)(uintptr_t)g_R : (0x1000u + (r >> 4));
}
}

LAB_TEST(0x0050AC10, 114, ZTRACKLNKHM2_vf413) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0050AC10;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x0050AC25});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t R[0x40];
    g_R = R;
    lab::MockVT vt, vtR;
    vt.set(309, (void*)&M309);
    vt.set(9, (void*)&M9);
    vt.set(239, (void*)&M239);
    vt.set(271, (void*)&M271);
    vtR.set(177, (void*)&M177);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(R, sizeof R);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, R, sizeof R);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        lab::putp(R, 0, vtR.slot);
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, a); }, [&] { return h2::impl::ZTRACKLNKHM2_vf413(self, nullptr, a); });
    }
    g_R = nullptr;
}

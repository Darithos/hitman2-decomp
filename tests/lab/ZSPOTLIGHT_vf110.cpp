// Differential test: ZSPOTLIGHT_vf110 (0x00442E70) against the original code. The direct callees are mocked (tests/lab/callmock.h):
//   0x00442B80  __thiscall(this, stream), RET 4, result ignored
//   0x005BF8E0  __thiscall on the stream, no stack args: random full EAX whose AL is 1 about half of the time (AL == 1 selects the three-read branch; AL=0 with non-zero upper bits,
//               AL=2, AL=0xFF and AL=1 with non-zero upper bits are all driven: only AL may be tested). Its full EAX is what the original has at the 0x005BF900 call when AL != 1.
//   0x005C0150  __thiscall on the stream (stream, dest*, count), RET 8: writes a scripted dword into dest and returns a random FULL EAX (what is in EAX at the 0x005BF900 call when
//               the branch is taken). The dest pointers are stack addresses (they differ between the original and the reimplementation), so the mock logs VALUES: after writing it
//               logs the current contents of every dest of this run, which shows that the three dests are distinct, dword-sized and not clobbered by each other.
//   0x005BF900  __thiscall on the stream, no stack args: naked pass-through mock that, like the real callee, sometimes returns WITHOUT writing EAX (EAX = (entry EAX & 0xFFFFFF00) | 0xFF),
//               otherwise a full random EAX. The full EAX is compared; the partial case is only right if the entry EAX was the right previous result (preload thunk of the reimplementation).
#include <vector>
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZSPOTLIGHT_vf110.cpp"

namespace {
std::vector<uint32_t*> g_dests_ZSPOTLIGHT_vf110;
uint32_t __fastcall ZSPOTLIGHT_vf110_M442B80(void* self, void*, uint32_t stream) {
    g_dests_ZSPOTLIGHT_vf110.clear();                                           // first call of a run
    lab::rec(0x00442B80, self, stream);
    return lab::ret32();                                                        // ignored by the original
}
uint32_t __fastcall ZSPOTLIGHT_vf110_M5BF8E0(void* self, void*) {
    lab::rec(0x005BF8E0, self);
    const uint32_t r = lab::ret32();
    switch (lab::ret32() & 7) {
        case 0: return (r & 0xFFFFFF00u) | 1u;                                  // AL == 1, upper bits random
        case 1: return 1u;                                                      // exactly 1
        case 2: return (r & 0xFFFFFF00u) | 1u;
        case 3: return r & 0xFFFFFF00u;                                         // AL == 0, upper bits non-zero
        case 4: return (r & 0xFFFFFF00u) | 2u;
        case 5: return (r & 0xFFFFFF00u) | 0xFFu;
        case 6: return (r & 0xFFFFFF00u) | 1u;
        default: return r;                                                      // fully random
    }
}
uint32_t __fastcall ZSPOTLIGHT_vf110_M5C0150(void* self, void*, uint32_t* dest, uint32_t count) {
    lab::rec(0x005C0150, self, count);
    *dest = lab::ret32();                                                       // one dword: count is 1
    g_dests_ZSPOTLIGHT_vf110.push_back(dest);
    for (uint32_t* d : g_dests_ZSPOTLIGHT_vf110) lab::g_env.log.push_back(*d);
    return lab::ret32();
}
uint32_t __cdecl ZSPOTLIGHT_vf110_H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;                            // record byte 0xFF: only AL written
    return lab::ret32();
}
__declspec(naked) void ZSPOTLIGHT_vf110_M5BF900() {   // __thiscall, no stack arguments, RET 0; calls H5BF900(ecx, eax) and returns its result
    __asm {
        push eax
        push ecx
        call ZSPOTLIGHT_vf110_H5BF900
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x00442E70, 81, ZSPOTLIGHT_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00442E70;
    lab::CallMocks cm;
    cm.mock(0x00442B80, (void*)&ZSPOTLIGHT_vf110_M442B80);
    cm.mock(0x005BF8E0, (void*)&ZSPOTLIGHT_vf110_M5BF8E0);
    cm.mock(0x005C0150, (void*)&ZSPOTLIGHT_vf110_M5C0150);
    cm.mock(0x005BF900, (void*)&ZSPOTLIGHT_vf110_M5BF900);
    cm.sites({0x00442E79, 0x00442E80, 0x00442E92, 0x00442EA0, 0x00442EAE, 0x00442EB5});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stream[2][0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream[0], sizeof stream[0]);
        lab::fill(c.rng, stream[1], sizeof stream[1]);
        void* const st = stream[c.rng.u32() & 1];
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, st); }, [&] { return h2::impl::ZSPOTLIGHT_vf110(self, nullptr, st); });
    }
    g_dests_ZSPOTLIGHT_vf110.clear();
}

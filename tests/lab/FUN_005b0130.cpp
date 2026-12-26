// Differential test: FUN_005b0130 (0x005B0130) against the original code. __thiscall, two stack arguments (RET 8); EAX = this. Two allocations: the 0x1C-byte sub-object (may fail: null) and the a2*4-byte slot array.
// The allocator object behind the global 0x006A8C58 (via the .rdata dword 0x006643CC) is null (CRT 0x005A0D7B, cdecl 1 arg, mocked at 0x005B0163 / 0x005B01B8) or has slot 1 (+4, 1 arg); the first call of a run
// returns the object block (or null), the second the array block (never null). a2 is 0..6 (a1 shift counts 0..40 include values above 31).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_005b0130.cpp"

namespace {
alignas(16) uint8_t Trt_obj[0x40], Trt_arr[0x40], Trt_alloc[0x20];
uint32_t Trt_calls = 0, Trt_objNull = 0;
uint32_t Trt_next() { return (Trt_calls++ == 0) ? (Trt_objNull ? 0u : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Trt_obj))) : static_cast<uint32_t>(reinterpret_cast<uintptr_t>(Trt_arr)); }
uint32_t __fastcall Trt_M1(void* self, void*, uint32_t n) { lab::rec(1u, self, n); return Trt_next(); }
uint32_t __cdecl Trt_Mnew(uint32_t n) { lab::rec(0x005A0D7Bu, nullptr, n); return Trt_next(); }
} // namespace

LAB_TEST(0x005B0130, 197, FUN_005b0130) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t);
    const Fn original = (Fn)0x005B0130;
    lab::CallMocks cm;
    cm.mock(0x005A0D7B, (void*)&Trt_Mnew);
    cm.sites({0x005B0163, 0x005B01B8});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x20];
    static lab::MockVT vt;
    vt.set(1, (void*)&Trt_M1);
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(Trt_obj, sizeof Trt_obj);
    sc.add(Trt_arr, sizeof Trt_arr);
    sc.add(Trt_alloc, sizeof Trt_alloc);
    sc.globalPtr(0x006A8C58, Trt_alloc, 0);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, Trt_obj, sizeof Trt_obj);
        lab::fill(c.rng, Trt_arr, sizeof Trt_arr);
        lab::fill(c.rng, Trt_alloc, sizeof Trt_alloc);
        lab::putp(Trt_alloc, 0, vt.slot);
        sc.globalPtr(0x006A8C58, c.rng.below(3) == 0 ? nullptr : (void*)Trt_alloc, 0);
        Trt_objNull = c.rng.below(6) == 0;
        const uint32_t a1 = c.rng.below(41);
        const uint32_t a2 = c.rng.below(7);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { Trt_calls = 0; return original(self, a1, a2); },
                  [&] { Trt_calls = 0; return h2::impl::FUN_005b0130(self, nullptr, a1, a2); });
    }
}

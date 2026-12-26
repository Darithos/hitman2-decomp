// Differential test: FUN_00571040 (0x00571040, __thiscall(this, arg), RET 4) against the original.
// this+0x1C -> A, A+8 -> B, B+0x3C = flags (bit 0x1000 set in 3 cases of 4). g_pSysInterface (0x006A8C64) through the sysif.h fixture (engine object at
// sys+0x98). Direct mocks: 0x00422270 (site 0x0057105E, thiscall no args) logs ECX and returns the object block obj; 0x00424330 (site 0x0057108F, thiscall
// RET 4) logs ECX and v, returns 0 in 1 case of 3 else a random dword; 0x0042DD40 (site 0x0057109E, thiscall RET 4) logs ECX and its argument, returns a
// random dword. obj's slot 34 (+0x88, RET 8: frame evidence) logs ECX, the name address (must be 0x00684B74) and the value its out pointer holds on entry
// (must be 0), then writes a scripted dword through it. Full EAX compared; arg random.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00571040.cpp"

namespace {
uint8_t* t571040_obj = nullptr;
uint32_t __fastcall t571040_M2270(void* self, void* /*edx*/) { lab::rec(0x00422270u, self); return (uint32_t)(uintptr_t)t571040_obj; }
uint32_t __fastcall t571040_M4330(void* self, void* /*edx*/, uint32_t v) {
    lab::rec(0x00424330u, self, v);
    return (lab::ret32() % 3u == 0u) ? 0u : (lab::ret32() | 1u);
}
uint32_t __fastcall t571040_MDD40(void* self, void* /*edx*/, uint32_t a) { lab::rec(0x0042DD40u, self, a); return lab::ret32(); }
uint32_t __fastcall t571040_V34(void* self, void* /*edx*/, uint32_t name, uint32_t* out) {
    lab::rec(34, self, name, *out);
    *out = lab::ret32();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00571040, 104, FUN_00571040) {
    typedef uint32_t(__fastcall * Fn)(void*, void*, uint32_t);
    const Fn original = (Fn)0x00571040;
    lab::CallMocks cm;
    cm.mock(0x00422270, (void*)&t571040_M2270);
    cm.mock(0x00424330, (void*)&t571040_M4330);
    cm.mock(0x0042DD40, (void*)&t571040_MDD40);
    cm.sites({0x0057105E, 0x0057108F, 0x0057109E});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x40];
    alignas(16) static uint8_t A[0x20];
    alignas(16) static uint8_t B[0x40];
    alignas(16) static uint8_t obj[0x20];
    t571040_obj = obj;
    static lab::MockVT vto;
    vto.set(34, (void*)&t571040_V34);
    static lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(A, sizeof A);
    sc.add(B, sizeof B);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, A, sizeof A);
        lab::fill(c.rng, B, sizeof B);
        lab::fill(c.rng, obj, sizeof obj);
        sys.fill(c.rng);
        lab::putp(self, 0x1C, A);
        lab::putp(A, 8, B);
        lab::putp(obj, 0, vto.slot);
        uint32_t f = c.rng.u32();
        f = (c.rng.below(4) == 0) ? (f & ~0x1000u) : (f | 0x1000u);
        lab::put32(B, 0x3C, f);
        void* const edxv = (void*)(uintptr_t)c.rng.u32();
        const uint32_t a = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, edxv, a); }, [&] { return h2::impl::FUN_00571040(self, edxv, a); });
    }
}

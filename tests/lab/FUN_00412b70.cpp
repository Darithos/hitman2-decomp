// Differential test: FUN_00412B70 (0x00412B70) against the original code. __thiscall, one stack argument (RET 4: the object a1); EAX = (a failing step's result with AL cleared) / 0 / 1: all 32 bits compared.
// Like FUN_00412460 the steps are __stdcall virtual methods called with the object as the FIRST STACK ARGUMENT: a1 slot 3 (+0xC: obj, this+0xAE, &[this+0x12], 0: logs the offsets and WRITES the stream object into
// [this+0x12], or leaves 0 a sixth of the time), the stream's slots 11 (+0x2C), 13 (+0x34: logs the value read from [g_pSysInterface+0x7D8] and 5), 3 (+0xC: obj, this+0x16, result ignored) and 4 (+0x10: obj, 0x411F70, obj, 3);
// the old helper object [this+0xC6] gets vf0(0) (the deleting destructor, thiscall) and 0x00412CC0 (mocked at 0x00412C4E: thiscall RET 0) ends the sequence. Each step fails (negative result with random bits) a quarter of the time.
// Fixture: g_pSysInterface (lab::SysIf). The signed compares (jge / jle) against 0 / 2 / 0x10 are exercised by the random field values [this+0x22] / [this+0x26].
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_00412b70.cpp"

namespace {
alignas(16) uint8_t Tsy_self[0x200], Tsy_a1[0x20], Tsy_stream[0x20], Tsy_dtor[0x20];
lab::MockVT Tsy_a1vt, Tsy_svt, Tsy_dvt;
uint32_t Tsy_off(const void* p) { return static_cast<uint32_t>(reinterpret_cast<const uint8_t*>(p) - Tsy_self); }
uint32_t Tsy_step() { const uint32_t r = lab::ret32(); return (r % 4 == 0) ? (r | 0x80000000u) : (r & 0x7FFFFFFFu); }
uint32_t __stdcall Tsy_Ma1(void* obj, void* p1, void* p2, uint32_t z) {
    lab::rec(3u, obj, Tsy_off(p1), Tsy_off(p2), z);
    lab::putp(p2, 0, (lab::ret32() % 6 == 0) ? nullptr : static_cast<void*>(Tsy_stream));
    return Tsy_step();
}
uint32_t __stdcall Tsy_M11(void* obj, uint32_t s) { lab::rec(11u, obj, s); return Tsy_step(); }
uint32_t __stdcall Tsy_M13(void* obj, uint32_t v, uint32_t k) { lab::rec(13u, obj, v, k); return Tsy_step(); }
uint32_t __stdcall Tsy_Ms3(void* obj, void* p) { lab::rec(0x1003u, obj, Tsy_off(p)); return lab::ret32(); }
uint32_t __stdcall Tsy_M4(void* obj, uint32_t fn, void* obj2, uint32_t k) { lab::rec(4u, obj, fn, obj == obj2 ? 1u : 0u, k); return Tsy_step(); }
uint32_t __fastcall Tsy_Md0(void* self, void*, uint32_t flag) { lab::rec(0u, self, flag); return lab::ret32(); }
uint32_t __fastcall Tsy_M412cc0(void* self, void*) { lab::rec(0x00412CC0u, self); const uint32_t r = lab::ret32(); return (r % 3 == 0) ? (r | 1u) : 0u; }
} // namespace

LAB_TEST(0x00412B70, 248, FUN_00412b70) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00412B70;
    lab::CallMocks cm;
    cm.mock(0x00412CC0, (void*)&Tsy_M412cc0);
    cm.sites({0x00412C4E});
    if (!cm.ok()) c.fail("call mock setup failed");
    Tsy_a1vt.set(3, (void*)&Tsy_Ma1);
    Tsy_svt.set(11, (void*)&Tsy_M11);
    Tsy_svt.set(13, (void*)&Tsy_M13);
    Tsy_svt.set(3, (void*)&Tsy_Ms3);
    Tsy_svt.set(4, (void*)&Tsy_M4);
    Tsy_dvt.set(0, (void*)&Tsy_Md0);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(Tsy_self, sizeof Tsy_self);
    sc.add(Tsy_a1, sizeof Tsy_a1);
    sc.add(Tsy_stream, sizeof Tsy_stream);
    sc.add(Tsy_dtor, sizeof Tsy_dtor);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, Tsy_self, sizeof Tsy_self);
        lab::fill(c.rng, Tsy_a1, sizeof Tsy_a1);
        lab::fill(c.rng, Tsy_stream, sizeof Tsy_stream);
        lab::fill(c.rng, Tsy_dtor, sizeof Tsy_dtor);
        sys.fill(c.rng);
        lab::putp(Tsy_a1, 0, Tsy_a1vt.slot);
        lab::putp(Tsy_stream, 0, Tsy_svt.slot);
        lab::putp(Tsy_dtor, 0, Tsy_dvt.slot);
        lab::putp(Tsy_self, 0xC6, Tsy_dtor);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Tsy_self, Tsy_a1); }, [&] { return h2::impl::FUN_00412b70(Tsy_self, nullptr, Tsy_a1); });
    }
}

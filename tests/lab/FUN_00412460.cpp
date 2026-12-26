// Differential test: FUN_00412460 (0x00412460) against the original code. __thiscall, one stack argument (RET 4: the object a1); EAX = (a failing step's result with AL cleared) or (the last result with AL = 1): all 32 bits compared.
// The calls go through vtable slots of objects passed as the FIRST STACK ARGUMENT (the callees are __stdcall: the lab mocks are __stdcall with 4 / 2 / 3 / 3 dwords): a1 slot 3 (+0xC: obj, this+0x1A6, this+0x12, 0: logs both
// pointers as offsets from `this` and WRITES the stream object into [this+0x12]), the stream's slots 11 (+0x2C, logs the string argument), 13 (+0x34, logs the value read from [g_pSysInterface+0x7D8] and 6) and 6 (+0x18:
// logs the 20-byte parameter block by content: {0x14, 0x10, 0, 0, 0x14}); the last call is this->vf3 (+0xC, thiscall, no args). Each step returns zero (continue) or a random non-zero full EAX (the failing exit)
// with probabilities that reach every exit. Fixture: g_pSysInterface (lab::SysIf).
#include "lab.h"
#include "sysif.h"
#include "../../src/engine/FUN_00412460.cpp"

namespace {
alignas(16) uint8_t Tsx_self[0x200], Tsx_a1[0x20], Tsx_stream[0x20];
lab::MockVT Tsx_a1vt, Tsx_svt, Tsx_tvt;
uint32_t Tsx_step() { const uint32_t r = lab::ret32(); return (r % 4 == 0) ? (r | 0x100u) : 0u; }
uint32_t Tsx_off(const void* p) { return static_cast<uint32_t>(reinterpret_cast<const uint8_t*>(p) - Tsx_self); }
uint32_t __stdcall Tsx_M3(void* obj, void* p1, void* p2, uint32_t z) {
    lab::rec(3u, obj, Tsx_off(p1), Tsx_off(p2), z);
    lab::putp(p2, 0, Tsx_stream);
    return Tsx_step();
}
uint32_t __stdcall Tsx_M11(void* obj, const char* s) { lab::rec(11u, obj, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(s))); return Tsx_step(); }
uint32_t __stdcall Tsx_M13(void* obj, uint32_t v, uint32_t k) { lab::rec(13u, obj, v, k); return Tsx_step(); }
uint32_t __stdcall Tsx_M6(void* obj, uint32_t one, const uint32_t* blk) { lab::rec(6u, obj, one, blk[0], blk[1], blk[2], blk[3], blk[4]); return Tsx_step(); }
uint32_t __fastcall Tsx_Mt3(void* self, void*) { lab::rec(0x1003u, self); return lab::ret32(); }
} // namespace

LAB_TEST(0x00412460, 196, FUN_00412460) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00412460;
    Tsx_a1vt.set(3, (void*)&Tsx_M3);
    Tsx_svt.set(11, (void*)&Tsx_M11);
    Tsx_svt.set(13, (void*)&Tsx_M13);
    Tsx_svt.set(6, (void*)&Tsx_M6);
    Tsx_tvt.set(3, (void*)&Tsx_Mt3);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(Tsx_self, sizeof Tsx_self);
    sc.add(Tsx_a1, sizeof Tsx_a1);
    sc.add(Tsx_stream, sizeof Tsx_stream);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, Tsx_self, sizeof Tsx_self);
        lab::fill(c.rng, Tsx_a1, sizeof Tsx_a1);
        lab::fill(c.rng, Tsx_stream, sizeof Tsx_stream);
        sys.fill(c.rng);
        lab::putp(Tsx_a1, 0, Tsx_a1vt.slot);
        lab::putp(Tsx_stream, 0, Tsx_svt.slot);
        lab::putp(Tsx_self, 0, Tsx_tvt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(Tsx_self, Tsx_a1); }, [&] { return h2::impl::FUN_00412460(Tsx_self, nullptr, Tsx_a1); });
    }
}

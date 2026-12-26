// Differential test: ZConditionList_vf147 (0x0046E7D0) against the original code (RET 0xC; SEH frame + a 0xD0-byte frame in the original). Every direct callee is mocked:
//   0x00424330 GeomRefToPtr (3 sites; the FIRST call of a run is the "objC" lookup: null 1 time in 8) -> one of four mock objects or null; 0x00424310 -> random EAX;
//   0x005AE590 container ctor (records the container address g_C), 0x005AE270 begin (fills the 12-byte iterator I, records g_I), 0x005AE2D0 next (sets I[0] to 0 now and then, returns a record
//   pointer), 0x005AE5C0 dtor. Pointers into the original's stack frame (V, C, I) differ between the two runs, so the mocks log "is this the recorded pointer" and the contents BY VALUE.
//   Virtual slots: objects: 34 (out vec3, logs its entry contents and fills it); this: 162 (3 args), 163 (0 args), 164 (6 args, AL tested), 165 (7 args).
// Global fixture: g_pSysInterface (sysif.h). The out pointer is a test block (written 0 by the function).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZConditionList_vf147.cpp"

namespace {
uint8_t* g_objs[4];
uint8_t* g_recs[3];
void* g_C = nullptr;
void* g_I = nullptr;
void* g_V = nullptr;

void* __fastcall M424330(void* self, void*, uint32_t ref) {
    const bool first = lab::g_env.log.empty();
    lab::rec(0x00424330u, self, ref);
    const uint32_t r = lab::ret32();
    if (first) return (r % 8 == 0) ? nullptr : g_objs[(r / 8) % 4];
    return (r % 6 == 0) ? nullptr : g_objs[(r / 6) % 4];
}
uint32_t __fastcall M424310(void* self, void*, uint32_t ref) {
    lab::rec(0x00424310u, self, ref);
    return lab::ret32();
}
void __fastcall M5AE590(void* self, void*) {
    g_C = self;
    lab::rec(0x005AE590u, nullptr);
}
void __fastcall M5AE270(void* self, void*, uint32_t* I) {
    g_I = I;
    lab::rec(0x005AE270u, nullptr, (uint32_t)(self == g_C));
    I[0] = lab::ret32();
    I[1] = lab::ret32();
    I[2] = lab::ret32();
}
void* __fastcall M5AE2D0(void* self, void*, uint32_t* I) {
    lab::rec(0x005AE2D0u, nullptr, (uint32_t)(self == g_C), (uint32_t)(I == g_I), I[0], I[1], I[2]);
    const uint32_t r = lab::ret32();
    I[0] = (r % 4 == 0) ? 0u : (lab::ret32() | 1u);
    return g_recs[(r / 4) % 3];
}
void __fastcall M5AE5C0(void* self, void*) { lab::rec(0x005AE5C0u, nullptr, (uint32_t)(self == g_C)); }

uint32_t __fastcall M34(void* self, void*, uint32_t* out) {
    g_V = out;
    lab::rec(34, self, out[0], out[1], out[2]);
    out[0] = lab::ret32(); out[1] = lab::ret32(); out[2] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M162(void* self, void*, uint32_t* C, uint32_t b, uint32_t* V) {
    lab::rec(162, self, (uint32_t)(C == g_C), b, (uint32_t)(V == g_V), V[0], V[1], V[2]);
    return lab::ret32();
}
uint32_t __fastcall M164(void* self, void*, uint32_t* V, uint32_t objB, uint32_t esi, uint32_t best, uint32_t cur, uint32_t p) {
    lab::rec(164, self, (uint32_t)(V == g_V), V[0], V[1], V[2], objB, esi, best, cur, p);
    return (lab::ret32() & 0xFFFFFF00u) | lab::retBool();
}
uint32_t __fastcall M165(void* self, void*, uint32_t* out, uint32_t b, uint32_t objB, uint32_t* C, uint32_t* V, uint32_t esi, uint32_t best) {
    lab::rec(165, self, out, b, objB, (uint32_t)(C == g_C), (uint32_t)(V == g_V), V[0], V[1], V[2], esi, best);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0046E7D0, 469, ZConditionList_vf147) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t*, uint32_t, uint32_t);
    const Fn original = (Fn)0x0046E7D0;
    lab::MockVT tvt, ovt;
    tvt.set(162, (void*)&M162);
    tvt.set(163, (void*)&lab::MockU32<163>::fn);
    tvt.set(164, (void*)&M164);
    tvt.set(165, (void*)&M165);
    ovt.set(34, (void*)&M34);
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x00424310, (void*)&M424310);
    cm.mock(0x005AE590, (void*)&M5AE590);
    cm.mock(0x005AE270, (void*)&M5AE270);
    cm.mock(0x005AE2D0, (void*)&M5AE2D0);
    cm.mock(0x005AE5C0, (void*)&M5AE5C0);
    cm.sites({0x0046E803, 0x0046E864, 0x0046E8C7, 0x0046E96E, 0x0046E871, 0x0046E89B, 0x0046E8A9, 0x0046E909, 0x0046E929, 0x0046E984});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t outv[0x10];
    alignas(16) uint8_t objs[4][0x10];
    alignas(16) uint8_t recs[3][0x10];
    for (int k = 0; k < 4; ++k) g_objs[k] = objs[k];
    for (int k = 0; k < 3; ++k) g_recs[k] = recs[k];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(outv, sizeof outv);
    for (auto& o : objs) sc.add(o, sizeof o);
    for (auto& r : recs) sc.add(r, sizeof r);
    sys.declare(sc);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, outv, sizeof outv);
        for (auto& o : objs) { lab::fill(c.rng, o, sizeof o); lab::putp(o, 0, ovt.slot); }
        for (auto& r : recs) lab::fill(c.rng, r, sizeof r);
        sys.fill(c.rng);
        lab::putp(self, 0, tvt.slot);
        const uint32_t a = c.rng.u32(), b = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, (uint32_t*)outv, a, b); }, [&] { return h2::impl::ZConditionList_vf147(self, nullptr, (uint32_t*)outv, a, b); });
    }
}

// Differential test: ZActionArbiter_vf085 (0x00461570) against the original code.
// Direct calls mocked (callmock.h): 0x00461830 / 0x00461850 (no args), 0x005B24A0 (1 arg), 0x00424330 (GeomRefToPtr, 1 arg; returns the geometry mock or null),
// 0x004625C0 (naked: EAX at entry may come back with only AL replaced), 0x00441320 (6 args, logs the matrix/position BYTES), the ZString ctor/assign/dtor (write and hash the
// 0x80-byte local), 0x004029D0 (cdecl, naked: may return its entry EAX). Virtual: this vf9 / vf71 / vf140, the list at [0x18] vf18 / vf20 (12-byte iterator), the geometry vf33
// (writes the whole 36-byte matrix and 12-byte position). Stack addresses are logged as a marker + a hash of the bytes behind them (the frames of the two runs differ).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZActionArbiter_vf085.cpp"

namespace {
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
void logObj(const void* p, size_t n) {
    if (!onStack(p)) { lab::g_env.log.push_back(lab::u32Of(p)); return; }
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    lab::g_env.log.push_back(0x57AC0000u);
    lab::g_env.log.push_back(h);
}
void fillObj(void* p, size_t n) { for (size_t k = 0; k + 4 <= n; k += 4) lab::put32(p, k, lab::ret32()); }

uint32_t g_eq = 0;          // a value equal to this+0x109 (vf20 returns it sometimes)
int g_nIt = 0;              // number of vf20 calls that report another element

uint32_t __fastcall M5B2980(void* self, void*, uint32_t arg) {
    lab::rec(0x005B2980, nullptr, arg);
    logObj(self, 0);
    fillObj(self, 0x80);
    return lab::ret32();
}
uint32_t __fastcall M5B2B60(void* self, void*, void* src) {
    lab::rec(0x005B2B60, self);
    logObj(src, 0x80);
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* self, void*) {
    lab::rec(0x005B28D0, nullptr);
    logObj(self, 0x80);
    return lab::ret32();
}
uint32_t __fastcall M441320(void* self, void*, void* m, void* v, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    lab::rec(0x00441320, self, a, b, c, d);
    logObj(m, 36);
    logObj(v, 12);
    return lab::ret32();
}
uint32_t __fastcall M18(void* self, void*, void* it) {
    lab::rec(18, self);
    logObj(it, 0);
    fillObj(it, 12);
    return lab::ret32();
}
uint32_t __fastcall M20(void* self, void*, void* it) {
    lab::rec(20, self);
    logObj(it, 12);
    lab::put32(it, 0, g_nIt > 0 ? (lab::ret32() | 1u) : 0u);
    if (g_nIt > 0) --g_nIt;
    lab::put32(it, 4, lab::ret32());
    lab::put32(it, 8, lab::ret32());
    return (lab::ret32() & 3) == 0 ? g_eq : lab::ret32();
}
uint32_t __fastcall M71(void* self, void*, uint32_t item, uint32_t w, void* pair) {
    lab::rec(71, self, item, w);
    logObj(pair, 8);
    lab::put32(pair, 0, lab::ret32());          // the callee may change the pair: the original sets pair[0] only once
    lab::put32(pair, 4, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M33(void* self, void*, void* m, void* v) {
    lab::rec(33, self);
    logObj(m, 0);
    logObj(v, 0);
    fillObj(m, 36);
    fillObj(v, 12);
    return lab::ret32();
}
uint32_t __cdecl H4625C0(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(0x004625C0, ecxv, a);
    const uint32_t r = lab::ret32();
    const uint32_t al = (r >> 8) & 1;
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | al;            // null path: only AL written
    return (lab::ret32() & 0xFFFFFF00u) | al;
}
__declspec(naked) void M4625C0() {                          // RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H4625C0
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H4029D0(uint32_t eaxIn, uint32_t a) {
    lab::rec(0x004029D0, nullptr, a);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void M4029D0() {                          // cdecl, plain RET
    __asm {
        push dword ptr [esp + 4]
        push eax
        call H4029D0
        add  esp, 8
        ret
    }
}

alignas(16) uint8_t g_self[0x1C0];
alignas(16) uint8_t g_list[0x40];
alignas(16) uint8_t g_geom[0x40];
lab::SysIf g_sys;
} // namespace

LAB_TEST(0x00461570, 702, ZActionArbiter_vf085) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00461570;
    lab::CallMocks cm;
    cm.mock(0x00461830, (void*)&lab::MockU32<0x00461830>::fn);
    cm.mock(0x00461850, (void*)&lab::MockU32<0x00461850>::fn);
    cm.mock(0x005B24A0, (void*)&lab::MockU32<0x005B24A0, uint32_t>::fn);
    cm.mock(0x00424330, (void*)&lab::MockPtr<0x00424330, uint32_t>::fn);
    cm.mock(0x004625C0, (void*)&M4625C0);
    cm.mock(0x00441320, (void*)&M441320);
    cm.mock(0x005B2980, (void*)&M5B2980);
    cm.mock(0x005B2B60, (void*)&M5B2B60);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.sites({0x00461590, 0x00461597, 0x004615CC, 0x00461601, 0x00461619, 0x00461621, 0x004616C2, 0x00461704, 0x00461718, 0x0046172F,
              0x00461746, 0x00461764, 0x0046177B, 0x00461808});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt, lvt, gvt;
    vt.set(9, (void*)&lab::MockU32<9>::fn);
    vt.set(71, (void*)&M71);
    vt.set(140, (void*)&lab::MockU32<140, uint32_t>::fn);
    lvt.set(18, (void*)&M18);
    lvt.set(20, (void*)&M20);
    gvt.set(33, (void*)&M33);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_list, sizeof g_list);
    sc.add(g_geom, sizeof g_geom);
    g_sys.declare(sc);
    lab::g_retPtrs = {g_geom, g_geom, g_geom, nullptr};
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_list, sizeof g_list);
        lab::fill(c.rng, g_geom, sizeof g_geom);
        g_sys.fill(c.rng);
        lab::putp(g_self, 0, vt.slot);
        lab::putp(g_list, 0, lvt.slot);
        lab::putp(g_geom, 0, gvt.slot);
        const uint32_t x = c.rng.u32();
        const int32_t now = (int32_t)(c.rng.u32() & 0x3FFFFFFF) + 0x10000;
        lab::put32(g_sys.blk, 0x38, (uint32_t)now);
        // byte flag + elapsed time boundary (0x2800)
        g_self[0xEC] = (x & 1) ? 0 : (uint8_t)(c.rng.u32() | 1);
        {
            const uint32_t d = c.rng.u32() % 4;
            const int32_t el = d == 0 ? 0x2800 : d == 1 ? 0x2801 : d == 2 ? (int32_t)c.rng.u32() : 0x27FF;
            lab::put32(g_self, 0xE8, (uint32_t)(now - el));
        }
        // start timer [0x101] and end timer [0x10D]: <=0, in (0, now), >= now
        auto timer = [&](uint32_t sel) -> uint32_t {
            switch (sel % 6) {
            case 0: return 0;
            case 1: return (uint32_t)now;
            case 2: return (uint32_t)(now - 1);
            case 3: return 1u + c.rng.below((uint32_t)now - 1);
            case 4: return c.rng.u32() | 0x80000000u;
            default: return c.rng.u32();
            }
        };
        lab::put32(g_self, 0x101, timer(x >> 1));
        lab::put32(g_self, 0x10D, timer(x >> 4));
        if ((x >> 7) & 1) lab::put32(g_self, 0x18, 0); else lab::putp(g_self, 0x18, g_list);
        if (((x >> 8) & 3) == 0) lab::put32(g_self, 0xFD, 0);
        if (((x >> 10) & 3) == 0) lab::put32(g_self, 0x111, 0);
        g_eq = lab::get32(g_self, 0x109);
        const int nIt = (int)((x >> 12) % 5);
        lab::Both(c, sc, c.rng.u32(), [&] { g_nIt = nIt; return original(g_self); }, [&] { g_nIt = nIt; return h2::impl::ZActionArbiter_vf085(g_self, nullptr); });
    }
    lab::g_retPtrs.clear();
}

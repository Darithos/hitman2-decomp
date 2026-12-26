// Differential test: ZCAMERA_vf159 (0x00435600) against the original code. x87 (FLD/FADD/FSTP of floats, incl. NaN patterns), a 0x70-byte stack record handed to a virtual call,
// a stack address in EAX on the miss path. Global fixture: g_pSysInterface (0x006A8C64) -> lab::SysIf; the "world" object is stored at engine+0xAD8 (own block with a mock vtable).
//  * self vtable: slots 34 / 35 (one stack argument = pointer to a vec3 on the function's STACK): the mock logs the three floats by VALUE and may overwrite them (the miss path
//    adds the post-call values);
//  * world vtable slot 177 (6 stack args): logs (this, 0, a3, -1, 1, 1) and the DEFINED fields of the record by value (V1, V2, +0x34 = 1.0f set by 0x005C5CC0, +0x44, flag byte +0x6C), then
//    writes the hit vector (+0x28/+0x2C/+0x30: special float patterns incl. NaNs), the hit ref (+0x44) and sometimes overwrites V1/V2; returns AL = 0/1 with random upper bits;
//  * 0x00424320 (GeomRefToBasePtr, __thiscall 1 arg) is mocked (zero about half of the time); 0x005C5CC0 runs for real (pure stores into the record).
// EAX: the hit path returns (out & 0xFFFFFF00) | 1; the miss path returns the ADDRESS of a stack local with the low byte cleared. Both sides are entered through a thunk that
// records the entry ESP; on the miss path (AL == 0) the test compares (EAX - ((entryESP - 0x64) & 0xFFFFFF00)), which must be 0 for the original and for ours; elsewhere EAX itself.
// Run at FNLAB_PC=24, 53 and 64.
#include <malloc.h>
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZCAMERA_vf159.cpp"

namespace {
struct EspThunk {
    uint8_t* code;
    volatile uint32_t saved = 0;
    explicit EspThunk(uintptr_t target) {
        code = static_cast<uint8_t*>(VirtualAlloc(nullptr, 16, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
        code[0] = 0x89; code[1] = 0x25;                                                 // mov [imm32], esp
        *reinterpret_cast<uint32_t*>(code + 2) = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(&saved));
        code[6] = 0xE9;                                                                 // jmp target
        *reinterpret_cast<int32_t*>(code + 7) = static_cast<int32_t>(target - (reinterpret_cast<uintptr_t>(code) + 11));
    }
    ~EspThunk() { VirtualFree(code, 0, MEM_RELEASE); }
    EspThunk(const EspThunk&) = delete;
    EspThunk& operator=(const EspThunk&) = delete;
};

// run f with a stack frame of 4 * N bytes more: the entry ESP of the function under test then has every 4-byte alignment (the AL=0 mask of the stack address is exercised)
template <int N, class F> __declspec(noinline) uint32_t padTo(F& f) { volatile uint32_t pad[N]; pad[0] = 1; const uint32_t r = f(); pad[N - 1] = 2; return r; }
template <class F> uint32_t padSel(uint32_t s, F f) {
    switch (s & 3) { case 0: return padTo<1>(f); case 1: return padTo<2>(f); case 2: return padTo<3>(f); default: return padTo<4>(f); }
}

uint32_t pickF(lab::Rng& r) { return lab::specialF32(r); }

uint32_t __fastcall VecSlot(void* self, void*, uint32_t slot, uint8_t* v) {
    lab::rec(slot, self);
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(lab::get32(v, k * 4));        // by value: the vector lives on the stack
    const uint32_t r = lab::ret32();
    if (r & 1) for (int k = 0; k < 3; ++k) lab::put32(v, k * 4, pickF(lab::g_env.ret));
    return lab::ret32();
}
uint32_t __fastcall M34(void* self, void*, uint8_t* v) { return VecSlot(self, nullptr, 34, v); }
uint32_t __fastcall M35(void* self, void*, uint8_t* v) { return VecSlot(self, nullptr, 35, v); }

uint32_t __fastcall M177(void* self, void*, uint8_t* a, uint32_t b, uint32_t cc, uint32_t d, uint32_t e, uint32_t f) {
    lab::rec(177, self, b, cc, d, e, f);
    for (int k = 0; k < 6; ++k) lab::g_env.log.push_back(lab::get32(a, k * 4));            // V1, V2
    lab::g_env.log.push_back(lab::get32(a, 0x34));
    lab::g_env.log.push_back(lab::get32(a, 0x44));
    lab::g_env.log.push_back(a[0x6C]);
    lab::put32(a, 0x28, pickF(lab::g_env.ret));
    lab::put32(a, 0x2C, pickF(lab::g_env.ret));
    lab::put32(a, 0x30, pickF(lab::g_env.ret));
    lab::put32(a, 0x44, lab::ret32());
    const uint32_t r = lab::ret32();
    if (r & 1) for (int k = 0; k < 6; ++k) lab::put32(a, k * 4, pickF(lab::g_env.ret));
    const uint32_t q = lab::ret32();
    return (q & 0xFFFFFF00u) | ((q & 6) ? 1u : 0u);
}
} // namespace

LAB_TEST(0x00435600, 296, ZCAMERA_vf159) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t, uint32_t);
    typedef uint32_t(__fastcall * FnMine)(void*, void*, void*, uint32_t, uint32_t, uint32_t);
    EspThunk origTh(0x00435600);
    EspThunk mineTh(reinterpret_cast<uintptr_t>(&h2::impl::ZCAMERA_vf159));
    const Fn original = reinterpret_cast<Fn>(origTh.code);
    const FnMine mine = reinterpret_cast<FnMine>(mineTh.code);
    lab::MockVT selfVt, worldVt;
    selfVt.set(34, (void*)&M34);
    selfVt.set(35, (void*)&M35);
    worldVt.set(177, (void*)&M177);
    lab::CallMocks cm;
    cm.mock(0x00424320, (void*)&lab::MockZ<0x00424320, uint32_t>::fn);
    cm.sites({0x004356AC});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x80];
    alignas(16) uint8_t out[0x20];
    alignas(16) uint8_t world[0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(out, sizeof out);
    sc.add(world, sizeof world);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, out, sizeof out);
        lab::fill(c.rng, world, sizeof world);
        sys.fill(c.rng);
        lab::putp(self, 0, selfVt.slot);
        lab::putp(world, 0, worldVt.slot);
        lab::putp(sys.engine, 0xAD8, world);
        lab::put32(self, 0x60, pickF(c.rng));
        lab::put32(self, 0x64, pickF(c.rng));
        const uint32_t unused = c.rng.u32();
        const uint32_t a3 = c.rng.u32();
        const uint32_t a4 = pickF(c.rng);
        const uint32_t padN = c.rng.u32();                                              // vary the stack depth so the low byte of the entry ESP varies
        lab::Both(c, sc, c.rng.u32(),
                  [&] { volatile uint8_t* pd = static_cast<volatile uint8_t*>(_alloca(((padN >> 4) & 15u) * 16u + 16u)); pd[0] = 1; return padSel(padN, [&] { const uint32_t r = original(self, out, unused, a3, a4); return (r & 0xFF) == 0 ? r - ((origTh.saved - 0x64u) & 0xFFFFFF00u) : r; }); },
                  [&] { volatile uint8_t* pd = static_cast<volatile uint8_t*>(_alloca(((padN >> 4) & 15u) * 16u + 16u)); pd[0] = 1; return padSel(padN, [&] { const uint32_t r = mine(self, nullptr, out, unused, a3, a4); return (r & 0xFF) == 0 ? r - ((mineTh.saved - 0x64u) & 0xFFFFFF00u) : r; }); });
        if (i < 12) printf("DBG saved o=%08X m=%08X\n", (unsigned)origTh.saved, (unsigned)mineTh.saved);
    }
}

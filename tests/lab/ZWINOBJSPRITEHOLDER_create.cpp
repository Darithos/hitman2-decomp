// Differential test: ZWINOBJSPRITEHOLDER_create (0x004BBBF0) against the original code (a hybrid call: ECX and EDX are inputs, two stack args, RET 8: the original is called as a __fastcall).
// Globals: g_pSysInterface (0x006A8C64) driven between two sysif fixtures (the mocks re-point the global and [g+0x98]: the original re-reads both before every call) and the assert handler pointer
// 0x006A8C88 (null: the INT3 is caught by a vectored handler that resumes the program and logs it, for the original AND for our helper; or a logging naked mock).
// Mocked: 0x0043EE60 / 0x0043EE00 (__cdecl allocators: a block or 0), 0x00444DA0 (base ctor: overwrites the whole new object with scripted bytes, so the order against the vtable store is checked),
// 0x00422270 (returns one of two X objects), slot 34 of X (name, &slot: writes the out dword; the original's `slot` is its own stack slot, compared by value), 0x00424330 (0, the new object, or another
// block: the assert path), 0x00424310, slot 24 of X (3 args, through the vtable read BEFORE the 0x424310 call: that mock swaps X's vtable pointer, so a re-read fails), 0x004DFA10 (__cdecl: 0 or a value),
// 0x005AE590 (the list constructor; its result is stored at +0x18).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINOBJSPRITEHOLDER_create.cpp"

namespace {
alignas(16) uint8_t g_N[3][0x40], g_X[2][0x40];
lab::MockVT g_vtX, g_vtX2;
lab::SysIf* g_sysA = nullptr;
lab::SysIf* g_sysB = nullptr;
lab::Scene* g_sc = nullptr;
uint32_t g_esi = 0;

uint32_t B(const void* p) { return (uint32_t)(uintptr_t)p; }
LONG CALLBACK BpVeh(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    lab::rec(0xCCCCCCCCu, nullptr);
    if (e->ContextRecord->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) e->ContextRecord->Eip += 1;
    return EXCEPTION_CONTINUE_EXECUTION;
}
void Perturb() {
    const uint32_t k = lab::ret32();
    if (k & 1) g_sc->setG<uint32_t>(0x006A8C64, B((k & 2) ? g_sysB->blk : g_sysA->blk));
    if (k & 4) { lab::putp(g_sysA->blk, 0x98, (k & 8) ? g_sysB->engine : g_sysA->engine); lab::putp(g_sysB->blk, 0x98, (k & 0x10) ? g_sysA->engine : g_sysB->engine); }
    if (k & 0x20) lab::putp(g_X[(k >> 6) & 1], 0, (k & 0x80) ? g_vtX2.slot : g_vtX.slot);
}
template <unsigned S, class... A> struct MP {
    static uint32_t __fastcall fn(void* self, void*, A... a) { lab::rec(S, self, a...); const uint32_t r = lab::ret32(); Perturb(); return r; }
};
uint32_t __cdecl M43EE60(uint32_t size, uint32_t a4) {
    lab::rec(0x0043EE60, nullptr, size, a4);
    const uint32_t r = lab::ret32();
    Perturb();
    g_esi = (r & 3) == 0 ? 0u : B(g_N[(r >> 4) % 3]);
    return g_esi;
}
uint32_t __cdecl M43EE00(uint32_t size) {
    lab::rec(0x0043EE00, nullptr, size);
    const uint32_t r = lab::ret32();
    Perturb();
    g_esi = (r & 3) == 0 ? 0u : B(g_N[(r >> 4) % 3]);
    return g_esi;
}
uint32_t __fastcall M444DA0(void* self, void*, uint32_t a3, uint32_t c1, uint32_t c2) {
    lab::rec(0x00444DA0, self, a3, c1, c2);
    uint8_t* p = (uint8_t*)self;
    for (int i = 0; i < 0x40; i += 4) lab::put32(p, i, 0xD7D7D7D7u + (uint32_t)i * 0x01010101u);
    lab::put32(p, 0x18, lab::ret32());
    Perturb();
    return lab::ret32();
}
uint32_t __fastcall M422270(void* eo, void*) {
    lab::rec(0x00422270, eo);
    const uint32_t r = lab::ret32();
    Perturb();
    return B(g_X[r & 1]);
}
uint32_t __fastcall Slot34(void* self, void*, uint32_t name, uint32_t* slot) {
    lab::rec(34, self, name);
    slot[0] = lab::ret32();
    Perturb();
    return lab::ret32();
}
uint32_t __fastcall M424330(void* eo, void*, uint32_t id) {
    lab::rec(0x00424330, eo, id);
    const uint32_t r = lab::ret32();
    Perturb();
    if ((r & 3) == 0) return 0u;
    if ((r & 3) == 1) return g_esi;
    return B(g_N[(r >> 4) % 3]);
}
uint32_t __fastcall Slot24(void* self, void*, uint32_t name, uint32_t id, uint32_t four) {
    lab::rec(24, self, name, id, four);
    return lab::ret32();
}
uint32_t __fastcall Slot24b(void* self, void*, uint32_t name, uint32_t id, uint32_t four) {
    lab::rec(1024, self, name, id, four);
    return lab::ret32();
}
uint32_t __cdecl M4DFA10(uint32_t size) {
    lab::rec(0x004DFA10, nullptr, size);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : (lab::ret32() | 1u);
}
uint32_t __cdecl HHandler() {
    lab::rec(0x00006A88u, nullptr);
    return lab::ret32();
}
__declspec(naked) void HandlerMock() {
    __asm {
        call HHandler
        ret
    }
}
} // namespace

LAB_TEST(0x004BBBF0, 607, ZWINOBJSPRITEHOLDER_create) {
    typedef uint32_t(__fastcall * Fn)(uint32_t, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x004BBBF0;
    void* const veh = AddVectoredExceptionHandler(1, BpVeh);
    lab::SysIf sysA, sysB;
    g_sysA = &sysA; g_sysB = &sysB;
    g_vtX.set(34, (void*)&Slot34);   g_vtX.set(24, (void*)&Slot24);
    g_vtX2.set(34, (void*)&Slot34);  g_vtX2.set(24, (void*)&Slot24b);
    lab::CallMocks cm;
    cm.mock(0x0043EE60, (void*)&M43EE60);
    cm.mock(0x0043EE00, (void*)&M43EE00);
    cm.mock(0x00444DA0, (void*)&M444DA0);
    cm.mock(0x00422270, (void*)&M422270);
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x00424310, (void*)&MP<0x00424310, uint32_t>::fn);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x005AE590, (void*)&MP<0x005AE590>::fn);
    cm.sites({0x004BBC1E, 0x004BBC45, 0x004BBC61, 0x004BBC92, 0x004BBCB9, 0x004BBCD1, 0x004BBCE6, 0x004BBD01,
              0x004BBD21, 0x004BBD48, 0x004BBD64, 0x004BBD95, 0x004BBDBC, 0x004BBDD4, 0x004BBDE9, 0x004BBE00});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    g_sc = &sc;
    for (auto& n : g_N) sc.add(n, sizeof n);
    for (auto& x : g_X) sc.add(x, sizeof x);
    sc.add(sysB.blk, sizeof sysB.blk);
    sc.add(sysB.engine, sizeof sysB.engine);
    sc.global(0x006A8C88);
    sysA.declare(sc);
    for (int i = 0; i < 12000; ++i) {
        for (auto& n : g_N) lab::fill(c.rng, n, sizeof n);
        for (auto& x : g_X) lab::fill(c.rng, x, sizeof x);
        sysA.fill(c.rng);
        sysB.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        sc.setG<uint32_t>(0x006A8C88, c.rng.below(3) == 0 ? 0u : B((void*)&HandlerMock));
        sc.setG<uint32_t>(0x006A8C64, B(sysA.blk));
        for (auto& x : g_X) lab::putp(x, 0, g_vtX.slot);
        const uint32_t c1 = c.rng.u32(), c2 = c.rng.u32(), a3 = c.rng.u32();
        const uint32_t a4 = c.rng.below(3) == 0 ? 0u : (c.rng.u32() | 1u);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(c1, c2, a3, a4); }, [&] { return h2::impl::ZWINOBJSPRITEHOLDER_create(c1, c2, a3, a4); });
    }
    RemoveVectoredExceptionHandler(veh);
}

// Differential test: ZScrollArea_vf216 (0x004C2310) against the original code. Calls mocked (tests/lab/callmock.h + vtable mocks):
//   this vtable: slot 170 (`call [eax+0x2A8]`, no args) -> MockPtr, always the window block X; slot 211 (`call [edx+0x34C]`, no args, its result is the function's EAX) -> MockU32, random full EAX
//   X vtable: slot 205 (0x334: 0x80000, ref, this) and slot 204 (0x330: 0x80000, ref, this, 0x41200000, 1) -> MockU32;  newObj vtable: slot 179 (0x2CC, one arg) -> MockU32
//   0x00424310  GeomPtrToRef, __thiscall(helper, value), RET 4: logs the helper (= [g_pSysInterface+0x98]) and the value. A side effect of this mock, scripted per case (the same
//               for both runs, counter reset in the lambdas): (a) at the k-th call it RE-POINTS g_pSysInterface at a second fixture (k = none/0/1/2), so every single global read of the
//               original must be a real read; (b) it swaps the vtable pointers of X and newObj for tables of OTHER mocks (different slot ids), so a vtable that the original read
//               before the call but the version reads after it shows in the log.
//   0x004BE970  NOT mocked (real code: `*ecx = [esp+4]`, writes the 4-byte stack slot); it runs for both sides.
// The four paths (this+0xA4 zero / not, newObj null / not) cycle with the iteration. The pointer global is re-declared (Scene::globalPtr) every case; Scene::restore puts it back
// between the two runs. EAX is compared in all 32 bits.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZScrollArea_vf216.cpp"

namespace {
uint8_t* g_alt = nullptr;
uint8_t* g_x = nullptr;
uint8_t* g_obj = nullptr;
void* g_altvt = nullptr;
int g_flipAt = -1, g_n = 0;
bool g_swap = false;
uint32_t __fastcall M424310(void* self, void*, uint32_t v) {
    lab::rec(0x00424310, self, v);
    const uint32_t r = lab::ret32();
    if (g_n == g_flipAt) h2::gset<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)g_alt);
    if (g_swap) { lab::putp(g_x, 0, g_altvt); lab::putp(g_obj, 0, g_altvt); }
    ++g_n;
    return r;
}
} // namespace

LAB_TEST(0x004C2310, 200, ZScrollArea_vf216) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004C2310;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x00424310, (void*)&M424310);
    cm.sites({0x004C233F, 0x004C2376, 0x004C23AD});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x120];
    alignas(16) uint8_t x[0x40];
    alignas(16) uint8_t obj[0x40];
    lab::MockVT vtS, vtX, vtO, vtAlt;
    vtS.set(170, (void*)&lab::MockPtr<170>::fn);
    vtS.set(211, (void*)&lab::MockU32<211>::fn);
    vtX.set(205, (void*)&lab::MockU32<205, U, U, U>::fn);
    vtX.set(204, (void*)&lab::MockU32<204, U, U, U, U, U>::fn);
    vtO.set(179, (void*)&lab::MockU32<179, U>::fn);
    vtAlt.set(205, (void*)&lab::MockU32<1205, U, U, U>::fn);
    vtAlt.set(204, (void*)&lab::MockU32<1204, U, U, U, U, U>::fn);
    vtAlt.set(179, (void*)&lab::MockU32<1179, U>::fn);
    lab::g_retPtrs = {x};
    lab::SysIf sys, sys2;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(x, sizeof x);
    sc.add(obj, sizeof obj);
    sys.declare(sc);
    sc.add(sys2.blk, sizeof sys2.blk);
    sc.add(sys2.engine, sizeof sys2.engine);
    g_alt = sys2.blk; g_x = x; g_obj = obj; g_altvt = vtAlt.slot;
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, x, sizeof x);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(self, 0, vtS.slot);
        lab::putp(x, 0, vtX.slot);
        lab::putp(obj, 0, vtO.slot);
        sys.fill(c.rng);
        sys2.fill(c.rng);
        sc.globalPtr(0x006A8C64, sys.blk, 0);
        if (i & 1) lab::put32(self, 0xA4, 0);                         // no current scrollbar
        else if (lab::get32(self, 0xA4) == 0) lab::put32(self, 0xA4, 0x1000u + c.rng.u32());
        void* const newObj = (i & 2) ? nullptr : (void*)obj;
        g_flipAt = (int)((i >> 2) % 4) - 1;
        g_swap = ((i >> 4) & 1) != 0;
        lab::Both(c, sc, c.rng.u32(), [&] { g_n = 0; return original(self, newObj); }, [&] { g_n = 0; return h2::impl::ZScrollArea_vf216(self, nullptr, newObj); });
    }
    g_flipAt = -1; g_swap = false;
    lab::g_retPtrs.clear();
}

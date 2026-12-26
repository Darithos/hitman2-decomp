// Differential test: ZItemTemplate_vf184 (0x004731A0) against the original code. Everything the function calls is mocked:
//  * the list object at this+0x70 (mock vtable): slot 18, slot 21 (1 stack arg = the 12-byte iterator on the function's stack) and slot 17 (1 arg, remove). The iterator is on the STACK, so the mocks
//    log a hash of its 12 bytes (not the address) and rewrite all 12 bytes. Slot 21 hands out items (8-byte blocks, +4 = geometry reference) for a scripted number of calls and then 0;
//  * 0x00424330 (GeomRefToPtr, call site 0x004731E4): returns one of two geometry blocks (each with a vtable) or 0; ECX (the engine [g_pSysInterface]+0x98) and the reference are logged;
//  * geometry slot 58 (1 arg, the ADDRESS of the pattern global 0x006872A4, which is logged): returns one of two child objects or 0 (and rewrites the current entry's +4 word: re-read check);
//  * child slot 36 (no stack arg): a NAKED pass-through that returns its ENTRY EAX unchanged half of the time (like 0x0043D0D0 -> 0x005BD5D0 can): the original's AL is then the low byte of r (EAX = r at
//    the call), which only matches if the thunk preloads EAX = r. Only AL is tested by the function, so the AL of the result is what drives the branch. Two child vtables, ECX/EAX/EDX logged;
//  * sink (a1): slot 1 (1 stack arg), logs the argument;
//  * g_pSysInterface fixture (sysif.h). EAX compared in full via lab::EaxThunk: the null-list path returns the random entry EAX (K = entryEax), every other path returns 0.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/items/ZItemTemplate_vf184.cpp"

namespace {
alignas(16) uint8_t selfBlk[2][0x100], listObj[2][0x20], items[4][8], geoms[2][0x20], kids[2][0x20], sinkObj[0x20];
int g_limit = 0, g_n = 0;
uint8_t* g_curItem = nullptr;

void logA(const void* p) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < 12; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    lab::g_env.log.push_back(0xA17E0000u);
    lab::g_env.log.push_back(h);
}
void fillA(void* p) { for (size_t k = 0; k < 12; k += 4) lab::put32(p, k, lab::ret32()); }

void __fastcall M18(void* self, void*, void* a) {
    lab::rec(18, self);
    fillA(a);
}
uint32_t __fastcall M21(void* self, void*, void* a) {
    lab::rec(21, self);
    logA(a);
    fillA(a);
    const uint32_t r = lab::ret32();
    if (g_n >= g_limit) return 0u;
    g_curItem = items[(g_n++ + (r & 3)) & 3];
    return lab::u32Of(g_curItem);
}
uint32_t __fastcall M17(void* self, void*, void* a) {
    lab::rec(17, self);
    logA(a);
    fillA(a);
    return lab::ret32();
}
uint32_t __fastcall M424330(void* self, void*, uint32_t ref) {
    lab::rec(0x00424330, self, ref);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : lab::u32Of(geoms[(r >> 2) & 1]);
}
uint32_t __fastcall M58(void* self, void*, void* pat) {
    lab::rec(58, self, pat);
    const uint32_t r = lab::ret32();
    if (g_curItem) lab::put32(g_curItem, 4, lab::ret32());
    return (r & 3) == 0 ? 0u : lab::u32Of(kids[(r >> 2) & 1]);
}
uint32_t __cdecl H36(void* self, uint32_t eaxIn, uint32_t edxIn) {
    lab::rec(36, self, eaxIn, edxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : ((lab::ret32() & 0xFFFFFF00u) | ((r >> 1) & 1));       // AL = 0/1 (junk above) or untouched
}
__declspec(naked) void Mock36() {
    __asm {
        push edx
        push eax
        push ecx
        call H36
        add  esp, 12
        ret
    }
}
} // namespace

LAB_TEST(0x004731A0, 164, ZItemTemplate_vf184) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    lab::EaxThunk th(0x004731A0);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.sites({0x004731E4});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT listVt, sinkVt, geomVt, kidA, kidB;
    listVt.set(18, (void*)&M18);
    listVt.set(21, (void*)&M21);
    listVt.set(17, (void*)&M17);
    sinkVt.set(1, (void*)&lab::MockU32<1001, uint32_t>::fn);
    geomVt.set(58, (void*)&M58);
    kidA.set(36, (void*)&Mock36);
    kidB.set(36, (void*)&Mock36);
    lab::SysIf sys;
    lab::Scene sc;
    for (auto& b : selfBlk) sc.add(b, sizeof b);
    for (auto& b : listObj) sc.add(b, sizeof b);
    for (auto& b : items) sc.add(b, sizeof b);
    for (auto& b : geoms) sc.add(b, sizeof b);
    for (auto& b : kids) sc.add(b, sizeof b);
    sc.add(sinkObj, sizeof sinkObj);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        for (auto& b : selfBlk) lab::fill(c.rng, b, sizeof b);
        for (auto& b : listObj) lab::fill(c.rng, b, sizeof b);
        for (auto& b : items) lab::fill(c.rng, b, sizeof b);
        for (auto& b : geoms) lab::fill(c.rng, b, sizeof b);
        for (auto& b : kids) lab::fill(c.rng, b, sizeof b);
        lab::fill(c.rng, sinkObj, sizeof sinkObj);
        sys.fill(c.rng);
        const int si = static_cast<int>(c.rng.u32() & 1);
        void* const self = selfBlk[si];
        const bool nullList = (c.rng.u32() % 9) == 0;
        lab::putp(self, 0x70, nullList ? nullptr : static_cast<void*>(listObj[si]));
        lab::putp(listObj[si], 0, listVt.slot);
        lab::putp(sinkObj, 0, sinkVt.slot);
        for (auto& g : geoms) lab::putp(g, 0, geomVt.slot);
        lab::putp(kids[0], 0, kidA.slot);
        lab::putp(kids[1], 0, kidB.slot);
        g_limit = static_cast<int>(c.rng.u32() % 6);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { g_n = 0; g_curItem = nullptr; return original(self, sinkObj); },
                  [&] { g_n = 0; g_curItem = nullptr; return h2::impl::ZItemTemplate_vf184(self, k, sinkObj); });
    }
}

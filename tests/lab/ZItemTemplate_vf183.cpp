// Differential test: ZItemTemplate_vf183 (0x00473090) against the original code. Everything the function calls is mocked:
//  * the list object at this+0x70 (a mock with its own vtable): slot 18 and slot 21 (1 stack arg = the 12-byte iterator on the function's stack) and slot 17 (1 arg, remove). The iterator is on the STACK,
//    so the mocks log a hash of its 12 bytes (not the address) and rewrite all 12 bytes: using a fresh iterator, or a different one, shows up in the log. Slot 21 hands out items (8-byte blocks:
//    +0 id, +4 geometry reference) for a scripted number of calls and then 0 (the loop's end);
//  * 0x00424330 (GeomRefToPtr, direct call site 0x004730E8): returns one of two geometry blocks (+4 = a name pointer or 0) or 0; ECX (the engine object [g_pSysInterface]+0x98) and the reference are logged;
//  * 0x005B2020 (__fastcall(ECX = string, EDX = pattern), plain RET, call site 0x00473114): logs both registers, returns 0 / non-zero, and REWRITES the current entry's +4 word (the original re-reads [e+4]
//    after this call, a reimplementation that kept the old value shows up in the sink.vf1 argument);
//  * the sink object (a1): slot 1 (1 stack arg);
//  * g_pSysInterface fixture (sysif.h). EAX is compared in full: the original is called through lab::EaxThunk with a random K; the null-list path returns K (entryEax), every other path returns 0.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "entry_eax.h"
#include "../../src/items/ZItemTemplate_vf183.cpp"

namespace {
alignas(16) uint8_t selfBlk[2][0x100], listObj[2][0x20], items[4][8], geoms[2][0x20], sinkObj[0x20];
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
uint32_t __fastcall M5B2020(void* ecx, uint32_t edx) {
    lab::rec(0x005B2020, ecx, edx);
    const uint32_t r = lab::ret32();
    if (g_curItem) lab::put32(g_curItem, 4, lab::ret32());
    return (r % 3 == 0) ? 0u : (r | 1u);
}
} // namespace

LAB_TEST(0x00473090, 182, ZItemTemplate_vf183) {
    typedef uint32_t(__thiscall * Fn)(void*, void*, uint32_t, uint32_t);
    lab::EaxThunk th(0x00473090);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x005B2020, (void*)&M5B2020);
    cm.sites({0x004730E8, 0x00473114});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT listVt, sinkVt;
    listVt.set(18, (void*)&M18);
    listVt.set(21, (void*)&M21);
    listVt.set(17, (void*)&M17);
    sinkVt.set(1, (void*)&lab::MockU32<1001, uint32_t>::fn);
    lab::SysIf sys;
    lab::Scene sc;
    for (auto& b : selfBlk) sc.add(b, sizeof b);
    for (auto& b : listObj) sc.add(b, sizeof b);
    for (auto& b : items) sc.add(b, sizeof b);
    for (auto& b : geoms) sc.add(b, sizeof b);
    sc.add(sinkObj, sizeof sinkObj);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        for (auto& b : selfBlk) lab::fill(c.rng, b, sizeof b);
        for (auto& b : listObj) lab::fill(c.rng, b, sizeof b);
        for (auto& b : items) lab::fill(c.rng, b, sizeof b);
        for (auto& b : geoms) lab::fill(c.rng, b, sizeof b);
        lab::fill(c.rng, sinkObj, sizeof sinkObj);
        sys.fill(c.rng);
        const int si = static_cast<int>(c.rng.u32() & 1);
        void* const self = selfBlk[si];
        const bool nullList = (c.rng.u32() % 9) == 0;
        lab::putp(self, 0x70, nullList ? nullptr : static_cast<void*>(listObj[si]));
        lab::putp(listObj[si], 0, listVt.slot);
        lab::putp(sinkObj, 0, sinkVt.slot);
        const uint32_t id = c.rng.u32();
        for (auto& it : items) if (c.rng.u32() % 3 != 0) lab::put32(it, 0, id);           // most entries match
        for (auto& g : geoms) if (c.rng.u32() % 3 == 0) lab::put32(g, 4, 0u);             // name pointer null -> the "" default
        const uint32_t name = (c.rng.u32() % 4 == 0) ? 0u : (c.rng.u32() | 0x10000u);    // pattern: null or any pointer
        g_limit = static_cast<int>(c.rng.u32() % 6);
        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { g_n = 0; g_curItem = nullptr; return original(self, sinkObj, id, name); },
                  [&] { g_n = 0; g_curItem = nullptr; return h2::impl::ZItemTemplate_vf183(self, k, sinkObj, id, reinterpret_cast<const char*>(static_cast<uintptr_t>(name))); });
    }
}

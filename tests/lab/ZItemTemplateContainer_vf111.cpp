// Differential test: ZItemTemplateContainer_vf111 (0x00478C00) against the original code. Everything the function calls is mocked:
//  * 0x00472C80 (ZItemTemplate_vf111, __thiscall RET 4, call site 0x00478C0C): logs ECX and the argument, random result (ignored by the function);
//  * other.slot 115 (1 stack arg, the type id 0x1007D9 is logged): result AL = 0/1 with random junk in bits 8..31 (the function tests only AL, returns the whole EAX when AL == 0);
//  * other's list (+0x7C, two list blocks with their own vtables so a missing re-read of [other+0x7C] shows in the log): slot 18 (fills the 12-byte iterator, ECX logged), slot 20 (logs a hash of the
//    iterator, rewrites all 12 bytes with it[0] = non-zero for a scripted number of calls and 0 afterwards, returns a random full EAX; it also re-points other+0x7C to the other list block);
//  * this's list (+0x7C, two list blocks): slot 1 (1 stack arg = the element returned by slot 20, ECX = the list), which re-points this+0x7C.
// The path where [other+0x7C] == 0 and the path where AL == 0 are driven explicitly. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemTemplateContainer_vf111.cpp"

namespace {
alignas(16) uint8_t selfBlk[0x100], otherBlk[0x100], listS[2][0x20], listO[2][0x20];
int g_limit = 0, g_n = 0;

void logA(const void* p) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < 12; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    lab::g_env.log.push_back(0xA17E0000u);
    lab::g_env.log.push_back(h);
}
void fillA(void* p) { for (size_t k = 0; k < 12; k += 4) lab::put32(p, k, lab::ret32()); }

uint32_t __fastcall M115(void* self, void*, uint32_t id) {
    lab::rec(115, self, id);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? (r & 0xFFFFFF00u) : ((r & 0xFFFFFF00u) | (1u + (r >> 8) % 255u));
}
uint32_t __fastcall M18(void* self, void*, void* a) {
    lab::rec(18, self);
    fillA(a);
    return lab::ret32();
}
uint32_t __fastcall M20(void* self, void*, void* a) {
    lab::rec(20, self);
    logA(a);
    fillA(a);
    lab::put32(a, 0, g_n < g_limit ? (lab::ret32() | 1u) : 0u);
    ++g_n;
    if (lab::ret32() & 1) lab::putp(otherBlk, 0x7C, listO[lab::ret32() & 1]);
    return lab::ret32();
}
uint32_t __fastcall M1(void* self, void*, uint32_t elem) {
    lab::rec(1, self, elem);
    if (lab::ret32() & 1) lab::putp(selfBlk, 0x7C, listS[lab::ret32() & 1]);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00478C00, 118, ZItemTemplateContainer_vf111) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00478C00;
    lab::CallMocks cm;
    cm.mock(0x00472C80, (void*)&lab::MockU32<0x00472C80, uint32_t>::fn);
    cm.sites({0x00478C0C});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT otherVt, lsVt, loVt;
    otherVt.set(115, (void*)&M115);
    loVt.set(18, (void*)&M18);
    loVt.set(20, (void*)&M20);
    lsVt.set(1, (void*)&M1);
    lab::Scene sc;
    sc.add(selfBlk, sizeof selfBlk);
    sc.add(otherBlk, sizeof otherBlk);
    for (auto& b : listS) sc.add(b, sizeof b);
    for (auto& b : listO) sc.add(b, sizeof b);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, selfBlk, sizeof selfBlk);
        lab::fill(c.rng, otherBlk, sizeof otherBlk);
        for (auto& b : listS) lab::fill(c.rng, b, sizeof b);
        for (auto& b : listO) lab::fill(c.rng, b, sizeof b);
        lab::putp(otherBlk, 0, otherVt.slot);
        for (auto& b : listS) lab::putp(b, 0, lsVt.slot);
        for (auto& b : listO) lab::putp(b, 0, loVt.slot);
        lab::putp(selfBlk, 0x7C, listS[c.rng.u32() & 1]);
        lab::putp(otherBlk, 0x7C, (c.rng.u32() % 6) == 0 ? nullptr : static_cast<void*>(listO[c.rng.u32() & 1]));
        g_limit = static_cast<int>(c.rng.u32() % 6);
        lab::Both(c, sc, c.rng.u32(), [&] { g_n = 0; return original(selfBlk, otherBlk); },
                  [&] { g_n = 0; return h2::impl::ZItemTemplateContainer_vf111(selfBlk, nullptr, otherBlk); });
    }
}

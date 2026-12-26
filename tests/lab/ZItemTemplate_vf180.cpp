// Differential test: ZItemTemplate_vf180 (0x00472DB0) against the original code. Everything the function calls is mocked:
//  * 0x005B2900 / 0x005B28D0 (the local string object's ctor / dtor, __thiscall no args, sites 0x00472DD4 / 0x00472E7C): each WRITES ALL 0x80 BYTES of the room the original's frame gives the object (R2) and logs
//    only a marker (the object lives on the stack, its address differs between the two runs);
//  * 0x004DFA10 (cdecl allocator, 1 arg 0x1C, site 0x00472DE8): returns the new-list block or 0 (allocation failure: then the list is never walked, the original would fault on a null dereference otherwise,
//    page 0 cannot be mapped); 0x005ADE50 (__thiscall RET 8, site 0x00472E05): logs ECX and both args and returns ECX like the real function (`EAX = ECX`);
//  * the list at this+0x70 (mock vtable): slot 18 (fills the 12-byte iterator), slot 20 (logs a hash of the iterator, rewrites all 12 bytes with it[0] non-zero for a scripted number of calls and 0 afterwards,
//    returns the element value: mostly small numbers (duplicates drive the "bit already set" path), sometimes large ones (the shift count is masked to 5 bits, `1 << value`));
//  * the new list block: slot 1 (1 stack arg), logs the value. this+0x70 == 0 is driven too.
// EAX = the new list (or 0 after an allocation failure) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/items/ZItemTemplate_vf180.cpp"

namespace {
alignas(16) uint8_t selfBlk[0x100], listObj[0x20], newBlk[0x40];
int g_limit = 0, g_n = 0;
bool g_allocFail = false;

void logA(const void* p) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < 12; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    lab::g_env.log.push_back(0xA17E0000u);
    lab::g_env.log.push_back(h);
}
void fillA(void* p) { for (size_t k = 0; k < 12; k += 4) lab::put32(p, k, lab::ret32()); }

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
    const uint32_t r = lab::ret32();
    return ((r & 7) == 0) ? lab::ret32() : (lab::ret32() % 36u);
}
uint32_t __fastcall M5B2900(void* ecx, void*) {
    lab::rec(0x005B2900, nullptr);
    std::memset(ecx, static_cast<int>(lab::ret32() & 0xFF), 0x80);               // the whole room
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* ecx, void*) {
    lab::rec(0x005B28D0, nullptr);
    std::memset(ecx, static_cast<int>(lab::ret32() & 0xFF), 0x80);
    return lab::ret32();
}
uint32_t __cdecl MAlloc(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    lab::ret32();
    return g_allocFail ? 0u : lab::u32Of(newBlk);
}
uint32_t __fastcall M5ADE50(void* ecx, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005ADE50, ecx, a, b);
    lab::ret32();
    return lab::u32Of(ecx);
}
} // namespace

LAB_TEST(0x00472DB0, 235, ZItemTemplate_vf180) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x00472DB0;
    lab::CallMocks cm;
    cm.mock(0x005B2900, (void*)&M5B2900);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005ADE50, (void*)&M5ADE50);
    cm.sites({0x00472DD4, 0x00472E7C, 0x00472DE8, 0x00472E05});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT listVt, newVt;
    listVt.set(18, (void*)&M18);
    listVt.set(20, (void*)&M20);
    newVt.set(1, (void*)&lab::MockU32<1, uint32_t>::fn);
    lab::Scene sc;
    sc.add(selfBlk, sizeof selfBlk);
    sc.add(listObj, sizeof listObj);
    sc.add(newBlk, sizeof newBlk);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, selfBlk, sizeof selfBlk);
        lab::fill(c.rng, listObj, sizeof listObj);
        lab::fill(c.rng, newBlk, sizeof newBlk);
        lab::putp(listObj, 0, listVt.slot);
        lab::putp(newBlk, 0, newVt.slot);
        lab::putp(selfBlk, 0x70, (c.rng.u32() % 7) == 0 ? nullptr : static_cast<void*>(listObj));
        g_allocFail = (c.rng.u32() % 8) == 0;
        g_limit = g_allocFail ? 0 : static_cast<int>(c.rng.u32() % 8);
        lab::Both(c, sc, c.rng.u32(), [&] { g_n = 0; return original(selfBlk); }, [&] { g_n = 0; return h2::impl::ZItemTemplate_vf180(selfBlk, nullptr); });
    }
}

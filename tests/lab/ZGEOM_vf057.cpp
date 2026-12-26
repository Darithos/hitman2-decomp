// Differential test: ZGEOM_vf057 (0x0043D2D0) against the original code. Everything the function calls is mocked:
//  * this slots 77 (no args), 17 (no args), 62 (2 args) and 60 (2 args, returns a pointer to one of two test objects whose +0x34/+0x38/+0x5E the function then reads/writes);
//  * the list object ([[src+0x10]+8], a mock with its own vtable): slot 18 and slot 21 (1 stack arg = the 12-byte iterator on the function's stack) and slot 17 (1 arg). The iterator is on
//    the STACK so the mocks log a hash of its 12 bytes (not the address) and rewrite all 12 bytes: using a fresh iterator, or a different one, shows up in the log. Slot 21 hands out
//    items (blocks whose first dword is a handle) for a scripted number of calls and then 0;
//  * 0x005BDBA0 (AL = 0 under test control, upper EAX bits random: the function must return the whole result and test only AL), the allocator 0x004DFA10, 0x005ADE50, 0x0040D7D0 (handle ->
//    descriptor block or 0), 0x005C09F0;
//  * global 0x006A8C58 (pointer to a mock object with a vtable; slot 45 = +0xB4).
// [this+0x10] is only null on the path that returns before using it (the original dereferences it unchecked afterwards). The MSVC 6 exception frame (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf057.cpp"

namespace {
alignas(16) uint8_t selfBlk[2][0x40], owner[2][0x10], srcBlk[2][0x20], holder[0x10], listObj[0x10], items[4][8], descs[3][0x80], cells[3][8], objs[2][0x80], gobj[0x40];
bool g_alZero = false;
int g_limit = 0, g_n = 0;

void logA(const void* p) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < 12; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    lab::g_env.log.push_back(0xA17E0000u);
    lab::g_env.log.push_back(h);
}
void fillA(void* p) { for (size_t k = 0; k < 12; k += 4) lab::put32(p, k, lab::ret32()); }

uint32_t __fastcall M60(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(60, self, a, b);
    return lab::u32Of(objs[lab::ret32() & 1]);
}
uint32_t __fastcall M18(void* self, void*, void* a) {
    lab::rec(18, self);
    fillA(a);
    return lab::ret32();
}
uint32_t __fastcall M21(void* self, void*, void* a) {
    lab::rec(21, self);
    logA(a);
    fillA(a);
    const uint32_t r = lab::ret32();
    if (g_n >= g_limit) return 0u;
    return lab::u32Of(items[(g_n++ + (r & 3)) & 3]);
}
uint32_t __fastcall M17L(void* self, void*, void* a) {
    lab::rec(1017, self);
    logA(a);
    fillA(a);
    return lab::ret32();
}
uint32_t __fastcall M5BDBA0(void* self, void*) {
    lab::rec(0x005BDBA0, self);
    const uint32_t r = lab::ret32();
    return g_alZero ? (r & 0xFFFFFF00u) : ((r & 0xFFFFFF00u) | (1u + (r % 255u)));
}
uint32_t __fastcall M40D7D0(void* self, void*) {
    lab::rec(0x0040D7D0, self);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : lab::u32Of(descs[(r >> 4) % 3]);
}
uint32_t __cdecl MockAlloc(uint32_t n) {
    lab::rec(0x004DFA10, nullptr, n);
    const uint32_t r = lab::ret32();
    return (r & 1) ? (r | 2) : 0u;
}
} // namespace

LAB_TEST(0x0043D2D0, 367, ZGEOM_vf057) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0043D2D0;
    lab::CallMocks cm;
    cm.mock(0x005BDBA0, (void*)&M5BDBA0);
    cm.mock(0x004DFA10, (void*)&MockAlloc);
    cm.mock(0x005ADE50, (void*)&lab::MockU32<0x005ADE50, uint32_t, uint32_t>::fn);
    cm.mock(0x0040D7D0, (void*)&M40D7D0);
    cm.mock(0x005C09F0, (void*)&lab::MockU32<0x005C09F0, uint32_t>::fn);
    cm.sites({0x0043D30A, 0x0043D321, 0x0043D33F, 0x0043D38A, 0x0043D3E3, 0x0043D409});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT thisVt, listVt, gVt;
    thisVt.set(77, (void*)&lab::MockU32<77>::fn);
    thisVt.set(17, (void*)&lab::MockU32<17>::fn);
    thisVt.set(62, (void*)&lab::MockU32<62, uint32_t, uint32_t>::fn);
    thisVt.set(60, (void*)&M60);
    listVt.set(18, (void*)&M18);
    listVt.set(21, (void*)&M21);
    listVt.set(17, (void*)&M17L);
    gVt.set(45, (void*)&lab::MockU32<45, uint32_t>::fn);
    lab::Scene sc;
    sc.add(selfBlk[0], sizeof selfBlk[0]);
    sc.add(selfBlk[1], sizeof selfBlk[1]);
    sc.add(owner[0], sizeof owner[0]);
    sc.add(owner[1], sizeof owner[1]);
    sc.add(srcBlk[0], sizeof srcBlk[0]);
    sc.add(srcBlk[1], sizeof srcBlk[1]);
    sc.add(holder, sizeof holder);
    sc.add(listObj, sizeof listObj);
    for (auto& b : items) sc.add(b, sizeof b);
    for (auto& b : descs) sc.add(b, sizeof b);
    for (auto& b : cells) sc.add(b, sizeof b);
    for (auto& b : objs) sc.add(b, sizeof b);
    sc.globalPtr(0x006A8C58, gobj, sizeof gobj);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, selfBlk[0], sizeof selfBlk[0]);
        lab::fill(c.rng, selfBlk[1], sizeof selfBlk[1]);
        lab::fill(c.rng, owner[0], sizeof owner[0]);
        lab::fill(c.rng, owner[1], sizeof owner[1]);
        lab::fill(c.rng, srcBlk[0], sizeof srcBlk[0]);
        lab::fill(c.rng, srcBlk[1], sizeof srcBlk[1]);
        lab::fill(c.rng, holder, sizeof holder);
        lab::fill(c.rng, listObj, sizeof listObj);
        for (auto& b : items) lab::fill(c.rng, b, sizeof b);
        for (auto& b : descs) lab::fill(c.rng, b, sizeof b);
        for (auto& b : cells) lab::fill(c.rng, b, sizeof b);
        for (auto& b : objs) lab::fill(c.rng, b, sizeof b);
        lab::fill(c.rng, gobj, sizeof gobj);
        const int si = static_cast<int>(c.rng.u32() & 1);
        void* const self = selfBlk[si];
        void* const src = srcBlk[c.rng.u32() & 1];
        const bool nullOwner = (c.rng.u32() & 7) == 0;
        g_alZero = nullOwner || (c.rng.u32() & 3) == 0;
        g_limit = static_cast<int>(c.rng.u32() % 6);
        lab::putp(self, 0, thisVt.slot);
        lab::putp(self, 0x10, nullOwner ? nullptr : owner[si]);
        lab::putp(src, 0x10, holder);
        lab::putp(holder, 8, (c.rng.u32() % 5) == 0 ? nullptr : static_cast<void*>(listObj));
        lab::putp(listObj, 0, listVt.slot);
        lab::putp(gobj, 0, gVt.slot);
        for (auto& d : descs) {
            lab::putp(d, 0x6A, cells[&d - descs]);
            if (c.rng.u32() & 1) lab::put32(d, 0x28, 0u);
        }
        for (auto& o : objs) if ((c.rng.u32() % 3) == 0) lab::put32(o, 0x38, 0u);
        lab::Both(c, sc, c.rng.u32(), [&] { g_n = 0; return original(self, src); }, [&] { g_n = 0; return h2::impl::ZGEOM_vf057(self, nullptr, src); });
    }
}

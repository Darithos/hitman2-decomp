// Differential test: ZGEOM_vf063 (0x0043D830) against the original code. Everything the function calls is mocked:
//  * the list object ([[this+0x10]+8], a mock with its own vtable): slot 18 (1 stack arg) and slot 20 (1 arg; writes the 12-byte iterator A on the function's stack, A[0] != 0 for a scripted number of
//    calls and then 0; returns a random value that is then pushed to 0x005ADEC0). The stack objects (A: 12 bytes, B: 0xAC bytes) are logged by HASH of their bytes, not by address, and the mocks
//    write the whole objects they are the callee of (R2);
//  * 0x005AE590 (B ctor; fills B; sometimes also clears [owner+8] like a callee that changes memory, so the function's re-read of [[this+0x10]+8] after the ctor is exercised),
//    0x005ADEC0 (B.add), 0x005AE270 (B.begin(&A)), 0x005AE2D0 (B.next(&A): rewrites A, A[0] != 0 for a scripted number of calls, returns a random handle), 0x0040D7D0 (handle -> descriptor / 0);
//  * 0x005AE5C0 (B's destructor, logged by a hash of B): scripted full-EAX result, returned by the function (the real callee writes EAX on every path);
//  * the descriptors' virtual slots 23 (2 args) and 16 (1 arg); descriptor +0x28 / +0x20 are driven to every branch (flag word / mask intersection empty and non-empty).
// [this+0x10] null and [[this+0x10]+8] null (early exits returning that pointer) are driven too. The MSVC 6 exception frame of the original (fs:[0]) is not reproduced.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGEOM_vf063.cpp"

namespace {
alignas(16) uint8_t selfBlk[2][0x20], owner[2][0x10], listObj[0x10], descs[3][0x30];
int g_lim1 = 0, g_lim2 = 0, g_n1 = 0, g_n2 = 0;
void* g_zapTarget = nullptr;

bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
void logObj(const void* p, size_t n) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    lab::g_env.log.push_back(0x57AC0000u);
    lab::g_env.log.push_back(h);
}
void fillObj(void* p, size_t n) {
    for (size_t k = 0; k < 8 * 4 && k + 4 <= n; k += 4) lab::put32(p, k, lab::ret32());
    memset(static_cast<uint8_t*>(p) + 32, static_cast<int>(lab::ret32() & 0xFF), n - 32);
}
void writeA(void* a, bool nonzero) {
    lab::put32(a, 0, nonzero ? (lab::ret32() | 1u) : 0u);
    lab::put32(a, 4, lab::ret32());
    lab::put32(a, 8, lab::ret32());
}

uint32_t __fastcall M18(void* self, void*, void* a) {
    lab::rec(18, self);
    writeA(a, lab::ret32() & 1);
    return lab::ret32();
}
uint32_t __fastcall M20(void* self, void*, void* a) {
    lab::rec(20, self);
    logObj(a, 12);
    writeA(a, g_n1++ < g_lim1);
    return lab::ret32();
}
uint32_t __fastcall M5AE590(void* self, void*) {
    lab::rec(0x005AE590, nullptr);
    fillObj(self, 0xAC);
    if (g_zapTarget) lab::put32(g_zapTarget, 8, 0u);                  // a callee that changes memory: the function must re-read [[this+0x10]+8]
    return lab::ret32();
}
uint32_t __fastcall M5ADEC0(void* self, void*, uint32_t item) {
    lab::rec(0x005ADEC0, nullptr, item);
    logObj(self, 0xAC);
    lab::put32(self, 4, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5AE270(void* self, void*, void* a) {
    lab::rec(0x005AE270, nullptr);
    logObj(self, 0xAC);
    writeA(a, lab::ret32() & 1);
    return lab::ret32();
}
uint32_t __fastcall M5AE2D0(void* self, void*, void* a) {
    lab::rec(0x005AE2D0, nullptr);
    logObj(self, 0xAC);
    logObj(a, 12);
    writeA(a, g_n2++ < g_lim2);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : r;
}
uint32_t __fastcall M40D7D0(void* self, void*) {
    lab::rec(0x0040D7D0, self);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? 0u : lab::u32Of(descs[(r >> 4) % 3]);
}
uint32_t __fastcall M5AE5C0(void* self, void*) {                      // B's destructor: scripted result (the real one writes EAX on every path)
    lab::rec(0x005AE5C0, nullptr);
    logObj(self, 0xAC);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0043D830, 322, ZGEOM_vf063) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0043D830;
    lab::CallMocks cm;
    cm.mock(0x005AE590, (void*)&M5AE590);
    cm.mock(0x005ADEC0, (void*)&M5ADEC0);
    cm.mock(0x005AE270, (void*)&M5AE270);
    cm.mock(0x005AE2D0, (void*)&M5AE2D0);
    cm.mock(0x0040D7D0, (void*)&M40D7D0);
    cm.mock(0x005AE5C0, (void*)&M5AE5C0);
    cm.sites({0x0043D873, 0x0043D8B5, 0x0043D8DB, 0x0043D8E9, 0x0043D8F9, 0x0043D937, 0x0043D954});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT listVt, descVt;
    listVt.set(18, (void*)&M18);
    listVt.set(20, (void*)&M20);
    descVt.set(23, (void*)&lab::MockU32<23, uint32_t, uint32_t>::fn);
    descVt.set(16, (void*)&lab::MockU32<16, uint32_t>::fn);
    lab::Scene sc;
    sc.add(selfBlk[0], sizeof selfBlk[0]);
    sc.add(selfBlk[1], sizeof selfBlk[1]);
    sc.add(owner[0], sizeof owner[0]);
    sc.add(owner[1], sizeof owner[1]);
    sc.add(listObj, sizeof listObj);
    for (auto& b : descs) sc.add(b, sizeof b);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, selfBlk[0], sizeof selfBlk[0]);
        lab::fill(c.rng, selfBlk[1], sizeof selfBlk[1]);
        lab::fill(c.rng, owner[0], sizeof owner[0]);
        lab::fill(c.rng, owner[1], sizeof owner[1]);
        lab::fill(c.rng, listObj, sizeof listObj);
        for (auto& b : descs) lab::fill(c.rng, b, sizeof b);
        const int si = static_cast<int>(c.rng.u32() & 1);
        void* const self = selfBlk[si];
        const uint32_t mask = c.rng.u32();
        const uint32_t m = mask & 0x58u;
        const uint32_t kind = c.rng.u32() % 8;
        lab::putp(self, 0x10, kind == 0 ? nullptr : owner[si]);                         // 1/8: no owner
        lab::putp(owner[si], 8, kind == 1 ? nullptr : static_cast<void*>(listObj));    // 1/8: no list
        lab::putp(listObj, 0, listVt.slot);
        g_zapTarget = (kind == 2) ? static_cast<void*>(owner[si]) : nullptr;
        g_lim1 = static_cast<int>(c.rng.u32() % 5);
        g_lim2 = static_cast<int>(c.rng.u32() % 5);
        for (auto& d : descs) {
            lab::putp(d, 0, descVt.slot);
            if ((c.rng.u32() % 3) == 0) lab::put32(d, 0x28, 0u);
            const uint32_t fl = c.rng.u32();
            lab::put32(d, 0x20, (c.rng.u32() & 1) ? (fl & ~m) : (fl | m));              // empty / non-empty intersection with the mask
        }
        lab::Both(c, sc, c.rng.u32(), [&] { g_n1 = g_n2 = 0; return original(self, mask); }, [&] { g_n1 = g_n2 = 0; return h2::impl::ZGEOM_vf063(self, nullptr, mask); });
    }
}

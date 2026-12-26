// Differential test: ZPATHGROUP_vf170 (0x0044B170) against the original code. The object is a mock group whose vtable (MockVT) has slot 21 (+0x54, the iterator step), slot 113 (+0x1C4) and slot
// 139 (+0x22C); the child list is a set of four test blocks that the slot-21 mock walks by script: the iterator variable is the original's stack local (passed by address), the mock reads the
// current item from it and stores the next one (0 = end; the items come from a random table, so the head can come back, the list can end early, and the mock sometimes zeroes or replaces
// this+8 so the original's RE-READS of [this+8] after a call are visible). Direct calls mocked (callmock.h):
//  * 0x005BD700 (item world position, thiscall, 1 arg = the vec3 the caller ZEROED): logs the item and a HASH of the 12 bytes it is given (zero in the original), then writes scripted dwords;
//  * 0x005BD0E0 (item transform, thiscall, 2 args = matrix (0x24 bytes) and position (0xC bytes)): writes exactly those regions (R2: the frame has no more room there);
//  * slot 113 (builds the name string in the 0x80-byte local string slot, writes ALL of it; returns the out pointer or garbage), 0x005B3060 (char* of the string: its ECX = slot 113's
//    result is logged, as a hash when it is a stack object), slot 139 (logs hashes of the matrix / position / (100,0,100) vector and the 0xC08080 / char* arguments), 0x005B28D0 (logs a hash of
//    the string; its scripted result is the function's EAX on the body path, compared in full);
//  * every pointer into the stack is logged as a hash of the object's bytes (the frames of the original and of ours differ).
// EAX paths: fs:[0] at entry (empty list), the last slot-21 result, the destructor result. The MSVC 6 exception frame of the original (fs:[0]) is not reproduced; fs:[0] at entry is compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZPATHGROUP_vf170.cpp"

namespace {
alignas(16) uint8_t g_items[4][0x20];
alignas(16) uint8_t g_self[0x100];
int g_calls = 0;

bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
// log a pointer: a stack address is replaced by a marker and a hash of the object's bytes (n bytes; 0 = marker only)
void logObj(const void* p, size_t n) {
    if (!onStack(p)) { lab::g_env.log.push_back(lab::u32Of(p)); return; }
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    lab::g_env.log.push_back(0x57AC0000u);
    lab::g_env.log.push_back(h);
}
void fillObj(void* p, size_t n) { for (size_t k = 0; k + 4 <= n; k += 4) lab::put32(p, k, lab::ret32()); }

uint32_t __fastcall M5BD700(void* item, void*, void* vec) {
    lab::rec(0x005BD700, item);
    logObj(vec, 12);
    fillObj(vec, 12);
    return lab::ret32();
}
uint32_t __fastcall M5BD0E0(void* item, void*, void* mat, void* pos) {
    lab::rec(0x005BD0E0, item);
    logObj(mat, 0);                                           // uninitialised in the original: only the marker
    logObj(pos, 0);
    fillObj(mat, 0x24);
    fillObj(pos, 0x0C);
    return lab::ret32();
}
uint32_t __fastcall M5B3060(void* zs, void*) {
    lab::rec(0x005B3060, nullptr);
    logObj(zs, 0x80);
    return lab::ret32();
}
uint32_t __fastcall M5B28D0(void* zs, void*) {
    lab::rec(0x005B28D0, nullptr);
    logObj(zs, 0x80);
    return lab::ret32();
}
uint32_t __fastcall V21(void* self, void*, uint32_t* itp) {
    lab::rec(21, self);
    const uint32_t cur = *itp;
    lab::g_env.log.push_back(cur);
    const uint32_t r = lab::ret32();
    uint32_t nxt;
    if (++g_calls > 20 || (r & 7) < 2) nxt = 0;
    else nxt = lab::u32Of(g_items[(r >> 3) & 3]);
    const uint32_t m = (r >> 8) & 0x3F;
    if (m == 0) lab::put32(self, 8, 0);
    else if (m == 1) lab::putp(self, 8, g_items[1]);
    *itp = nxt;
    return lab::ret32();
}
uint32_t __fastcall V113(void* self, void*, void* out, uint32_t a2) {
    lab::rec(113, self, a2);
    logObj(out, 0);
    fillObj(out, 0x80);                                       // the string local: the callee may write all 0x80 bytes
    const uint32_t r = lab::ret32();
    return (r & 3) ? lab::u32Of(out) : lab::ret32();
}
uint32_t __fastcall V139(void* self, void*, void* mat, void* pos, void* vec, uint32_t color, uint32_t str) {
    lab::rec(139, self, color, str);
    logObj(mat, 0x24);
    logObj(pos, 0x0C);
    logObj(vec, 0x0C);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0044B170, 384, ZPATHGROUP_vf170) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0044B170;
    lab::CallMocks cm;
    cm.mock(0x005BD700, (void*)&M5BD700);
    cm.mock(0x005BD0E0, (void*)&M5BD0E0);
    cm.mock(0x005B3060, (void*)&M5B3060);
    cm.mock(0x005B28D0, (void*)&M5B28D0);
    cm.sites({0x0044B1CA, 0x0044B1F0, 0x0044B265, 0x0044B2A2, 0x0044B2D3});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vt;
    vt.set(21, (void*)&V21);
    vt.set(113, (void*)&V113);
    vt.set(139, (void*)&V139);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    for (int k = 0; k < 4; ++k) sc.add(g_items[k], sizeof g_items[k]);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        for (int k = 0; k < 4; ++k) lab::fill(c.rng, g_items[k], sizeof g_items[k]);
        lab::putp(g_self, 0, vt.slot);
        const uint32_t k = c.rng.u32();
        if ((k & 7) == 0) lab::put32(g_self, 8, 0);               // empty list (EAX = fs:[0])
        else lab::putp(g_self, 8, g_items[0]);
        lab::Both(c, sc, c.rng.u32(), [&] { g_calls = 0; return original(g_self); }, [&] { g_calls = 0; return h2::impl::ZPATHGROUP_vf170(g_self, nullptr); });
    }
}

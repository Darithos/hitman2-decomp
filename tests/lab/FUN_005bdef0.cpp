// Differential test: FUN_005bdef0 (0x005BDEF0) against the original: __thiscall, no stack argument, plain RET; EAX = 0 or the vf21 result (full EAX compared).
//  * g_pSysInterface fixture (sysif.h); the original reaches it through the .rdata cell [0x006643D8] (= 0x006A8C64); engine+4 = the table object T5bd_tab with a mock vtable:
//    slot 23 (+0x5C, one argument, pop 1) returns null (first call only, 1 in 6) or one of three record blocks; slot 21 (+0x54, one argument) is a NAKED pass-through mock that logs
//    ECX / the argument / the entry EAX and returns the entry EAX one time in four (callee-EAX rule: the reimplementation must enter it with the engine pointer in EAX).
//  * records: dwords at +0 (geom pointers from a pool of three geoms or random), count byte at +0x1C (0..7, or any byte: blocks are 0x420 long). The record of the first vf23 call drives the
//    outer loop: 0x005BAD80 (thiscall, RET 4; mocked, logs ECX / the argument) removes its first geom: count - 1 (or straight to 0), a new first geom (rule (z): the loop ends through
//    the mock's side effect, as through the real callee). 0x005BA8E0 (thiscall, RET 4; mocked) logs ECX (the record or null) and its argument. geoms: slot 210 (+0x348, one argument).
//  * side effects for coverage: the vf23 mock of the second lookup in an iteration (the searched record) zeroes word this+0x5C one time in eight (then the third lookup is skipped and 0x005BA8E0 gets ECX = 0); 0x005BAD80 zeroes it one
//    time in eight (the next iteration skips its lookups). this+0x5C = 0 at entry one time in eight.
// cov_waiver 0x005BDF36 (2 bytes, `xor esi,esi`): the `jbe` at 0x005BDF30 takes its flags from `test al,al` with AL != 0 on both paths into it, so it is never taken.
// cov_waiver 0x005BDF86 (2 bytes, `xor eax,eax`) and the taken `jz` at 0x005BDF6B: word this+0x5C == 0 right after the second lookup returned a record makes the original read
// [0+0x1C] (page 0, cannot be mapped): not driven.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_005bdef0.cpp"

namespace {
alignas(16) uint8_t T5bd_self[0x80], T5bd_tab[0x20], T5bd_rec[3][0x420], T5bd_geom[3][0x20];
lab::MockVT T5bd_tabVt, T5bd_geomVt;
int T5bd_pos = -2;          // -2 = the first vf23 call of the run; in an iteration -1 / 0 / 1 = the 1st / 2nd / 3rd lookup
uint8_t* T5bd_first = nullptr;

uint32_t __fastcall T5bd_M23(void* self, void*, uint32_t id) {
    lab::rec(23u, self, id);
    const int pos = T5bd_pos++;
    const uint32_t r = lab::ret32();
    if (pos == -2 && r % 6u == 0) return 0u;
    uint8_t* const rec = T5bd_rec[(r >> 3) % 3u];
    if (pos == -2) T5bd_first = rec;
    if (pos == 0 && ((r >> 8) & 7u) == 0) lab::put32(T5bd_self, 0x5C, lab::get32(T5bd_self, 0x5C) & 0xFFFF0000u);
    return (uint32_t)(uintptr_t)rec;
}
void __fastcall T5bd_M5bad80(void* self, void*, void* g) {
    lab::rec(0x005BAD80u, self, (uint32_t)(uintptr_t)g);
    T5bd_pos = -1;
    const uint32_t r = lab::ret32();
    if (T5bd_first) {
        const uint8_t n = T5bd_first[0x1C];
        T5bd_first[0x1C] = ((r & 7u) == 0 || n == 0) ? (uint8_t)0 : (uint8_t)(n - 1);
        lab::putp(T5bd_first, 0, T5bd_geom[((r >> 3) & 3u) % 3u]);
    }
    if (((r >> 6) & 7u) == 0) lab::put32(T5bd_self, 0x5C, lab::get32(T5bd_self, 0x5C) & 0xFFFF0000u);
}
void __fastcall T5bd_M5ba8e0(void* self, void*, void* g) { lab::rec(0x005BA8E0u, self, (uint32_t)(uintptr_t)g); }
uint32_t __fastcall T5bd_M210(void* self, void*, void* p) { lab::rec(210u, self, (uint32_t)(uintptr_t)p); return lab::ret32(); }
uint32_t __fastcall T5bd_Log21(void* self, uint32_t eaxIn, uint32_t a) {
    lab::rec(21u, self, a, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 3u) == 0 ? eaxIn : r;
}
// thiscall, 1 arg, RET 4: logs ECX / the argument / the entry EAX; returns a random value or the entry EAX.
__declspec(naked) uint32_t __fastcall T5bd_M21(void* /*self*/, void* /*edx*/, uint32_t /*a*/) {
    __asm {
        mov  edx, eax
        push dword ptr [esp + 4]
        call T5bd_Log21
        ret  4
    }
}
void T5bd_fillRec(lab::Rng& r, uint8_t* rec) {
    lab::fill(r, rec, 0x420);
    const uint32_t k = r.below(10);
    const uint32_t n = k < 8 ? k : (uint32_t)(r.u32() & 0xFF);
    rec[0x1C] = (uint8_t)n;
    for (int i = 0; i < 7; ++i)
        if (r.below(3) != 0) lab::putp(rec, 4 * i, T5bd_geom[r.below(3)]);
    lab::putp(rec, 0, T5bd_geom[r.below(3)]);                // the first geom is always a real object (it is the receiver of slot 210 when found)
    if (n > 7 && r.coin()) lab::putp(rec, 4 * (7 + r.below(n - 7)), T5bd_geom[r.below(3)]);
}
void T5bd_reset() { T5bd_pos = -2; T5bd_first = nullptr; }
} // namespace

LAB_TEST(0x005BDEF0, 283, FUN_005bdef0) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x005BDEF0;
    lab::CallMocks cm;
    cm.mock(0x005BA8E0, (void*)&T5bd_M5ba8e0);
    cm.mock(0x005BAD80, (void*)&T5bd_M5bad80);
    cm.sites({0x005BDFC7, 0x005BDFDA});
    if (!cm.ok()) c.fail("call mock setup failed");
    T5bd_tabVt.set(23, (void*)&T5bd_M23);
    T5bd_tabVt.set(21, (void*)&T5bd_M21);
    T5bd_geomVt.set(210, (void*)&T5bd_M210);
    lab::SysIf sys;
    lab::Scene sc;
    sys.declare(sc);
    sc.add(T5bd_self, sizeof T5bd_self);
    sc.add(T5bd_tab, sizeof T5bd_tab);
    for (auto& r : T5bd_rec) sc.add(r, sizeof r);
    for (auto& g : T5bd_geom) sc.add(g, sizeof g);
    for (int i = 0; i < 6000; ++i) {
        sys.fill(c.rng);
        lab::fill(c.rng, T5bd_self, sizeof T5bd_self);
        lab::fill(c.rng, T5bd_tab, sizeof T5bd_tab);
        lab::putp(T5bd_tab, 0, T5bd_tabVt.slot);
        lab::putp(sys.engine, 4, T5bd_tab);
        for (auto& r : T5bd_rec) T5bd_fillRec(c.rng, r);
        for (auto& g : T5bd_geom) { lab::fill(c.rng, g, sizeof g); lab::putp(g, 0, T5bd_geomVt.slot); }
        if (c.rng.below(8) == 0) lab::put32(T5bd_self, 0x5C, lab::get32(T5bd_self, 0x5C) & 0xFFFF0000u);
        lab::Both(c, sc, c.rng.u32(),
                  [&] { T5bd_reset(); return original(T5bd_self); },
                  [&] { T5bd_reset(); return h2::impl::FUN_005bdef0(T5bd_self, nullptr); });
    }
}

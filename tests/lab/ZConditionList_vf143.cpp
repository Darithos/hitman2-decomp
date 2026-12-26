// Differential test: ZConditionList_vf143 (0x0046C4D0) against the original code.
// Globals: g_pSysInterface (sysif.h; [0x1704] -> trigger object with vf14, [0x98] -> engine whose [0xAD8] -> handle object E with vf131 / vf129), the cursor g_6AB8A0,
// the handle g_6AB86C, the two 12-entry tables g_6AB83C (handles) / g_6AB870 (objects with vf127), and the assert hook g_6A8C88 (0 = INT3: a vectored handler steps over
// the int3 byte in BOTH runs, so the out-of-range index paths are compared too; non-zero = a logging mock).
// The virtual calls whose EAX may survive (vf14: AL tested; vf131: returned on one path; vf129: stored and returned) are NAKED mocks that see the entry EAX: vf14 / vf131 sometimes
// return it (vf14: only AL replaced); vf129 logs whether its entry EAX equals its first argument (&V1) since a stack address cannot be compared across the two runs.
// Stack buffers are logged as a marker + hash of their bytes.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZConditionList_vf143.cpp"

namespace {
bool onStack(const void* p) {
    const NT_TIB* t = reinterpret_cast<const NT_TIB*>(NtCurrentTeb());
    return p >= t->StackLimit && p < t->StackBase;
}
void logObj(const void* p, size_t n) {
    if (!onStack(p)) { lab::g_env.log.push_back(lab::u32Of(p)); return; }
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(p)[i]) * 16777619u;
    lab::g_env.log.push_back(0x57AC0000u);
    lab::g_env.log.push_back(h);
}
void fillObj(void* p, size_t n) { for (size_t k = 0; k + 4 <= n; k += 4) lab::put32(p, k, lab::ret32()); }

alignas(16) uint8_t g_self[0x40];
alignas(16) uint8_t g_arr[0x10];
alignas(16) uint8_t g_data[0x40];
alignas(16) uint8_t g_rec[4][0xA0];
alignas(16) uint8_t g_trig[0x10];
alignas(16) uint8_t g_E[0x10];
alignas(16) uint8_t g_obj[2][0x10];
lab::SysIf g_sys;
volatile bool g_armed = false;
const uint32_t kRef[3] = {0x0A000000u, 0x0B000000u, 0x0C000000u};
const uint32_t kGeo[3] = {0u, 0x0D000000u, 0x0E000000u};

uint32_t __cdecl H14(void* ecxv, uint32_t eaxIn, uint32_t a, uint32_t b) {
    lab::rec(14, ecxv, a, b, eaxIn);
    const uint32_t r = lab::ret32();
    const uint32_t al = (r >> 4) & 1;
    if ((r & 3) == 0) return eaxIn;                              // AL untouched
    if ((r & 3) == 1) return (eaxIn & 0xFFFFFF00u) | al;
    return (lab::ret32() & 0xFFFFFF00u) | al;
}
__declspec(naked) void M14() {                                  // RET 8
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H14
        add  esp, 16
        ret  8
    }
}
uint32_t __cdecl H131(void* ecxv, uint32_t eaxIn, uint32_t a) {
    lab::rec(131, ecxv, a, eaxIn);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M131() {                                 // RET 4
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H131
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H129(void* ecxv, uint32_t eaxIn, void* a, void* b, uint32_t k) {
    lab::rec(129, ecxv, k, eaxIn == lab::u32Of(a) ? 1u : 0u);
    logObj(a, 12);
    logObj(b, 12);
    return lab::ret32();
}
__declspec(naked) void M129() {                                 // RET 12
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H129
        add  esp, 20
        ret  12
    }
}
void __cdecl AssertHook() { lab::rec(0x006A8C88u, nullptr); }
uint32_t __fastcall M424320(void* self, void*, uint32_t ref) {
    lab::rec(0x00424320, self, ref);
    return kGeo[lab::ret32() % 3];
}
uint32_t __fastcall M5BDB40(void* self, void*, uint32_t f) {
    lab::rec(0x005BDB40, self, f);
    const uint32_t r = lab::ret32();
    return (r & 0xFFFFFF00u) | ((r & 3) == 0 ? 1u : 0u);
}
uint32_t __fastcall M5BD700(void* self, void*, void* v) {
    lab::rec(0x005BD700, self);
    logObj(v, 12);
    fillObj(v, 12);
    return lab::ret32();
}
uint32_t __fastcall M5BD5D0(void* self, void*, void* v) {
    lab::rec(0x005BD5D0, self);
    logObj(v, 12);
    fillObj(v, 12);
    return lab::ret32();
}
uint32_t __fastcall M5BD0E0(void* self, void*, void* m, void* v) {
    lab::rec(0x005BD0E0, self);
    logObj(m, 0);
    logObj(v, 12);
    fillObj(m, 36);
    fillObj(v, 12);
    return lab::ret32();
}
uint32_t __fastcall M5B22E0(uint32_t hay, const void* needle) {
    lab::rec(0x005B22E0, nullptr, hay, needle);
    return (lab::ret32() & 3) == 0 ? lab::ret32() | 1u : 0u;
}
void MarkHit(DWORD eip) {
    lab::Ctx* cc = lab::g_cur;
    if (cc && eip >= cc->addr && eip - cc->addr < sizeof cc->hit) cc->hit[eip - cc->addr] = 1;
}
LONG CALLBACK Veh(EXCEPTION_POINTERS* e) {                     // step over INT3 (the assert without a hook) in both runs
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_BREAKPOINT) return EXCEPTION_CONTINUE_SEARCH;
    CONTEXT* cx = e->ContextRecord;
    if (cx->Eip == (DWORD)(uintptr_t)e->ExceptionRecord->ExceptionAddress) cx->Eip += 1;
    cx->EFlags |= 0x100u;                                        // keep single-stepping (the step handler clears it when not tracing)
    MarkHit(cx->Eip);
    return EXCEPTION_CONTINUE_EXECUTION;
}
} // namespace

LAB_TEST(0x0046C4D0, 688, ZConditionList_vf143) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0046C4D0;
    lab::CallMocks cm;
    cm.mock(0x00424320, (void*)&M424320);
    cm.mock(0x005BD700, (void*)&M5BD700);
    cm.mock(0x005BD0E0, (void*)&M5BD0E0);
    cm.mock(0x005BDED0, (void*)&lab::MockU32<0x005BDED0>::fn);
    cm.mock(0x005B22E0, (void*)&M5B22E0);
    cm.mock(0x005BDB40, (void*)&M5BDB40);
    cm.mock(0x005BD5D0, (void*)&M5BD5D0);
    cm.sites({0x0046C592, 0x0046C5B8, 0x0046C5C9, 0x0046C68E, 0x0046C69F, 0x0046C6AB, 0x0046C6BF, 0x0046C6F3, 0x0046C6FF, 0x0046C723});
    if (!cm.ok()) c.fail("call mock setup failed");
    PVOID veh = AddVectoredExceptionHandler(1, Veh);
    g_armed = true;
    lab::MockVT tvt, evt, ovt;
    tvt.set(14, (void*)&M14);
    evt.set(131, (void*)&M131);
    evt.set(129, (void*)&M129);
    ovt.set(127, (void*)&lab::MockU32<127, uint32_t>::fn);
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_arr, sizeof g_arr);
    sc.add(g_data, sizeof g_data);
    for (auto& r : g_rec) sc.add(r, sizeof r);
    sc.add(g_trig, sizeof g_trig);
    sc.add(g_E, sizeof g_E);
    for (auto& o : g_obj) sc.add(o, sizeof o);
    g_sys.declare(sc);
    sc.global(0x006A8C88, 4);
    sc.global(0x006AB83C, 0x30);
    sc.global(0x006AB86C, 4);
    sc.global(0x006AB870, 0x30);
    sc.global(0x006AB8A0, 4);
    for (int i = 0; i < 12000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_arr, sizeof g_arr);
        lab::fill(c.rng, g_data, sizeof g_data);
        for (auto& r : g_rec) lab::fill(c.rng, r, sizeof r);
        lab::fill(c.rng, g_trig, sizeof g_trig);
        lab::fill(c.rng, g_E, sizeof g_E);
        for (auto& o : g_obj) lab::fill(c.rng, o, sizeof o);
        g_sys.fill(c.rng);
        sc.randomizeGlobals(c.rng);
        lab::putp(g_sys.blk, 0x1704, g_trig);
        lab::putp(g_trig, 0, tvt.slot);
        lab::putp(g_sys.engine, 0xAD8, g_E);
        lab::putp(g_E, 0, evt.slot);
        for (auto& o : g_obj) lab::putp(o, 0, ovt.slot);
        lab::putp(g_self, 0x28, g_arr);
        lab::putp(g_arr, 0, g_data);
        for (int k = 0; k < 16; ++k) lab::putp(g_data, 4 * k, g_rec[c.rng.below(4)]);
        for (auto& r : g_rec) lab::put32(r, 0x90, kRef[c.rng.below(3)]);
        const uint32_t x = c.rng.u32();
        const uint32_t cnt = 1 + c.rng.below(8);
        lab::put32(g_arr, 8, cnt);
        const uint32_t m = x & 7;
        lab::put32(g_self, 0x30, m == 0 ? 0u : m < 4 ? 1u : m < 6 ? 2u : c.rng.u32());
        lab::put32(g_self, 0x34, ((x >> 3) & 1) ? 0u : c.rng.u32());
        lab::put32(g_self, 0x2C, ((x >> 4) & 7) == 0 ? cnt + c.rng.below(4) : c.rng.below(cnt));     // out of range: the assert path
        {
            const uint32_t s = (x >> 7) & 7;
            const uint32_t cur = s == 0 ? cnt - 1 : s == 1 ? cnt : s == 2 ? cnt + c.rng.below(3) : c.rng.below(cnt);
            sc.setG<uint32_t>(0x006AB8A0, cur);
        }
        if (((x >> 10) & 3) == 0) sc.setG<uint32_t>(0x006AB86C, 0u);
        sc.setG<uint32_t>(0x006A8C88, ((x >> 12) & 1) ? 0u : lab::u32Of((void*)&AssertHook));
        for (uint32_t k = 0; k < 12; ++k) {
            const uint32_t y = c.rng.u32();
            if (y & 1) sc.setG<uint32_t>(0x006AB83C + 4 * k, 0u);
            sc.setG<uint32_t>(0x006AB870 + 4 * k, (y & 6) == 0 ? 0u : lab::u32Of(g_obj[(y >> 3) & 1]));
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self); }, [&] { return h2::impl::ZConditionList_vf143(g_self, nullptr); });
    }
    g_armed = false;
    RemoveVectoredExceptionHandler(veh);
}

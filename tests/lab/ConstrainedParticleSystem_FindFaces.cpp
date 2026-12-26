// Differential test: ConstrainedParticleSystem::FindFaces (0x004E1270) against the original code. Lab v2 + global fixture g_pSysInterface (sysif.h). Every callee is mocked:
//   0x005C2610 / 0x005C25D0 (__fastcall(ECX = &bound, EDX = &vec3), plain RET: the original's own vec3 min / max update, done for real by the mocks so the box is meaningful),
//   0x005C1EF0 (vec3 scale, __thiscall, arg = float bits: done for real), 0x005C2BE0 (G ctor: scribbles the 36-byte local), 0x004DFA10 (allocator, __cdecl), 0x005CB7F0 (query object ctor, 4 args),
//   0x005CB8B0 (query, 4 args: scribbles G, returns a random EAX = the function's EAX when there is no face list), 0x00424320 (pointer lookup), 0x005BCC50 / 0x005BD700 / 0x005BCC30 (vec3 getters
//   writing W0 / W1 around the box centre; the last one sometimes forces W0 onto max'/min'/centre with W1 = 0 so that the `<=` / `>=` boundaries are hit exactly), and the face list's slots 18 / 20
//   (iterator I: 3 dwords, I[0] non-zero for a scripted number of rounds).
// R2 / frame: the mocks learn the frame base from the first pointer into it (min = +4, max = +0x10, centre = +0x30, half = +0x24: the original's offsets) and then log every pointer into the
//   frame as an OFFSET from that base (never a stack address): the reimplementation must keep the original's layout. They write exactly the object sizes (vec3 = 12 bytes, I = 12 bytes, G = 36 bytes
//   = the room up to the end of the frame).
// Particle floats: ordinary values 3 times out of 4, special values (zeros, denormals, huge, infinities, quiet NaNs) otherwise. The null-allocation path (the original stores to NULL + 0x6E, page 0
//   cannot be mapped) is traced on the ORIGINAL alone under a vectored handler that skips the two faulting stores; ours has the same store through the null pointer and is not run there.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ConstrainedParticleSystem_FindFaces.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_base = nullptr;
int g_c1ef0 = 0, g_iters = 0;
bool g_nullAlloc = false;
volatile bool g_armed = false;
alignas(16) uint8_t g_new[0x100], g_other[0x100], g_obj5d[0x100], g_pobj[3][0x40], g_list2[0x20];

void resetRun() { g_base = nullptr; g_c1ef0 = 0; g_iters = (int)(lab::ret32() % 5); }
void firstCall() { if (lab::g_env.log.empty()) resetRun(); }
void learn(const void* p, uint32_t expected) { if (!g_base) g_base = const_cast<uint8_t*>(static_cast<const uint8_t*>(p)) - expected; }
uint32_t off(const void* p) {
    const uint8_t* b = static_cast<const uint8_t*>(p);
    if (g_base && b >= g_base && b < g_base + 0xAC) return 0xF0000000u | (uint32_t)(b - g_base);
    return (uint32_t)(uintptr_t)p;
}
float getf(const void* p, size_t o) { float f; memcpy(&f, static_cast<const uint8_t*>(p) + o, 4); return f; }
void putf(void* p, size_t o, float f) { memcpy(static_cast<uint8_t*>(p) + o, &f, 4); }
float qf() { const uint32_t b = lab::specialF32q(lab::g_env.ret); float f; memcpy(&f, &b, 4); return f; }
float rndf(float lo, float hi) { return lab::g_env.ret.f(lo, hi); }

uint32_t __fastcall M2610(void* ecx, void* edx) {            // min.k = vec.k when min.k > vec.k (bit copy)
    firstCall();
    learn(ecx, 4);
    lab::rec(0x005C2610u, nullptr, off(ecx), (uint32_t)(uintptr_t)edx);
    for (int k = 0; k < 3; ++k) if (getf(ecx, 4 * k) > getf(edx, 4 * k)) lab::put32(ecx, 4 * k, lab::get32(edx, 4 * k));
    return lab::ret32();
}
uint32_t __fastcall M25D0(void* ecx, void* edx) {            // max.k = vec.k when max.k < vec.k
    firstCall();
    learn(ecx, 0x10);
    lab::rec(0x005C25D0u, nullptr, off(ecx), (uint32_t)(uintptr_t)edx);
    for (int k = 0; k < 3; ++k) if (getf(ecx, 4 * k) < getf(edx, 4 * k)) lab::put32(ecx, 4 * k, lab::get32(edx, 4 * k));
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::put32(g_self, 0x28, (r >> 8) % 6u);                   // the particle count changes behind the loop (re-read)
    if ((r & 7) == 1) lab::putp(g_self, 0x0F, g_obj5d);                          // [this+0xF] changes: the original kept the old value in a register
    return lab::ret32();
}
uint32_t __fastcall M1EF0(void* ecx, void*, uint32_t bits) {
    firstCall();
    learn(ecx, g_c1ef0 == 0 ? 0x30u : 0x24u);
    ++g_c1ef0;
    lab::rec(0x005C1EF0u, nullptr, off(ecx), bits);
    float s;
    memcpy(&s, &bits, 4);
    for (int k = 0; k < 3; ++k) putf(ecx, 4 * k, s * getf(ecx, 4 * k));
    return lab::ret32();
}
uint32_t __fastcall M2BE0(void* ecx, void*) {
    firstCall();
    lab::rec(0x005C2BE0u, nullptr, off(ecx));
    for (int k = 0; k < 9; ++k) lab::put32(ecx, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __cdecl MAlloc(uint32_t n) {
    firstCall();
    lab::rec(0x004DFA10u, nullptr, n);
    lab::ret32();
    return g_nullAlloc ? 0u : (uint32_t)(uintptr_t)g_new;
}
uint32_t __fastcall M5CB7F0(void* ecx, void*, uint32_t a, uint32_t b, uint32_t d, uint32_t e) {
    firstCall();
    lab::rec(0x005CB7F0u, ecx, a, b, d, e);
    const uint32_t r = lab::ret32();
    return (r & 3) == 0 ? (uint32_t)(uintptr_t)g_other : (uint32_t)(uintptr_t)ecx;
}
uint32_t __fastcall M5CB8B0(void* ecx, void*, void* pc, void* pg, void* ph, uint32_t flag) {
    firstCall();
    lab::rec(0x005CB8B0u, ecx, off(pc), off(pg), off(ph), flag);
    for (int k = 0; k < 9; ++k) lab::put32(pg, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M18(void* self, void*, void* pi) {
    firstCall();
    lab::rec(18u, self, off(pi));
    for (int k = 0; k < 3; ++k) lab::put32(pi, 4 * k, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M20(void* self, void*, void* pi) {
    firstCall();
    lab::rec(20u, self, off(pi));
    lab::put32(pi, 0, g_iters > 0 ? (lab::ret32() | 1u) : 0u);
    if (g_iters > 0) --g_iters;
    lab::put32(pi, 4, lab::ret32());
    lab::put32(pi, 8, lab::ret32());
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::putp(g_self, 0x0A, g_list2);                          // [this+0xA] switches to a second list object: every slot-20 call re-reads it
    return lab::ret32();
}
uint32_t __fastcall M424320(void* ecx, void*, uint32_t item) {
    firstCall();
    lab::rec(0x00424320u, ecx, item);
    return (uint32_t)(uintptr_t)g_pobj[lab::ret32() % 3];
}
uint32_t __fastcall MCC50(void* ecx, void*, void* pw) {      // W0 around the box centre
    firstCall();
    lab::rec(0x005BCC50u, ecx, off(pw));
    for (int k = 0; k < 3; ++k) putf(pw, 4 * k, getf(g_base, 0x30 + 4 * k) + rndf(-1.3f, 1.3f) * getf(g_base, 0x24 + 4 * k));
    return lab::ret32();
}
uint32_t __fastcall MD700(void* ecx, void*, void* pw) {
    firstCall();
    lab::rec(0x005BD700u, ecx, off(pw));
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) for (int k = 0; k < 3; ++k) putf(pw, 4 * k, qf());
    return lab::ret32();
}
uint32_t __fastcall MCC30(void* ecx, void*, void* pw1) {     // W1 small; sometimes W1 = 0 and W0 forced onto max' / min' / centre
    firstCall();
    lab::rec(0x005BCC30u, ecx, off(pw1));
    for (int k = 0; k < 3; ++k) putf(pw1, 4 * k, rndf(-0.3f, 0.3f) * getf(g_base, 0x24 + 4 * k));
    const uint32_t r = lab::ret32();
    if ((r & 7) < 4) {
        float zero = 0.0f;
        for (int k = 0; k < 3; ++k) {
            putf(pw1, 4 * k, zero);
            const uint32_t pick = lab::ret32() % 3;
            const size_t o = pick == 0 ? 0x10 : pick == 1 ? 0x04 : 0x30;      // max' / min' / centre
            lab::put32(g_base, 0x4C + 4 * k, lab::get32(g_base, o + 4 * k));
        }
    }
    return lab::ret32();
}
LONG CALLBACK NullVeh(EXCEPTION_POINTERS* e) {               // the two stores through NULL + 0x6E / + 0x6F (original alone)
    if (!g_armed || e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    const DWORD eip = e->ContextRecord->Eip;
    if (eip == 0x004E1455 || eip == 0x004E1466) { e->ContextRecord->Eip += 3; return EXCEPTION_CONTINUE_EXECUTION; }     // `mov byte [eax+0x6e],cl` / `mov byte [edx+0x6f],cl`
    return EXCEPTION_CONTINUE_SEARCH;
}
float ordinary(lab::Rng& r) { return r.f(-50.0f, 50.0f); }
} // namespace

LAB_TEST(0x004E1270, 932, ConstrainedParticleSystem_FindFaces) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x004E1270;
    PVOID veh = AddVectoredExceptionHandler(1, NullVeh);
    lab::CallMocks cm;
    cm.mock(0x005C2610, (void*)&M2610);
    cm.mock(0x005C25D0, (void*)&M25D0);
    cm.mock(0x005C1EF0, (void*)&M1EF0);
    cm.mock(0x005C2BE0, (void*)&M2BE0);
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005CB7F0, (void*)&M5CB7F0);
    cm.mock(0x005CB8B0, (void*)&M5CB8B0);
    cm.mock(0x00424320, (void*)&M424320);
    cm.mock(0x005BCC50, (void*)&MCC50);
    cm.mock(0x005BD700, (void*)&MD700);
    cm.mock(0x005BCC30, (void*)&MCC30);
    cm.sites({0x004E12D6, 0x004E12E1, 0x004E12EC, 0x004E12F7, 0x004E13A5, 0x004E13F1, 0x004E1406, 0x004E1410, 0x004E1444, 0x004E146C, 0x004E1487, 0x004E150C, 0x004E151A, 0x004E1526, 0x004E1532});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT listVt;
    listVt.set(18, (void*)&M18);
    listVt.set(20, (void*)&M20);
    alignas(16) static uint8_t self[0x80], parts[0x200], parts2[0x200], listObj[0x20];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(parts, sizeof parts);
    sc.add(parts2, sizeof parts2);
    sc.add(listObj, sizeof listObj);
    sc.add(g_new, sizeof g_new);
    sc.add(g_list2, sizeof g_list2);
    sc.add(g_other, sizeof g_other);
    sc.add(g_obj5d, sizeof g_obj5d);
    for (auto& o : g_pobj) sc.add(o, sizeof o);
    sys.declare(sc);
    g_self = self;
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, g_new, sizeof g_new);
        lab::fill(c.rng, g_other, sizeof g_other);
        lab::fill(c.rng, g_obj5d, sizeof g_obj5d);
        for (auto& o : g_pobj) lab::fill(c.rng, o, sizeof o);
        lab::fill(c.rng, listObj, sizeof listObj);
        sys.fill(c.rng);
        const bool ord = c.rng.below(4) != 0;
        for (uint32_t k = 0; k + 4 <= sizeof parts; k += 4) {
            lab::putF(parts, k, ord ? ordinary(c.rng) : (float)0);
            if (!ord) lab::put32(parts, k, lab::specialF32q(c.rng));
            lab::putF(parts2, k, ordinary(c.rng));
        }
        lab::putp(listObj, 0, listVt.slot);
        lab::fill(c.rng, g_list2, sizeof g_list2);
        lab::putp(g_list2, 0, listVt.slot);
        lab::putp(self, 0x0F, parts);
        static const uint32_t counts[] = {0u, 1u, 2u, 3u, 4u, 0xFFFFFFFFu, 0x80000000u};
        lab::put32(self, 0x28, c.rng.below(5) == 0 ? counts[c.rng.below(7)] : 1u + c.rng.below(4));
        const bool noList = c.rng.below(5) == 0;
        lab::putp(self, 0x0A, noList ? nullptr : listObj);
        const bool create = c.rng.below(3) == 0;
        lab::putp(self, 0x5D, create ? nullptr : g_obj5d);
        g_nullAlloc = false;
        const uint32_t seed = c.rng.u32();
        if (create && i % 41 == 7) {                                   // allocation failure: the original alone (NULL + 0x6E)
            g_nullAlloc = true;
            sc.save();
            lab::g_env.reset(seed);
            g_armed = true;
            lab::Orig(c, [&] { return original(self); });
            g_armed = false;
            sc.restore();
            g_nullAlloc = false;
            ++c.cases;
            continue;
        }
        lab::Both(c, sc, seed, [&] { return original(self); }, [&] { return h2::impl::ConstrainedParticleSystem_FindFaces(self, nullptr); });
    }
    RemoveVectoredExceptionHandler(veh);
}

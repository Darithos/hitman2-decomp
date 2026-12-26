// Function lab test framework (see docs/FNLAB.md, docs/AGENT_PLAYBOOK.md).
//
// A test file in tests/lab/ includes this header and the reimplementation it checks, then registers one case:
//
//   #include "lab.h"
//   #include "../../src/items/ZItem_vf173.cpp"
//   LAB_TEST(0x00474340, 13, ZItem_vf173) {                 // original address, size in bytes, name
//       lab::Twin<0x40> t;                                  // two identical mock objects: one for the original, one for ours
//       for (int i = 0; i < 4000; ++i) {
//           t.fill(c.rng);
//           uint32_t arg = c.rng.u32();
//           uint32_t o = lab::Orig(c, [&] { return ((uint32_t(__thiscall*)(void*, uint32_t))0x00474340)(t.a, arg); });
//           uint32_t m = h2::impl::ZItem_vf173(t.b, nullptr, arg);
//           c.eq32(o, m, "return");
//           c.same(t, "post-state");
//       }
//   }
//
// `Orig` runs the ORIGINAL with the CPU trap flag set so the runner knows which of its instructions the test reached; the runner
// prints that as LABCOV and tools/lab_run.py only marks a function verified when every instruction was executed.
#pragma once
#include <windows.h>
#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <set>
#include <type_traits>
#include <utility>
#include <vector>
#include "h2/globals.h"

namespace lab {

struct Rng {                                   // xorshift32: deterministic so a failure reproduces
    uint32_t s;
    explicit Rng(uint32_t seed = 1) : s(seed ? seed : 1) {}
    uint32_t u32() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
    uint32_t below(uint32_t n) { return u32() % n; }
    float    f(float lo, float hi) { return lo + (hi - lo) * (float)(u32() & 0xFFFFFF) / 16777216.0f; }
    bool     coin() { return (u32() & 1) != 0; }
};

struct Ctx {
    uint32_t    addr = 0, size = 0;
    const char* name = "";
    long        cases = 0, bad = 0, traced = 0;
    long        tracedMine = 0, regBad = 0;   // callee-saved register check of OUR code (see TraceMineOn in tests/fnlab.cpp)
    uint32_t    origClobber = 0;              // bit set = the ORIGINAL itself was seen returning with that register changed (1 EBX, 2 ESI, 4 EDI, 8 EBP)
    double      worst = 0;
    uint8_t     hit[16384] = {};               // hit[off] = the original executed an instruction starting at addr+off (16 KB: the biggest game function is 11,486 bytes;
                                               //   1024 until 2026-11-18, which capped coverage at the first KB)
    Rng         rng;
    std::vector<std::pair<uint32_t, uint32_t>> globals;   // global fixtures the test declared (Scene::global): printed as LABGLOB, checked against the static scan by lab_run.py
    std::vector<uint32_t> ptrGlobals;                      // the declared ones that hold an object pointer (Scene::globalPtr)

    void fail(const char* fmt, ...) {
        ++bad;
        if (bad <= 6) {
            char buf[256];
            va_list ap; va_start(ap, fmt); vsnprintf(buf, sizeof buf, fmt, ap); va_end(ap);
            printf("  MISMATCH %08X %s (case %ld): %s\n", addr, name, cases, buf);
        }
    }
    bool eq32(uint32_t orig, uint32_t mine, const char* what) {
        ++cases;
        if (orig == mine) return true;
        fail("%s: original=0x%08X mine=0x%08X", what, orig, mine);
        return false;
    }
    bool eqF(float orig, float mine, const char* what, double tol = 1e-5) {
        ++cases;
        if (std::isnan(orig) && std::isnan(mine)) return true;
        if (orig == mine) return true;                             // also equal infinities (inf - inf below would be NaN)
        const double err = std::fabs((double)orig - (double)mine) / (1.0 + std::fabs((double)orig));
        if (err > worst) worst = err;
        if (err <= tol) return true;
        fail("%s: original=%.9g mine=%.9g", what, orig, mine);
        return false;
    }
    bool eqMem(const void* orig, const void* mine, size_t n, const char* what) {
        ++cases;
        const uint8_t* a = (const uint8_t*)orig; const uint8_t* b = (const uint8_t*)mine;
        for (size_t i = 0; i < n; ++i)
            if (a[i] != b[i]) { fail("%s: first difference at +0x%zX original=%02X mine=%02X", what, i, a[i], b[i]); return false; }
        return true;
    }
    template <class T> bool same(T& twin, const char* what) { return eqMem(twin.a, twin.b, sizeof twin.a, what); }
    // The call logs recorded by the vtable mocks (see MockEnv below) of the original run and of ours must be identical.
    bool eqLog(const std::vector<uint32_t>& orig, const std::vector<uint32_t>& mine, const char* what = "mock call log") {
        ++cases;
        const size_t n = orig.size() < mine.size() ? orig.size() : mine.size();
        for (size_t i = 0; i < n; ++i)
            if (orig[i] != mine[i]) { fail("%s: first difference at entry %zu original=0x%08X mine=0x%08X (of %zu / %zu entries)", what, i, orig[i], mine[i], orig.size(), mine.size()); return false; }
        if (orig.size() != mine.size()) { fail("%s: original made %zu log entries, mine %zu", what, orig.size(), mine.size()); return false; }
        return true;
    }
};

// Two identical byte blobs: the original works on `a`, our reimplementation on `b`; afterwards they must still be identical.
template <size_t N> struct Twin {
    alignas(16) uint8_t a[N];
    alignas(16) uint8_t b[N];
    void fill(Rng& r) { for (size_t i = 0; i < N; ++i) a[i] = b[i] = (uint8_t)r.u32(); }
    void zero()       { memset(a, 0, N); memset(b, 0, N); }
    void set8 (size_t off, uint8_t v)  { a[off] = b[off] = v; }
    void set32(size_t off, uint32_t v) { memcpy(a + off, &v, 4); memcpy(b + off, &v, 4); }
    void setF (size_t off, float v)    { memcpy(a + off, &v, 4); memcpy(b + off, &v, 4); }
    uint32_t get32a(size_t off) const  { uint32_t v; memcpy(&v, a + off, 4); return v; }
    uint32_t get32b(size_t off) const  { uint32_t v; memcpy(&v, b + off, 4); return v; }
    // store a pointer to `sub`'s own copy in each side (original -> sub.a, ours -> sub.b)
    template <class S> void link(size_t off, S& sub) { uint32_t pa = (uint32_t)(uintptr_t)sub.a, pb = (uint32_t)(uintptr_t)sub.b; memcpy(a + off, &pa, 4); memcpy(b + off, &pb, 4); }
};

// ---- helpers for hand-built mock objects ----------------------------------------------------------------------------------
inline void     fill(Rng& r, void* p, size_t n) { for (size_t i = 0; i < n; ++i) ((uint8_t*)p)[i] = (uint8_t)r.u32(); }
inline uint32_t get32(const void* base, size_t off) { uint32_t v; memcpy(&v, (const uint8_t*)base + off, 4); return v; }
inline void     put32(void* base, size_t off, uint32_t v) { memcpy((uint8_t*)base + off, &v, 4); }
inline void     putp(void* base, size_t off, const void* ptr) { put32(base, off, (uint32_t)(uintptr_t)ptr); }   // 32-bit pointer field
inline void     putF(void* base, size_t off, float v) { memcpy((uint8_t*)base + off, &v, 4); }
// Float bit patterns that exercise comparisons: zeros, +-1, denormal, huge, quiet NaN, signalling NaN, infinities, or random bits.
inline uint32_t specialF32(Rng& r) {
    static const uint32_t k[] = {0x00000000, 0x80000000, 0x3F800000, 0xBF800000, 0x00000001, 0x7F7FFFFF, 0x7FC00000, 0x7FA00000, 0xFFA00000,
                                 0x7F800000, 0xFF800000, 0x40000000, 0x3F000000};
    const uint32_t x = r.u32();
    return (x & 3) == 0 ? r.u32() : k[(x >> 2) % (sizeof k / sizeof k[0])];
}

// Like specialF32 but without signalling NaNs. For chains of several x87 operations: the x87 picks the QNaN operand when an SNaN memory operand meets a
// QNaN, but converting a float to double first quiets the SNaN early and changes which payload wins. That corner is not reproducible from C++.
inline uint32_t specialF32q(Rng& r) {
    for (;;) {
        const uint32_t v = specialF32(r);
        const bool nan = (v & 0x7F800000u) == 0x7F800000u && (v & 0x007FFFFFu) != 0;
        if (!nan || (v & 0x00400000u)) return v;
    }
}

// Turn a signalling NaN float at base+off into a quiet one (leaves every other value alone): random fill can produce them in fields that a test
// did not set explicitly (see specialF32q).
inline void quietF32(void* base, size_t off) {
    uint32_t v = get32(base, off);
    if ((v & 0x7F800000u) == 0x7F800000u && (v & 0x007FFFFFu) != 0) put32(base, off, v | 0x00400000u);
}

// Snapshot-based differential run on ONE set of mock objects (so pointer fields, aliasing and returned pointers are identical for both):
//   sc.add(block, size) for every mock block;  sc.save();  run the ORIGINAL;  sc.keepOrig();  run OURS;  sc.compare(c, "post-state");
//
// GLOBAL FIXTURES (tools/lab_globals_task.md): the lab maps the exe at the game's own addresses, so a global `0x006A8C64` is the same memory for the original and for
// the reimplementation (h2::g<T>(0x006A8C64)). A global is just another region of the Scene, so it is snapshotted, restored between the two runs and compared like a block:
//   sc.global(0x006AB7F8, 8);                       declare a global (it is a region now); sc.randomizeGlobals(c.rng) fills every declared one with random bytes
//   sc.setG<uint32_t>(0x006AB7F8, 0);               set one to a chosen value (boundary values for the branches)
//   sc.globalPtr(0x006A8C64, sysif, sizeof sysif);  the global holds a POINTER: store &sysif in it and add the mock object `sysif` as a region (null block = null pointer)
// Every declared global is listed in the LABGLOB line; tools/lab_run.py fails a function whose ORIGINAL touches a global (static scan) that the test did not declare, and
// Scene arms an access hook around our run, so a reimplementation touching an undeclared global fails the test. Initial values are restored after each test.
extern Ctx* g_cur;
inline std::map<uint32_t, uint8_t>& GlobalBaseline() { static std::map<uint32_t, uint8_t> m; return m; }   // pristine image bytes of every declared global, restored after the test
struct Scene {
    struct R { uint8_t* p; size_t n; uint32_t g; bool ptr; };    // g = address of a global fixture (0 for a mock block); ptr: holds an object pointer (not randomised)
    std::vector<R> regions;
    std::vector<uint8_t> pre, post;
    void add(void* p, size_t n) { regions.push_back({(uint8_t*)p, n, 0, false}); }
    void clear() { regions.clear(); }
    ~Scene() { disarm(); }

    // ---- global fixtures
    void global(uint32_t addr, size_t n = 4) {
        for (const R& r : regions) if (r.g == addr) return;
        auto& base = GlobalBaseline();
        for (size_t i = 0; i < n; ++i) if (!base.count(addr + i)) base[addr + i] = *(const uint8_t*)(uintptr_t)(addr + i);
        regions.push_back({(uint8_t*)(uintptr_t)addr, n, addr, false});
        if (g_cur) g_cur->globals.push_back({addr, (uint32_t)n});
    }
    void globalPtr(uint32_t addr, void* block, size_t n) {
        global(addr, 4);
        for (R& r : regions) if (r.g == addr && !r.ptr) { r.ptr = true; if (g_cur) g_cur->ptrGlobals.push_back(addr); }
        uint32_t v = (uint32_t)(uintptr_t)block;
        memcpy((void*)(uintptr_t)addr, &v, 4);
        if (block && n) { bool have = false; for (const R& r : regions) have |= (r.p == (uint8_t*)block); if (!have) add(block, n); }   // n = 0: the block is part of another region
    }
    void randomizeGlobals(Rng& rng) { for (const R& r : regions) if (r.g && !r.ptr) fill(rng, r.p, r.n); }
    template <class T> void setG(uint32_t addr, T v) {
        bool ok = false;
        for (const R& r : regions) if (r.g && addr >= r.g && addr + sizeof(T) <= r.g + r.n) ok = true;
        if (!ok && g_cur) g_cur->fail("setG %08X: not a declared global fixture", addr);
        memcpy((void*)(uintptr_t)addr, &v, sizeof v);
    }
    template <class T> T getG(uint32_t addr) const { T v; memcpy(&v, (const void*)(uintptr_t)addr, sizeof v); return v; }

    static inline Scene* s_active = nullptr;                     // armed from keepOrig() to compare(): the run of OUR code
    static void touchHook(uintptr_t a, unsigned n, bool w) { if (s_active) s_active->checkTouch(a, n, w); }
    static bool inData(uintptr_t a) {                            // the exe's .data/.bss (mapped at the game's addresses); .rdata constants are real and need no fixture
        static uintptr_t lo = 0, hi = 0;
        if (!lo) {
            const uint8_t* base = (const uint8_t*)(uintptr_t)0x00400000;
            const IMAGE_NT_HEADERS32* nt = (const IMAGE_NT_HEADERS32*)(base + ((const IMAGE_DOS_HEADER*)base)->e_lfanew);
            const IMAGE_SECTION_HEADER* s = IMAGE_FIRST_SECTION(nt);
            for (int i = 0; i < nt->FileHeader.NumberOfSections; ++i)
                if (memcmp(s[i].Name, ".data", 6) == 0) { lo = 0x00400000 + s[i].VirtualAddress; hi = lo + (s[i].Misc.VirtualSize > s[i].SizeOfRawData ? s[i].Misc.VirtualSize : s[i].SizeOfRawData); }
            if (!lo) lo = hi = 1;
        }
        return a >= lo && a < hi;
    }
    void checkTouch(uintptr_t a, unsigned n, bool w) {
        if (!inData(a)) return;
        for (const R& r : regions) if (r.g && a >= r.g && a + n <= r.g + r.n) return;
        if (g_cur) g_cur->fail("the reimplementation %s global %08X (%u bytes) that the test did not declare (Scene::global)", w ? "wrote" : "read", (unsigned)a, n);
    }
    void arm() { s_active = this; ::h2::g_labGlobalHook = &Scene::touchHook; }
    void disarm() { if (s_active == this) { s_active = nullptr; ::h2::g_labGlobalHook = nullptr; } }

    void save() { pre.clear(); for (const R& r : regions) pre.insert(pre.end(), r.p, r.p + r.n); }
    void restore() { size_t o = 0; for (const R& r : regions) { memcpy(r.p, pre.data() + o, r.n); o += r.n; } }
    void keepOrig() { post.clear(); for (const R& r : regions) post.insert(post.end(), r.p, r.p + r.n); restore(); arm(); }
    bool compare(Ctx& c, const char* what) {
        disarm();
        ++c.cases;
        size_t o = 0, idx = 0;
        for (const R& r : regions) {
            for (size_t i = 0; i < r.n; ++i)
                if (r.p[i] != post[o + i]) {
                    if (r.g) c.fail("%s: GLOBAL %08X +0x%zX original=%02X mine=%02X", what, (unsigned)r.g, i, post[o + i], r.p[i]);
                    else c.fail("%s: block %zu +0x%zX original=%02X mine=%02X", what, idx, i, post[o + i], r.p[i]);
                    return false;
                }
            o += r.n; ++idx;
        }
        return true;
    }
};

// Called by the runner after every test: print the declared globals (LABGLOB) and put the image's globals back to their pristine values for the next test.
inline void EndTestGlobals(Ctx& c) {
    if (!c.globals.empty()) {
        printf("LABGLOB %08X", c.addr);
        for (const auto& g : c.globals) {
            bool p = false;
            for (uint32_t q : c.ptrGlobals) p |= (q == g.first);
            printf(" %08X:%u%s", g.first, g.second, p ? ":P" : "");
        }
        puts("");
    }
    for (const auto& kv : GlobalBaseline()) *(uint8_t*)(uintptr_t)kv.first = kv.second;
    GlobalBaseline().clear();
    ::h2::g_labGlobalHook = nullptr;
    Scene::s_active = nullptr;
}

// ---- runner interface (implemented in tests/fnlab.cpp) ---------------------------------------------------------------------
struct Test { uint32_t addr, size; const char* name; void (*fn)(Ctx&); };
std::vector<Test>& Registry();
struct Registrar { Registrar(uint32_t addr, uint32_t size, const char* name, void (*fn)(Ctx&)) { Registry().push_back({addr, size, name, fn}); } };

void TraceOn();
void TraceOff();
void TraceMineOn();
uint32_t X87Tags();

// Run `f` (a call of OUR reimplementation) single-stepped: the step handler keeps a shadow call stack and fails the test when any function
// of ours returns with EBX / ESI / EDI / EBP different from their values at its entry (a stack overwrite of a saved register, an asm block
// that clobbers one). The return value, the mock log and the post-state cannot see that; the game crashes on it (ZPlayer_vf352, 2026-11-04).
template <class F> auto Mine(Ctx& c, bool traced, F&& f) -> decltype(f()) {
    if (traced) {
        ++c.tracedMine;
        TraceMineOn();
        if constexpr (std::is_void_v<decltype(f())>) { f(); TraceOff(); return; }
        else { auto r = f(); TraceOff(); return r; }
    }
    return f();
}

// Run `f` (a call of the ORIGINAL function) under instruction tracing for the first cases of a test, plain afterwards.
template <class F> auto Orig(Ctx& c, F&& f) -> decltype(f()) {
    if (c.traced < 3000) {
        ++c.traced;
        TraceOn();
        if constexpr (std::is_void_v<decltype(f())>) { f(); TraceOff(); return; }
        else { auto r = f(); TraceOff(); return r; }
    }
    return f();
}

// ---- vtable mocks -----------------------------------------------------------------------------------------------------------
// A mock object is a block whose dword 0 points at a MockVT (put it there with putp(obj, 0, vt.slot)). Each mock slot is a
// `__fastcall R fn(void* self, void* /*edx*/, <stack args>)` function (same stack layout and callee clean-up as a __thiscall method)
// that calls rec(slot, self, args...) and returns a scripted value (ret32() / retF()). The original and our version run with the
// same seed, so they get the same return values; their call logs (slot, this, every argument) must then be identical.
struct MockEnv {
    std::vector<uint32_t> log;
    Rng ret{1};
    // Pre-size the log: a heap growth (a syscall) inside the single-stepped original kills the host silently with 0x80000004.
    void reset(uint32_t seed) { log.clear(); if (log.capacity() < (1u << 16)) log.reserve(1u << 16); ret = Rng(seed); }
};
inline MockEnv g_env;

template <class T> inline uint32_t u32Of(T v) {
    if constexpr (std::is_floating_point_v<T>) { const float f = (float)v; uint32_t u; memcpy(&u, &f, 4); return u; }
    else if constexpr (std::is_pointer_v<T>) return (uint32_t)(uintptr_t)v;
    else return (uint32_t)v;
}
template <class... A> inline void rec(uint32_t slot, const void* self, A... a) {
    g_env.log.push_back(slot);
    g_env.log.push_back(u32Of(self));
    (g_env.log.push_back(u32Of(a)), ...);
}
inline uint32_t ret32() { return g_env.ret.u32(); }
inline uint32_t retBool() { return g_env.ret.u32() & 1; }
inline float    retF() { return g_env.ret.f(-50.0f, 50.0f); }
inline void __fastcall TrapSlot(void* self, void*) { rec(0xBAD0BAD0u, self); }   // an unmocked slot was called: shows up in the log

// REFTAB-family list iterator (RefRun, 12 bytes; docs/ENGINE_NOTES.md "REFTAB iterator widths"). The real methods write through the iterator pointer:
// slot 18 0x005AE270 [it]=head [it+4]=0 [it+8]=1 (12 bytes); slot 19 0x005AE2A0 [it]=tail [it+4] [it+8]=-1 (12); slot 21 0x005AE2F0 (and slot 20
// 0x005AE2D0 through it) reads [it] / [it+4], writes [it] and [it+4] (8). LINKREFTAB: slot 18 / 19 write 8, slot 20 / 21 write 4. A list mock must
// write as many bytes through the pointer as the real callee (an iterator declared too small is then overrun in the lab as in the game), and
// refRunSeen() logs the two upper dwords a slot 20 / 21 mock finds: in the original they are what the previous list call left there.
// FrameWatch(true) at the start of a test: while our code is stepped (the register-check cases), RefRunOverlap(it) fails the test with "RefRun
// overrun" when our own code wrote one of the iterator's upper 8 bytes (the buffer is too small and they are our data); refRunInit then writes only
// the first dword so that the case runs to its end and the mismatch is reported instead of a crash (tests/fnlab.cpp, round r1226a).
void FrameWatch(bool on);
bool RefRunOverlap(const void* it);
inline void refRunInit(void* it, uint32_t head) { if (RefRunOverlap(it)) { put32(it, 0, head); return; } const uint32_t v[3] = {head, 0u, 1u}; memcpy(it, v, 12); }
inline void refRunNext(void* it, uint32_t node, uint32_t idx) { const uint32_t v[2] = {node, idx}; memcpy(it, v, 8); }
inline void refRunSeen(const void* it) { uint32_t v[2]; memcpy(v, static_cast<const uint8_t*>(it) + 4, 8); g_env.log.push_back(v[0]); g_env.log.push_back(v[1]); }

struct MockVT {
    void* slot[512];
    MockVT() { for (auto& s : slot) s = (void*)&TrapSlot; }
    void set(unsigned i, void* fn) { slot[i] = fn; }
};

// Objects a mock method may return (set by the test before Both(); nullptr entries make "returns null" cases).
inline std::vector<void*> g_retPtrs;
inline void* retPtr() { return g_retPtrs.empty() ? nullptr : g_retPtrs[g_env.ret.u32() % g_retPtrs.size()]; }

// Ready-made mock methods: `A...` are the 4-byte stack arguments of the real method (the mock pops them like the callee would, `RET 4*n`).
//   MockVoid  -> no result            MockU32  -> a random 32-bit value in EAX     MockZ -> 0 half of the time, else a random non-zero value          MockBool -> AL = 0/1, upper EAX bits random junk
//   MockF32   -> a random float in ST0  MockPtr -> a pointer from g_retPtrs (or null)   MockOne  -> a bool returned as a full EAX of exactly 0 or 1
// Usage:  vt.set(144, (void*)&lab::MockPtr<144, const void*, uint32_t>::fn);
template <unsigned SLOT, class... A> struct MockVoid { static void     __fastcall fn(void* self, void*, A... a) { rec(SLOT, self, a...); } };
template <unsigned SLOT, class... A> struct MockU32  { static uint32_t __fastcall fn(void* self, void*, A... a) { rec(SLOT, self, a...); return ret32(); } };
template <unsigned SLOT, class... A> struct MockOne  { static uint32_t __fastcall fn(void* self, void*, A... a) { rec(SLOT, self, a...); return retBool(); } };
template <unsigned SLOT, class... A> struct MockBool { static uint32_t __fastcall fn(void* self, void*, A... a) { rec(SLOT, self, a...); return (ret32() & 0xFFFFFF00u) | retBool(); } };
template <unsigned SLOT, class... A> struct MockZ    { static uint32_t __fastcall fn(void* self, void*, A... a) { rec(SLOT, self, a...); const uint32_t r = ret32(); return (r & 1) ? (r | 2) : 0u; } };   // zero about half of the time, else non-zero
// Stream-style mocks: (pointer, byte count). MockBytesOut logs the bytes the pointer refers to (a function that passes the address of its own stack
// argument must be compared by value, not by address); MockBytesIn fills those bytes with scripted data and logs the pointer (a caller's buffer).
template <unsigned SLOT> struct MockBytesOut {
    static uint32_t __fastcall fn(void* self, void*, const void* p, uint32_t n) {
        rec(SLOT, self, n);
        for (uint32_t i = 0; i < n && i < 64; ++i) g_env.log.push_back(static_cast<const uint8_t*>(p)[i]);
        return ret32();
    }
};
// Like MockBytesOut but the pointer is the caller's own buffer (not an address inside the callee's stack), so it is logged as well.
template <unsigned SLOT> struct MockPtrBytesOut {
    static uint32_t __fastcall fn(void* self, void*, const void* p, uint32_t n) {
        rec(SLOT, self, p, n);
        for (uint32_t i = 0; i < n && i < 64; ++i) g_env.log.push_back(static_cast<const uint8_t*>(p)[i]);
        return ret32();
    }
};
template <unsigned SLOT> struct MockBytesIn {
    static uint32_t __fastcall fn(void* self, void*, void* p, uint32_t n) {
        rec(SLOT, self, p, n);
        for (uint32_t i = 0; i < n && i < 64; ++i) static_cast<uint8_t*>(p)[i] = static_cast<uint8_t>(ret32());
        return ret32();
    }
};
template <unsigned SLOT, class... A> struct MockF32  { static float    __fastcall fn(void* self, void*, A... a) { rec(SLOT, self, a...); return retF(); } };
template <unsigned SLOT, class... A> struct MockPtr  { static void*    __fastcall fn(void* self, void*, A... a) { rec(SLOT, self, a...); return retPtr(); } };

template <class T> inline bool eqRet(Ctx& c, T o, T m, uint32_t mask) {
    if constexpr (std::is_floating_point_v<T>) return c.eqF((float)o, (float)m, "return");
    else return c.eq32((uint32_t)o & mask, (uint32_t)m & mask, "return");
}

// Run the ORIGINAL (traced) and then OURS on the same Scene with the same mock seed; compare the return value (masked with `retMask`, e.g. 0xFF
// for a bool in AL; floats with eqF), the mock call logs and the post-state of every block of the Scene. Both lambdas return the same type.
template <class FO, class FM> bool Both(Ctx& c, Scene& sc, uint32_t seed, FO&& orig, FM&& mine, uint32_t retMask = 0xFFFFFFFFu) {
    using R = decltype(orig());
    sc.save();
    g_env.reset(seed);
    const bool traced = c.traced < 3000;          // the cases whose original is single-stepped: ours is single-stepped as well (register check)
    const uint32_t tag0 = X87Tags();
    uint32_t tagO, tagM;
    if constexpr (std::is_void_v<R>) {
        Orig(c, orig);
        tagO = X87Tags();
        const std::vector<uint32_t> logO = g_env.log;
        sc.keepOrig();
        g_env.reset(seed);
        Mine(c, traced, mine);
        tagM = X87Tags();
        c.eqLog(logO, g_env.log);
    } else {
        const R o = Orig(c, orig);
        tagO = X87Tags();
        const std::vector<uint32_t> logO = g_env.log;
        sc.keepOrig();
        g_env.reset(seed);
        const R m = static_cast<R>(Mine(c, traced, mine));
        tagM = X87Tags();
        eqRet(c, o, m, retMask);
        c.eqLog(logO, g_env.log);
    }
    // x87 register stack: when the original left it as it found it, ours must too (a leaked or over-popped ST slot overflows the stack later in the game).
    if (tagO == tag0 && tagM != tagO) c.fail("x87 stack: tag word %04X before, %04X after the original, %04X after ours", tag0, tagO, tagM);
    return sc.compare(c, "post-state");
}

} // namespace lab

#define LAB_TEST(ADDR, SIZE, NAME)                                                       \
    static void NAME##_lab(::lab::Ctx& c);                                               \
    static ::lab::Registrar NAME##_lab_reg((ADDR), (SIZE), #NAME, NAME##_lab);           \
    static void NAME##_lab(::lab::Ctx& c)

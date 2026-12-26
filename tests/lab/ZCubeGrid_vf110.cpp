// Differential test: ZCubeGrid_vf110 (0x00438BA0, RET 4) against the original code.
// Mocked (callmock.h): 0x005C07E0 (stream size: returns the scripted size and writes the pointer to the scripted data block through its pointer argument), 0x004DFA10 (cdecl allocator, NAKED:
// logs the ENTRY EAX and the size, returns the allocation block; may rewrite [this+0x40] = the count that the copy and the loop re-read), 0x005BF900 (naked pass-through: returns
// (ENTRY EAX & 0xFFFFFF00) | 0xFF half of the time, otherwise a random full EAX; the full EAX is compared, so the preload (ECX = stream, EAX = [this+0x3C]) is checked; ENTRY EAX is logged).
// REAL in both runs: 0x0047E340 (bare RET 4), 0x005C1EF0 (scale), 0x005C2610 / 0x005C25D0 (register-argument min / max of two float triples; x87 compares).
// Scenarios: size <= 0 with and without an existing table (default 1-cell table is built when [this+0x3C] == 0); size > 0 with a header whose first dword is non-zero (N = (size-0x20)/0x7C via the
// original's magic division, sizes with every remainder incl. 0 and 0x7B; table allocated and copied) and zero (the existing table [this+0x3C] / count [this+0x40] are used); cell records with
// negative flag bytes are skipped (the first record is always processed: the original reads UNINITIALISED stack when no record is, which cannot be compared); floats: finite, NaN, inf, huge.
// Run at FNLAB_PC=24, 53, 64.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCubeGrid_vf110.cpp"

namespace {
uint8_t* g_self;
uint8_t* g_data;
uint8_t* g_alloc;
int32_t g_size;
int g_flags;

uint32_t __fastcall M5C07E0(void* self, void*, uint32_t* outp) {
    lab::rec(0x005C07E0u, self);
    *outp = (uint32_t)(uintptr_t)g_data;
    return (uint32_t)g_size;
}
uint32_t __cdecl H4DFA10(uint32_t eaxIn, uint32_t size) {
    lab::rec(0x004DFA10u, nullptr, eaxIn, size);
    if (g_flags & 1) lab::put32(g_self, 0x40, lab::ret32() % 6u + 1u);
    lab::ret32();
    return (uint32_t)(uintptr_t)g_alloc;
}
__declspec(naked) void M4DFA10() {                            // cdecl, one stack argument
    __asm {
        push dword ptr [esp + 4]
        push eax
        call H4DFA10
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H5BF900(void* ecxv, uint32_t eaxIn) {
    lab::rec(0x005BF900u, ecxv, eaxIn);
    const uint32_t r = lab::ret32();
    if (r & 1) return (eaxIn & 0xFFFFFF00u) | 0xFFu;
    return lab::ret32();
}
__declspec(naked) void M5BF900() {                            // thiscall, no stack arguments
    __asm {
        push eax
        push ecx
        call H5BF900
        add  esp, 8
        ret
    }
}
uint32_t pickFloat(lab::Rng& r) {
    if (r.below(10) == 0) return lab::specialF32q(r);
    const float f = r.f(-100.0f, 100.0f);
    uint32_t b; memcpy(&b, &f, 4); return b;
}
void fillRecords(lab::Rng& r, uint8_t* recs, uint32_t n) {
    for (uint32_t i = 0; i < n; ++i) {
        uint8_t* rec = recs + 0x7C * i;
        lab::fill(r, rec, 0x7C);
        rec[2] = (i == 0) ? (uint8_t)(r.u32() & 0x7F) : (uint8_t)r.u32();                    // record 0 is always processed
        for (int k = 0; k < 3; ++k) lab::put32(rec, 0x10 + 4 * k, pickFloat(r));
        for (int k = 0; k < 24; ++k) lab::put32(rec, 0x1C + 4 * k, pickFloat(r));
    }
}
} // namespace

LAB_TEST(0x00438BA0, 735, ZCubeGrid_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00438BA0;
    lab::CallMocks cm;
    cm.mock(0x005C07E0, (void*)&M5C07E0);
    cm.mock(0x004DFA10, (void*)&M4DFA10);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.sites({0x00438BB9, 0x00438C11, 0x00438DE6, 0x00438E71});
    if (!cm.ok()) c.fail("call mock setup failed");

    alignas(16) uint8_t self[0x80], stream[0x20], data[0x20 + 0x7C * 8], alloc[0x7C * 8], pre[0x7C * 6];
    lab::Scene sc;
    sc.add(self, sizeof self); sc.add(stream, sizeof stream); sc.add(data, sizeof data); sc.add(alloc, sizeof alloc); sc.add(pre, sizeof pre);
    g_self = self; g_data = data; g_alloc = alloc;
    for (int i = 0; i < 9000; ++i) {
        lab::fill(c.rng, self, sizeof self); lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, data, sizeof data); lab::fill(c.rng, alloc, sizeof alloc); lab::fill(c.rng, pre, sizeof pre);
        for (int k = 0; k < 8; ++k) lab::put32(data, 4 * k, c.rng.u32());
        g_flags = c.rng.below(4) == 0 ? 1 : 0;
        const uint32_t kind = c.rng.below(100);
        if (kind < 20) {                                                   // size <= 0, no table: the default one-cell table
            static const int32_t sz[] = {0, -1, -100, (int32_t)0x80000000};
            g_size = sz[c.rng.below(4)];
            lab::put32(self, 0x3C, 0);
            g_flags = 0;
        } else if (kind < 30) {                                            // size <= 0 with an existing table
            g_size = -(int32_t)c.rng.below(50);
            lab::putp(self, 0x3C, pre);
            g_flags = 0;
        } else if (kind < 70) {                                            // size > 0, header with a non-zero first dword: allocate and copy N cells
            const uint32_t n = 1 + c.rng.below(5);
            static const uint32_t extra[] = {0, 1, 0x7B, 0x7C - 1};
            const uint32_t ex = c.rng.coin() ? extra[c.rng.below(4)] : c.rng.below(0x7C);
            g_size = (int32_t)(0x20 + 0x7C * n + ex);
            uint32_t d0 = c.rng.u32() | 1u;
            if (c.rng.below(4) == 0) d0 = 1;
            lab::put32(data, 0, d0);
            for (int k = 2; k < 8; ++k) lab::put32(data, 4 * k, pickFloat(c.rng));
            fillRecords(c.rng, data + 0x20, 6);
            if (g_flags & 1) { /* the count may change while allocating */ }
        } else {                                                            // size > 0, header's first dword zero: the existing table
            const uint32_t n0 = 1 + c.rng.below(5);
            g_size = (int32_t)(0x20 + c.rng.below(0x400));
            lab::put32(data, 0, 0);
            lab::putp(self, 0x3C, pre);
            lab::put32(self, 0x40, n0);
            fillRecords(c.rng, pre, 6);
            g_flags = 0;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZCubeGrid_vf110(self, nullptr, stream); });
    }
}

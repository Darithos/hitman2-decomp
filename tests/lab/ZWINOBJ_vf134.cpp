// Differential test: ZWINOBJ_vf134 (0x004B9A20) against the original code. Lab v2: the two direct calls to 0x0042BDC0 (stream->Put32(value)) are mocked, and the stream's
// vtable slot 4 (write(ptr, byteCount)) is mocked. The slot-4 mock logs the byte count and the bytes the pointer refers to (so the 8-byte stack local of the original and of
// ours are compared by VALUE: the two stack frames have different addresses) and the pointer itself whenever it is not a stack address.
//  * the mocks may change the count fields, the table pointers and swap the stream between two vtables, so a field read too early / not re-read shows up in the log;
//  * the slot-4 mock is a naked function that sometimes returns WITHOUT writing EAX (EAX = the EAX it was entered with: for the LAST call that is this->0x38 * 4, which is what
//    the original returns in that case), so the full 32-bit EAX is compared;
//  * the entry table holds `entry[i].second - this->0x30` differences around the multiples of 40 and the 32-bit extremes, to drive the signed divide by 40 (imul 0x66666667).
#include "lab.h"
#include "callmock.h"
#include <intrin.h>
#include "../../src/ui/ZWINOBJ_vf134.cpp"

namespace {
alignas(16) uint8_t g_self[0x60];                       // the object (only the fields up to 0x40 are used by the function)
alignas(16) uint8_t g_stream[0x20];
alignas(16) uint8_t g_rec[2][320];                      // record tables (this->0x30), count*40 bytes at most 5 records, 64 are logged
alignas(16) uint8_t g_tab[2][64];                       // entry tables (this->0x40), 8 bytes per entry, 8 entries
alignas(16) uint8_t g_idx[2][64];                       // index tables (this->0x3C)
lab::MockVT g_vtStreamA, g_vtStreamB;                   // two stream vtables: the mocks swap between them, so a vtable read too early is caught

void mutate() {                                         // a mock changes the object behind the function's back
    const uint32_t r = lab::ret32();
    if (r & 1) lab::put32(g_self, 0x38, (r >> 1) % 5);                                       // loop bound 0..4
    if (r & 0x10) lab::putp(g_self, 0x40, g_tab[(r >> 5) & 1]);                              // another entry table
    if ((r & 0x300) == 0x300) lab::putp(g_self, 0x30, g_rec[(r >> 10) & 1]);                 // another record table (rarely: it shifts every difference)
    if (r & 0x1000) lab::putp(g_self, 0x3C, g_idx[(r >> 13) & 1]);                           // another index table
    if (lab::ret32() & 1) lab::putp(g_stream, 0, (lab::ret32() & 1) ? g_vtStreamA.slot : g_vtStreamB.slot);
}
uint32_t __fastcall M42BDC0(void* stream, void*, uint32_t v) {
    lab::rec(0x0042BDC0, stream, v);
    const uint32_t r = lab::ret32();
    if (r & 1) lab::put32(g_self, 0x34, (r & 2) ? ((r >> 2) % 6) : (r & 4 ? 0u : 0x06666668u));   // the count is RE-READ after this call
    mutate();
    return lab::ret32();
}
bool onStack(const void* p) {
    const intptr_t d = reinterpret_cast<intptr_t>(p) - reinterpret_cast<intptr_t>(_AddressOfReturnAddress());
    return d > -0x100000 && d < 0x100000;
}
uint32_t __cdecl H4(void* self, uint32_t eaxIn, uint32_t tag, const uint8_t* p, uint32_t n) {
    lab::rec(4 + tag, self, n);
    if (!onStack(p)) lab::g_env.log.push_back(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)));   // a table pointer: must be the same on both sides
    for (uint32_t i = 0; i < n && i < 64; ++i) lab::g_env.log.push_back(p[i]);
    const uint32_t r = lab::ret32();
    mutate();
    if (r & 1) return eaxIn;                            // returns without writing EAX
    return lab::ret32();
}
__declspec(naked) void M4A() {                          // __thiscall, two stack arguments (RET 8): H4(ecx, eax, tag, p, n)
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push 0
        push eax
        push ecx
        call H4
        add  esp, 20
        ret  8
    }
}
__declspec(naked) void M4B() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push 1000
        push eax
        push ecx
        call H4
        add  esp, 20
        ret  8
    }
}

uint32_t pickDiff(lab::Rng& r) {                        // a difference (entry.second - this->0x30) as a 32-bit pattern
    static const int32_t k[] = {0, 1, 39, 40, 41, 79, 80, 81, 119, 120, 121, 400, 1000000, 0x7FFFFFFF, 0x7FFFFFD8, 0x7FFFFFD7, 0x7FFFFFFE,
                                -1, -2, -39, -40, -41, -79, -80, -81, -120, -400, -1000000, (int32_t)0x80000000, (int32_t)0x80000001, (int32_t)0x80000027, (int32_t)0x80000028,
                                (int32_t)0x80000029, 0x66666667, 0x66666668, -0x66666667};
    const uint32_t x = r.u32();
    if ((x & 3) == 0) return r.u32();
    return static_cast<uint32_t>(k[(x >> 2) % (sizeof k / sizeof k[0])]);
}
} // namespace

LAB_TEST(0x004B9A20, 157, ZWINOBJ_vf134) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);       // RET 4; EAX: see the header of the reimplementation
    const Fn original = (Fn)0x004B9A20;
    g_vtStreamA.set(4, (void*)&M4A);
    g_vtStreamB.set(4, (void*)&M4B);
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&M42BDC0);
    cm.sites({0x004B9A31, 0x004B9A56});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_stream, sizeof g_stream);
    sc.add(g_rec, sizeof g_rec);
    sc.add(g_tab, sizeof g_tab);
    sc.add(g_idx, sizeof g_idx);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_stream, sizeof g_stream);
        lab::fill(c.rng, g_rec, sizeof g_rec);
        lab::fill(c.rng, g_tab, sizeof g_tab);
        lab::fill(c.rng, g_idx, sizeof g_idx);
        const uint32_t rp = c.rng.u32() & 1;
        lab::putp(g_self, 0x30, g_rec[rp]);
        lab::putp(g_self, 0x3C, g_idx[c.rng.u32() & 1]);
        const uint32_t tp = c.rng.u32() & 1;
        lab::putp(g_self, 0x40, g_tab[tp]);
        const uint32_t sel = c.rng.u32();
        lab::put32(g_self, 0x34, (sel & 7) == 0 ? 0u : (sel & 7) == 1 ? 0x80000000u : (sel & 7) == 2 ? 0x06666668u : (sel & 7) == 3 ? 0xFFFFFFFFu : 1u + ((sel >> 3) % 5));
        lab::put32(g_self, 0x38, ((sel >> 8) & 7) == 0 ? 0u : ((sel >> 8) % 5));
        // entry tables: second dword = this->0x30 + difference (the difference table above), first dword random
        for (int t = 0; t < 2; ++t)
            for (int e = 0; e < 8; ++e) lab::put32(g_tab[t], e * 8 + 4, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(g_rec[rp])) + pickDiff(c.rng));
        lab::putp(g_stream, 0, c.rng.coin() ? g_vtStreamA.slot : g_vtStreamB.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, g_stream); }, [&] { return h2::impl::ZWINOBJ_vf134(g_self, nullptr, g_stream); });
    }
}

// Differential test: CCutSequenceList_FrameUpdate (0x00492DF0, CCutSequenceList::FrameUpdate, 1,031 bytes) against the original code. Function over 1,000 bytes:
// three path-group blocks of the one address (docs/FNLAB.md, last section); tools/lab_run.py merges their verdicts, cases and coverage.
//   _p1  the early exit (byte[0xC8] == 0) and the two sequence loops (activate / deactivate: counts -1..6, flags, data floats at the boundary of T, null results);
//        event loop skipped ([0x110] = INT_MAX), byte[0xC3] != 0: the exit whose EAX carries the x87 status word, or the tail.
//   _p2  the event-list loop: [0x110] < T, both branches ([0x100] null / not), every result shape of LINKREFTAB slots 21 / 31 (null, a ref with an object, an empty ref),
//        GetFrameNr results below / above T and its entry EAX passed through; the sequence loops are skipped (count <= 0).
//   _p3  the input / state part: byte[0xC3] == 0, the four CheckAction calls (short-circuit), every state of [0xD0] with and without "drop", the cancel message, the tail,
//        CleanUp, and the end compare at T + 1.0 (equal, neighbours, NaN, infinities).
// Every block has the same fixtures (all mocks registered, g_pSysInterface declared); only the boundary values differ.
// Mocked direct callees (RET n read in each target's asm, all __thiscall, MockXxx logs ECX): 0x00491CF0 (RET 4), 0x00491D80 (RET 4, returns a data block or null), 0x00491E00
// (RET 4), 0x00492190 (RET 8), 0x00492C50 (RET), 0x00424310 (RET 4), 0x004206E0 (RET 0x10), 0x00409570 (RET 8). Not mocked (run for real on both sides): _allmul 0x005A2380,
// _allshr 0x005A2350, _ftol 0x005A145C. Virtual: list at this+0xD4 slots 18 (writes the 12-byte RefRun, logs no stack address), 21 (logs the RefRun bytes), 31 (RET 4 each);
// ZInputActions slot 14 (RET 8, AL with junk above); event slots 35 (RET 8) and 33 (RET, naked: returns its ENTRY EAX half of the time); geom slots 71 (RET 0xC) and
// 70 (RET 0xC, naked pass-through of the entry EAX half of the time).
// Global fixture: g_pSysInterface (0x006A8C64) -> lab::SysIf (+0x38 time, +0x98 engine, +0x1704 the input-actions block), declared in every block.
// EAX compared in full (entry EAX through lab::EaxThunk).
#include <cmath>
#include "lab.h"
#include "callmock.h"
#include "entry_eax.h"
#include "sysif.h"
#include "../../src/engine/CCutSequenceList_FrameUpdate.cpp"

namespace {
int g_left = 0;                 // list results left before slots 21 / 31 return null (bounds the event loop); reset before each side
bool g_allowEmpty = false;      // may slots 21 / 31 return a ref whose object is null (the original dereferences [0x100] unchecked on the next pass)
uint8_t* g_refs[3] = {};        // refs[0], refs[1] -> an event object; refs[2] -> null object

uint32_t pickRef() {
    const uint32_t r = lab::ret32();
    if (g_left <= 0) return 0;
    --g_left;
    switch (r % 4) {
        case 0: return 0;
        case 1: return (uint32_t)(uintptr_t)g_refs[0];
        case 2: return (uint32_t)(uintptr_t)g_refs[1];
        default: return (uint32_t)(uintptr_t)(g_allowEmpty ? g_refs[2] : g_refs[0]);
    }
}
uint32_t __fastcall M18(void* self, void*, uint8_t* run) {         // RunInitNxtRef(RefRun*): fill the whole 12-byte room, do not log the (stack) address
    lab::rec(18, self);
    for (int i = 0; i < 12; ++i) run[i] = (uint8_t)lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall M21(void* self, void*, const uint8_t* run) {   // RunNxtRefPtr(RefRun*): log the RefRun contents (same buffer?)
    lab::rec(21, self);
    for (int i = 0; i < 12; ++i) lab::g_env.log.push_back(run[i]);
    return pickRef();
}
uint32_t __fastcall M31(void* self, void*, uint32_t cur) {         // GetNextRefPtr(ref)
    lab::rec(31, self, cur);
    return pickRef();
}
uint32_t __cdecl H33(void* ecxv, uint32_t eaxIn) {
    lab::rec(33, ecxv);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;                                        // returns without writing EAX
    return (lab::ret32() % 7000u) - 1500u;                         // a frame number around T
}
__declspec(naked) void MEv33() {                                     // __thiscall, no stack args, plain RET
    __asm {
        push eax
        push ecx
        call H33
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H70(void* ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2, uint32_t a3) {
    lab::rec(70, ecxv, a1, a2, a3);
    const uint32_t r = lab::ret32();
    if (r & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void MGeom70() {                                   // __thiscall, 3 stack args, RET 0xC
    __asm {
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        push eax
        push ecx
        call H70
        add  esp, 20
        ret  12
    }
}

float timeOf(int32_t d) {
    const int32_t v = (int32_t)(((int64_t)d * 0x6400) >> 10);
    return (float)((double)v * 0.0009765625);
}
uint32_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
float nearF(lab::Rng& r, float t) {                                  // a float at the boundary of t
    switch (r.below(9)) {
        case 0: return t;
        case 1: return std::nextafterf(t, -INFINITY);
        case 2: return std::nextafterf(t, INFINITY);
        case 3: return t - 1.0f;
        case 4: return t + 1.0f;
        case 5: { const uint32_t q = 0x7FC00000u; float f; memcpy(&f, &q, 4); return f; }
        case 6: { const uint32_t s = lab::specialF32(r); float f; memcpy(&f, &s, 4); return f; }
        default: return r.f(t - 100.0f, t + 100.0f);
    }
}

enum Mode { P1_SEQUENCES, P2_EVENTS, P3_INPUT };

void FU_Run(lab::Ctx& c, Mode mode, int iterations) {
    lab::EaxThunk th(0x00492DF0);
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = th.as<Fn>();
    lab::CallMocks cm;
    cm.mock(0x00491CF0, (void*)&lab::MockZ<0x00491CF0, uint32_t>::fn);
    cm.mock(0x00491D80, (void*)&lab::MockPtr<0x00491D80, uint32_t>::fn);
    cm.mock(0x00491E00, (void*)&lab::MockU32<0x00491E00, uint32_t>::fn);
    cm.mock(0x00492190, (void*)&lab::MockU32<0x00492190, uint32_t, uint32_t>::fn);
    cm.mock(0x00492C50, (void*)&lab::MockU32<0x00492C50>::fn);
    cm.mock(0x00424310, (void*)&lab::MockU32<0x00424310, uint32_t>::fn);
    cm.mock(0x004206E0, (void*)&lab::MockU32<0x004206E0, uint32_t, uint32_t, uint32_t, uint32_t>::fn);
    cm.mock(0x00409570, (void*)&lab::MockU32<0x00409570, uint32_t, uint32_t>::fn);
    cm.sites({0x00492E53, 0x00492EB3, 0x00492E61, 0x00492EC1, 0x00492E86, 0x00492EEE, 0x0049300B, 0x004930D1, 0x004931A2, 0x004931D3, 0x004930F4,
              0x00493144, 0x0049315C, 0x00493174, 0x0049318B});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);

    alignas(16) static uint8_t self[0x180];
    alignas(16) static uint8_t flagsA[16], flagsB[16];
    alignas(16) static uint8_t data[4][16];
    alignas(16) static uint8_t refs[3][16];
    alignas(16) static uint8_t ev[2][0x40];
    alignas(16) static uint8_t geom[0x40];
    alignas(16) static uint8_t ia[0x40];
    static lab::MockVT listVt, evVt, geomVt, iaVt;
    listVt.set(18, (void*)&M18);
    listVt.set(21, (void*)&M21);
    listVt.set(31, (void*)&M31);
    evVt.set(33, (void*)&MEv33);
    evVt.set(35, (void*)&lab::MockU32<35, uint32_t, uint32_t>::fn);
    geomVt.set(70, (void*)&MGeom70);
    geomVt.set(71, (void*)&lab::MockU32<71, uint32_t, uint32_t, uint32_t>::fn);
    iaVt.set(14, (void*)&lab::MockBool<14, uint32_t, uint32_t>::fn);
    for (int k = 0; k < 3; ++k) g_refs[k] = refs[k];
    lab::g_retPtrs = {data[0], data[1], data[2], data[3], nullptr};

    static lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(flagsA, sizeof flagsA);
    sc.add(flagsB, sizeof flagsB);
    sc.add(data, sizeof data);
    sc.add(refs, sizeof refs);
    sc.add(ev, sizeof ev);
    sc.add(geom, sizeof geom);
    sc.add(ia, sizeof ia);
    sys.declare(sc);

    for (int it = 0; it < iterations; ++it) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, flagsA, sizeof flagsA);
        lab::fill(c.rng, flagsB, sizeof flagsB);
        lab::fill(c.rng, data, sizeof data);
        lab::fill(c.rng, refs, sizeof refs);
        lab::fill(c.rng, ev, sizeof ev);
        lab::fill(c.rng, geom, sizeof geom);
        lab::fill(c.rng, ia, sizeof ia);
        sys.fill(c.rng);
        lab::putp(sys.blk, 0x1704, ia);
        lab::putp(ia, 0, iaVt.slot);
        lab::putp(geom, 0, geomVt.slot);
        lab::putp(ev[0], 0, evVt.slot);
        lab::putp(ev[1], 0, evVt.slot);
        lab::putp(refs[0], 0, ev[0]);
        lab::putp(refs[1], 0, ev[1]);
        lab::put32(refs[2], 0, 0);
        lab::putp(self, 0x6E, geom);
        lab::putp(self, 0xBA, flagsA);
        lab::putp(self, 0xBE, flagsB);
        lab::putp(self, 0xD4, listVt.slot);
        for (int i = 0; i < 16; ++i) { if (c.rng.coin()) flagsA[i] = 0; if (c.rng.coin()) flagsB[i] = 0; }

        // the time: T = (sys+0x38 - this+0x104) * 25 / 1024
        int32_t d;
        if (mode == P2_EVENTS) d = (int32_t)c.rng.below(120000) - 1000;              // T in about [-25, 2900]: the event loop must end (see below)
        else d = c.rng.below(4) ? (int32_t)c.rng.below(400000) - 20000 : (int32_t)c.rng.u32();
        const uint32_t base = c.rng.u32();
        lab::put32(self, 0x104, base);
        lab::put32(sys.blk, 0x38, base + (uint32_t)d);
        const float T = timeOf(d);
        for (int k = 0; k < 4; ++k) { lab::putF(data[k], 0, nearF(c.rng, T)); lab::putF(data[k], 4, nearF(c.rng, T)); }

        self[0xC8] = (mode == P1_SEQUENCES && c.rng.below(4) == 0) ? 0 : (uint8_t)(c.rng.u32() | 1);
        self[0xC9] = c.rng.coin() ? 0 : (uint8_t)(c.rng.u32() | 1);
        self[0xC3] = (mode == P3_INPUT && c.rng.below(4) != 0) ? 0 : (uint8_t)(c.rng.u32() | 1);
        {
            const uint32_t s = c.rng.below(6);
            lab::put32(self, 0xD0, s < 4 ? s : (s == 4 ? 2u : c.rng.u32()));
        }

        // sequence loops
        if (mode == P1_SEQUENCES) lab::put32(self, 0x118, (uint32_t)((int32_t)c.rng.below(8) - 1));
        else lab::put32(self, 0x118, c.rng.coin() ? 0u : (0x80000000u | c.rng.u32()));

        // event loop
        g_allowEmpty = false;
        int left = 0;
        float f108;
        if (mode == P2_EVENTS) {
            const int32_t ti = (int32_t)std::floor(T);
            lab::put32(self, 0x110, (uint32_t)(c.rng.coin() ? ti - (int32_t)c.rng.below(3000) : ti - (int32_t)c.rng.below(3)));   // below T (or at it: then not entered)
            g_allowEmpty = c.rng.coin();
            f108 = g_allowEmpty ? c.rng.f(3000.0f, 50000.0f) : c.rng.f(-50000.0f, 50000.0f);   // ftol(f108 + 1000) >= T whenever an empty ref can come back
            left = (int)c.rng.below(6);
            const uint32_t s = c.rng.below(3);
            lab::put32(self, 0x100, s == 0 ? 0u : (uint32_t)(uintptr_t)refs[s - 1]);
        } else {
            lab::put32(self, 0x110, c.rng.below(8) ? 0x7FFFFFFFu : (uint32_t)(int32_t)std::ceil(T));
            const float e = T + 1.0f;
            switch (c.rng.below(7)) {
                case 0: f108 = e; break;
                case 1: f108 = std::nextafterf(e, -INFINITY); break;
                case 2: f108 = std::nextafterf(e, INFINITY); break;
                case 3: { const uint32_t q = 0x7FC00000u; memcpy(&f108, &q, 4); break; }
                case 4: f108 = c.rng.coin() ? INFINITY : -INFINITY; break;
                case 5: { const uint32_t s = lab::specialF32(c.rng); memcpy(&f108, &s, 4); break; }
                default: f108 = c.rng.f(e - 1000.0f, e + 1000.0f); break;
            }
        }
        lab::putF(self, 0x108, f108);

        const uint32_t k = c.rng.u32();
        th.set(k);
        lab::Both(c, sc, c.rng.u32(), [&] { g_left = left; return original(self); },
                  [&] { g_left = left; return h2::impl::CCutSequenceList_FrameUpdate(self, k); });
    }
    lab::g_retPtrs.clear();
}
} // namespace

LAB_TEST(0x00492DF0, 1031, CCutSequenceList_FrameUpdate_p1) { FU_Run(c, P1_SEQUENCES, 2500); }
LAB_TEST(0x00492DF0, 1031, CCutSequenceList_FrameUpdate_p2) { FU_Run(c, P2_EVENTS, 2500); }
LAB_TEST(0x00492DF0, 1031, CCutSequenceList_FrameUpdate_p3) { FU_Run(c, P3_INPUT, 2500); }

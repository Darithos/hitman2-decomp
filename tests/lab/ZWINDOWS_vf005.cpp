// Differential test: ZWINDOWS_vf005 (0x004BCBC0) against the original code. Global fixture: 0x006A8C64 (g_pSysInterface, sysif.h; +0x98 = ECX of the two GeomPtrToRef calls).
//   Mocked direct calls: 0x0043F0B0 (parent saver), 0x00424310 (GeomPtrToRef, RET 4, full random EAX that is pushed into the stream), 0x0042BDC0 / 0x0042BE00 (stream << int / byte, RET 4: log
//   the value). Mocked virtual calls: the three embedded containers this+0x1A0 / +0xC4 / +0x98 (slots 5 [no args], 18 / 20 / 21 [pointer to the 12-byte frame: the mock logs nothing about
//   the address and OVERWRITES all 12 bytes behind it; slot 20 writes a zero cursor 1/3 of the time, slot 21 returns a node pointer or null], 33 [float result]) and the stream (slot 4:
//   pointer into a node + 13, logs the 13 bytes behind it). Each object has TWO vtables with different log tags; obj3's variant B returns an 80-bit extended ST0 (random mantissa, exponents from
//   denormal to overflow, inf/qNaN) so the single FSTP rounding to float is checked (a double-rounding or a re-store would differ). Chaos in every mock: vtable pointers switched between the
//   variants (re-read before every call), g_pSysInterface switched to a second block, and the fields this+0x68 / 0x1D4 / 0x6C / 0x90 / 0x5F3..5 rewritten (they are read after earlier calls).
//   EAX is always 1 (compared in full); the unreachable this+0x98 == 0 path cannot be driven (documented in the source).
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/ui/ZWINDOWS_vf005.cpp"

namespace {
enum { kSelf = 0x640 };
alignas(16) uint8_t g_ext[16];
alignas(16) uint8_t g_nodes[4][0x40];

struct Chaos {
    lab::Scene* sc = nullptr;
    uint8_t* self = nullptr;
    uint8_t* stream = nullptr;
    lab::MockVT* vt[4][2] = {};
    uint8_t* sysA = nullptr; uint8_t* sysB = nullptr;
    void apply() {
        const uint32_t r = lab::ret32() & lab::ret32();
        if (r & 0x01) lab::putp(self, 0x1A0, vt[0][(r >> 8) & 1]->slot);
        if (r & 0x02) lab::putp(self, 0xC4, vt[1][(r >> 9) & 1]->slot);
        if (r & 0x04) lab::putp(self, 0x98, vt[2][(r >> 10) & 1]->slot);
        if (r & 0x08) lab::putp(stream, 0, vt[3][(r >> 11) & 1]->slot);
        if (r & 0x10) sc->setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)((r & 0x1000) ? sysB : sysA));
        const uint32_t q = lab::ret32() & lab::ret32() & lab::ret32();
        if (q & 0x01) lab::put32(self, 0x68, lab::ret32());
        if (q & 0x02) lab::put32(self, 0x1D4, lab::ret32());
        if (q & 0x04) lab::put32(self, 0x6C, lab::ret32());
        if (q & 0x08) lab::put32(self, 0x90, lab::ret32());
        if (q & 0x10) self[0x5F4] = (uint8_t)lab::ret32();
        if (q & 0x20) self[0x5F5] = (uint8_t)lab::ret32();
        if (q & 0x40) self[0x5F3] = (uint8_t)lab::ret32();
    }
} g_ch;

uint32_t nodeTag(const void* p) { const uint8_t* b = (const uint8_t*)g_nodes; return ((const uint8_t*)p >= b && (const uint8_t*)p < b + sizeof g_nodes) ? (uint32_t)((const uint8_t*)p - b) : 0xFFFFFFFFu; }

uint32_t __fastcall M43F0B0(void* s, void*, void* stream) { lab::rec(0x0043F0B0u, s, (uint32_t)(uintptr_t)stream); g_ch.apply(); return lab::ret32(); }
uint32_t __fastcall M424310(void* s, void*, uint32_t a) { lab::rec(0x00424310u, s, a); g_ch.apply(); return lab::ret32(); }
uint32_t __fastcall M42BDC0(void* s, void*, uint32_t v) { lab::rec(0x0042BDC0u, s, v); g_ch.apply(); return lab::ret32(); }
uint32_t __fastcall M42BE00(void* s, void*, uint32_t v) { lab::rec(0x0042BE00u, s, v); g_ch.apply(); return lab::ret32(); }

void room(uint32_t* p) { for (int i = 0; i < 3; ++i) p[i] = lab::ret32(); }                  // the whole 12-byte frame behind the pointer
template <uint32_t TAG> uint32_t __fastcall M5(void* s, void*) { lab::rec(TAG + 5, s); g_ch.apply(); return lab::ret32(); }
template <uint32_t TAG> uint32_t __fastcall M18(void* s, void*, uint32_t* p) { lab::rec(TAG + 18, s); room(p); g_ch.apply(); return lab::ret32(); }
template <uint32_t TAG> uint32_t __fastcall M20(void* s, void*, uint32_t* p) {
    lab::rec(TAG + 20, s);
    room(p);
    const uint32_t r = lab::ret32();
    static const uint32_t kCur[] = {0u, 0u, 0u, 0u, 0u, 1u, 2u, 5u, 6u, 0x10u, 0x11u, 0x80000000u, 0xFFFFFFFFu, 0x100u};
    const uint32_t pick = (r >> 4) % 16;
    p[0] = pick < 14 ? kCur[pick] : (r | 1u);                    // zero ends the loop; small / sign-bit / random non-zero cursors all continue it
    g_ch.apply();
    return lab::ret32();
}
template <uint32_t TAG> void* __fastcall M21(void* s, void*, uint32_t* p) {
    lab::rec(TAG + 21, s);
    room(p);
    const uint32_t r = lab::ret32();
    g_ch.apply();
    return (r % 3 == 0) ? nullptr : (void*)g_nodes[(r >> 8) & 3];
}
template <uint32_t TAG> float __fastcall M33(void* s, void*, uint32_t a) { lab::rec(TAG + 33, s, nodeTag((const void*)(uintptr_t)a)); g_ch.apply(); return lab::retF(); }
void __cdecl M33xHelper(void* s, uint32_t a) {
    lab::rec(0x2000u + 33, s, nodeTag((const void*)(uintptr_t)a));
    g_ch.apply();
    const uint32_t kind = lab::ret32() % 8;
    uint64_t mant = ((uint64_t)lab::ret32() << 32) | lab::ret32();
    uint16_t se = (uint16_t)(lab::ret32() & 0x8000u);
    uint32_t e;
    switch (kind) {
        case 0: e = 0x3F80 + (lab::ret32() % 0x100); break;          // around the float range
        case 1: e = 0x7FFE; break;                                    // huge
        case 2: e = 0x0001 + (lab::ret32() % 0x3F00); break;          // tiny
        case 3: e = 0; mant &= 0x7FFFFFFFFFFFFFFFull; break;          // denormal / zero
        case 4: e = 0x7FFF; mant = 0x8000000000000000ull; break;      // infinity
        case 5: e = 0x7FFF; mant |= 0xC000000000000000ull; break;     // quiet NaN
        case 6: e = 0x3FFF; break;                                    // [1, 2)
        case 7: {                                                     // a float rounding tie that only a direct 80 -> 32 bit store resolves correctly (80 -> 64 -> 32 bit double rounding gets it wrong)
            const uint64_t top = (mant >> 40) & ~1ull;                  // 24 bits, bit 40 (the float LSB) clear
            mant = (top << 40) | (1ull << 39) | ((mant & 0x3FFull) | 1ull);
            e = 0x3FFF;
            break;
        }
        default: e = 0x4000 + (lab::ret32() % 0x20); break;
    }
    if (e != 0) mant |= 0x8000000000000000ull;
    memcpy(g_ext, &mant, 8);
    const uint16_t sexp = (uint16_t)(se | e);
    memcpy(g_ext + 8, &sexp, 2);
}
__declspec(naked) void M33x() {
    __asm {
        mov  eax, [esp + 4]
        push eax
        push ecx
        call M33xHelper
        add  esp, 8
        fld  tbyte ptr [g_ext]
        ret  4
    }
}
template <uint32_t TAG> uint32_t __fastcall M4(void* s, void*, uint8_t* p, uint32_t n) {
    lab::rec(TAG + 4, s, nodeTag(p), n);
    for (uint32_t i = 0; i < n && i < 16; ++i) lab::g_env.log.push_back(p[i]);
    g_ch.apply();
    return lab::ret32();
}
template <uint32_t TAG> void setObj(lab::MockVT& v) {
    v.set(5, (void*)&M5<TAG>); v.set(18, (void*)&M18<TAG>); v.set(20, (void*)&M20<TAG>); v.set(21, (void*)&M21<TAG>); v.set(33, (void*)&M33<TAG>); v.set(4, (void*)&M4<TAG>);
}
} // namespace

LAB_TEST(0x004BCBC0, 482, ZWINDOWS_vf005) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x004BCBC0;
    static lab::MockVT v1A, v1B, v2A, v2B, v3A, v3B, v4A, v4B;
    setObj<0x1100>(v1A); setObj<0x2100>(v1B);
    setObj<0x1200>(v2A); setObj<0x2200>(v2B);
    setObj<0x1300>(v3A); setObj<0x2300>(v3B);
    v3B.set(33, (void*)&M33x);
    setObj<0x1400>(v4A); setObj<0x2400>(v4B);
    lab::CallMocks cm;
    cm.mock(0x0043F0B0, (void*)&M43F0B0);
    cm.mock(0x00424310, (void*)&M424310);
    cm.mock(0x0042BDC0, (void*)&M42BDC0);
    cm.mock(0x0042BE00, (void*)&M42BE00);
    cm.sites({0x004BCBCE, 0x004BCBE3, 0x004BCBFC, 0x004BCC06, 0x004BCC11, 0x004BCC19, 0x004BCC29, 0x004BCC39, 0x004BCC49, 0x004BCC57, 0x004BCC70, 0x004BCCA3, 0x004BCCD0,
              0x004BCD03, 0x004BCD30, 0x004BCD5C, 0x004BCD72});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[kSelf];
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t sysB[0x2000], engineB[0x100];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(g_nodes, sizeof g_nodes);
    sc.add(sysB, sizeof sysB); sc.add(engineB, sizeof engineB);
    sys.declare(sc);
    g_ch.sc = &sc; g_ch.self = self; g_ch.stream = stream; g_ch.sysA = sys.blk; g_ch.sysB = sysB;
    g_ch.vt[0][0] = &v1A; g_ch.vt[0][1] = &v1B; g_ch.vt[1][0] = &v2A; g_ch.vt[1][1] = &v2B;
    g_ch.vt[2][0] = &v3A; g_ch.vt[2][1] = &v3B; g_ch.vt[3][0] = &v4A; g_ch.vt[3][1] = &v4B;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, (uint8_t*)g_nodes, sizeof g_nodes);
        lab::fill(c.rng, sysB, sizeof sysB); lab::fill(c.rng, engineB, sizeof engineB);
        lab::putp(sysB, 0x98, engineB);
        sys.fill(c.rng);
        sc.setG<uint32_t>(0x006A8C64, (uint32_t)(uintptr_t)sys.blk);          // a mock may have switched the global in the previous case
        lab::putp(self, 0x1A0, c.rng.coin() ? v1A.slot : v1B.slot);
        lab::putp(self, 0xC4, c.rng.coin() ? v2A.slot : v2B.slot);
        lab::putp(self, 0x98, c.rng.coin() ? v3A.slot : v3B.slot);
        lab::putp(stream, 0, c.rng.coin() ? v4A.slot : v4B.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZWINDOWS_vf005(self, nullptr, stream); });
    }
}

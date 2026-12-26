// Differential test: ConstrainedParticleSystem_Load (0x004DF350) against the original code. Lab v2: the two stream operators are mocked:
//   0x0042BDE0 ZLoadGame::operator>>(int*)     __thiscall(stream, POINTER) RET 4 (writes 4 bytes)       0x0042BEA0 ZLoadGame::operator>>(float*)   __thiscall(stream, POINTER) RET 4 (writes 12 bytes)
// Both log the stream and the pointer and write scripted bytes through it; when the pointer is one of the three COUNT fields of the object (+0x28 / +0x2C / +0x30) the written
// value is a scripted count (zero / negative incl. INT_MIN and values below -256 / 1..6; in 1 case of 100 one count is 256..300 so that a loop really runs 256+ times and the
// returned bits 8..31 are nonzero). The mocks return a scripted full EAX.
// The original ends `mov al,1`: only AL is written and bits 8..31 are the last load of the third count (mov eax,[ebp]) -> the full EAX is compared.
// The mocks also sometimes change a count (the loop bounds are re-read after the calls), an array pointer (read after the preceding count call) or a record dword.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ConstrainedParticleSystem_Load.cpp"

namespace {
constexpr int CAP = 300;
alignas(16) uint8_t g_self[0x40];
alignas(16) uint8_t g_A[CAP * 0x34], g_A2[CAP * 0x34];
alignas(16) uint8_t g_B[CAP * 0x0C], g_B2[CAP * 0x0C];
alignas(16) uint8_t g_C[CAP * 0x0C], g_C2[CAP * 0x0C];
alignas(16) uint8_t g_strm[0x20];
bool g_scribble = false;
int g_bigWhich = -1;

int32_t pickCount(lab::Rng& r, bool big) {
    if (big) return 256 + (int32_t)r.below(45);
    switch (r.below(10)) {
        case 0: return 0;
        case 1: return -1;
        case 2: return (int32_t)0x80000000u;
        case 3: return -(int32_t)(256 + r.below(100000));
        case 4: return -(int32_t)r.below(256);
        default: return 1 + (int32_t)r.below(6);
    }
}
void scribble() {
    if (!g_scribble) return;
    const uint32_t r = lab::ret32();
    switch (r & 15) {
        case 0: case 1: case 2: {                                                                           // a count -> -2..6
            static const unsigned off[3] = {0x28, 0x2C, 0x30};
            lab::put32(g_self, off[(r >> 4) % 3], (uint32_t)((int32_t)((r >> 8) % 9) - 2));
            break;
        }
        case 3: lab::putp(g_self, 0x0F, g_A2); break;                                                       // array pointers
        case 4: lab::putp(g_self, 0x13, g_B2); break;
        case 5: lab::putp(g_self, 0x17, g_C2); break;
        case 6: lab::put32(g_A, 4 * ((r >> 4) % (6 * 0x34 / 4)), lab::ret32()); break;                     // record dwords (first six records of each array)
        case 7: case 8: lab::put32(g_B, 4 * ((r >> 4) % (6 * 3)), lab::ret32()); break;
        case 9: case 10: lab::put32(g_C, 4 * ((r >> 4) % (6 * 3)), lab::ret32()); break;
        case 11: lab::put32(g_B2, 4 * ((r >> 4) % (6 * 3)), lab::ret32()); break;
        case 12: lab::put32(g_C2, 4 * ((r >> 4) % (6 * 3)), lab::ret32()); break;
        default: break;
    }
}
uint32_t __fastcall MockLoadI(void* self, void*, uint32_t p) {
    lab::rec(0x0042BDE0, self, p);
    uint8_t* const dst = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(p));
    uint32_t v = lab::ret32();
    if (dst == g_self + 0x28 || dst == g_self + 0x2C || dst == g_self + 0x30) {
        const int which = dst == g_self + 0x28 ? 0 : dst == g_self + 0x2C ? 1 : 2;
        lab::Rng r(lab::ret32());
        v = (uint32_t)pickCount(r, g_bigWhich == which);
    }
    lab::put32(dst, 0, v);
    scribble();
    return lab::ret32();
}
uint32_t __fastcall MockLoadF(void* self, void*, uint32_t p) {
    lab::rec(0x0042BEA0, self, p);
    uint8_t* const dst = reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(p));
    for (int k = 0; k < 12; k += 4) lab::put32(dst, k, lab::ret32());
    scribble();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004DF350, 250, ConstrainedParticleSystem_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                      // RET 4; EAX = (last count & 0xFFFFFF00) | 1
    const Fn original = (Fn)0x004DF350;
    lab::CallMocks cm;
    cm.mock(0x0042BDE0, (void*)&MockLoadI);
    cm.mock(0x0042BEA0, (void*)&MockLoadF);
    cm.sites({0x004DF360, 0x004DF37C, 0x004DF384, 0x004DF38F, 0x004DF39A, 0x004DF3B8, 0x004DF3D6, 0x004DF3DE, 0x004DF3E9, 0x004DF407, 0x004DF41E, 0x004DF426, 0x004DF431});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);                                      // no heap growth (a syscall) while the original is being traced: it kills the host with 0x80000004
    lab::Scene sc;
    sc.add(g_self, sizeof g_self);
    sc.add(g_A, sizeof g_A);
    sc.add(g_A2, sizeof g_A2);
    sc.add(g_B, sizeof g_B);
    sc.add(g_B2, sizeof g_B2);
    sc.add(g_C, sizeof g_C);
    sc.add(g_C2, sizeof g_C2);
    sc.add(g_strm, sizeof g_strm);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, g_self, sizeof g_self);
        lab::fill(c.rng, g_A, 0x34 * 12);                                 // the first records carry random data; the rest keeps its old (identical for both sides) content
        lab::fill(c.rng, g_A2, 0x34 * 12);
        lab::fill(c.rng, g_B, 0x0C * 12);
        lab::fill(c.rng, g_B2, 0x0C * 12);
        lab::fill(c.rng, g_C, 0x0C * 12);
        lab::fill(c.rng, g_C2, 0x0C * 12);
        lab::fill(c.rng, g_strm, sizeof g_strm);
        const bool big = (i % 100) == 37;
        g_bigWhich = big ? (i / 100) % 3 : -1;
        g_scribble = !big && (i & 1);
        lab::putp(g_self, 0x0F, g_A);                                     // the counts are loaded from the stream (the mock), so only the array pointers are preset
        lab::putp(g_self, 0x13, g_B);
        lab::putp(g_self, 0x17, g_C);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, g_strm); },
                  [&] { return h2::impl::ConstrainedParticleSystem_Load(g_self, nullptr, g_strm); });
    }
}

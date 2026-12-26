// Differential test: ConstrainedParticleSystem_Save (0x004DF260) against the original code. Lab v2: the two stream operators are mocked:
//   0x0042BDC0 ZSaveGame::operator<<(int)     __thiscall(stream, VALUE) RET 4         0x0042BE80 ZSaveGame::operator<<(float*)   __thiscall(stream, POINTER) RET 4
// Both log the stream and the argument (the float one also the 12 bytes behind the pointer: a wrong pointer shows up as different bytes), and return a scripted full EAX.
// The original ends `mov al,1`: only AL is written and bits 8..31 are the last count load (mov eax,[edi+0x30]) -> the full EAX is compared. Each of the three counts is zero /
// negative (incl. INT_MIN, values below -256) / 1..6; in 1 case of 100 one count is 256..300 (a positive count with nonzero bits 8..31; the loop really runs 256+ times).
// The mock sometimes changes a count (the loop bounds are re-read after the calls), an array pointer (read once after the preceding count call) or a record dword (the by-value
// dwords are read right before their own call), so stale / early reads show up.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ConstrainedParticleSystem_Save.cpp"

namespace {
constexpr int CAP = 300;
alignas(16) uint8_t g_self[0x40];
alignas(16) uint8_t g_A[CAP * 0x34], g_A2[CAP * 0x34];
alignas(16) uint8_t g_B[CAP * 0x0C], g_B2[CAP * 0x0C];
alignas(16) uint8_t g_C[CAP * 0x0C], g_C2[CAP * 0x0C];
alignas(16) uint8_t g_strm[0x20];
bool g_scribble = false;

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
uint32_t __fastcall MockSaveI(void* self, void*, uint32_t v) {
    lab::rec(0x0042BDC0, self, v);
    scribble();
    return lab::ret32();
}
uint32_t __fastcall MockSaveF(void* self, void*, uint32_t p) {
    lab::rec(0x0042BE80, self, p);
    for (int k = 0; k < 12; ++k) lab::g_env.log.push_back(reinterpret_cast<const uint8_t*>(static_cast<uintptr_t>(p))[k]);     // what the stream would write
    scribble();
    return lab::ret32();
}
} // namespace

LAB_TEST(0x004DF260, 230, ConstrainedParticleSystem_Save) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                      // RET 4; EAX = (last count & 0xFFFFFF00) | 1
    const Fn original = (Fn)0x004DF260;
    lab::CallMocks cm;
    cm.mock(0x0042BDC0, (void*)&MockSaveI);
    cm.mock(0x0042BE80, (void*)&MockSaveF);
    cm.sites({0x004DF270, 0x004DF287, 0x004DF28F, 0x004DF29A, 0x004DF2A5, 0x004DF2BB, 0x004DF2D6, 0x004DF2E0, 0x004DF2EB, 0x004DF301, 0x004DF318, 0x004DF322, 0x004DF32D});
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
        const int bigWhich = big ? (i / 100) % 3 : -1;
        g_scribble = !big && (i & 1);
        lab::put32(g_self, 0x28, (uint32_t)pickCount(c.rng, bigWhich == 0));
        lab::put32(g_self, 0x2C, (uint32_t)pickCount(c.rng, bigWhich == 1));
        lab::put32(g_self, 0x30, (uint32_t)pickCount(c.rng, bigWhich == 2));
        lab::putp(g_self, 0x0F, g_A);
        lab::putp(g_self, 0x13, g_B);
        lab::putp(g_self, 0x17, g_C);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(g_self, g_strm); },
                  [&] { return h2::impl::ConstrainedParticleSystem_Save(g_self, nullptr, g_strm); });
    }
}

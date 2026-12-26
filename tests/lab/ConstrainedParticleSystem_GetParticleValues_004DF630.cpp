// Differential test: ConstrainedParticleSystem::GetParticleValues (0x004DF630) against the original code. Lab v2: the only call (0x004DF010, __thiscall, 1 stack arg) is mocked.
//   * the mock writes scripted bytes into its output buffer (3 dwords) and sometimes switches the particle array pointer at this+0x0F to a second array, so a pointer that the
//     original re-reads after the call must be re-read by ours too;
//   * the output buffers of the function itself sometimes overlap the particle record being read (read/write interleaving) or the array pointer field at this+0x0F
//     (a copied dword replaces the pointer, the next copy must use the new one);
//   * EAX (= the third dword of the last copy, read before its store) is compared in full.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ConstrainedParticleSystem_GetParticleValues_004DF630.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_alt = nullptr;                                            // the second particle array (the mock may switch this+0x0F to it)
bool g_switch = true;

uint32_t __fastcall GetPosMock(void* rec, void*, uint32_t out) {
    lab::rec(0x004DF010, rec, out);
    for (int i = 0; i < 3; ++i) lab::put32((void*)(uintptr_t)out, 4 * i, lab::ret32());
    const uint32_t r = lab::ret32();
    if (g_switch && (r & 7) == 0) lab::putp(g_self, 0x0F, g_alt);
    return lab::ret32();
}
}

LAB_TEST(0x004DF630, 102, ConstrainedParticleSystem_GetParticleValues_004DF630) {
    typedef uint32_t(__thiscall * Fn)(void*, int32_t, void*, void*, void*, void*);
    const Fn original = (Fn)0x004DF630;
    lab::CallMocks cm;
    cm.mock(0x004DF010, (void*)&GetPosMock);
    cm.sites({0x004DF645});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40], arrA[8 * 0x34], arrB[8 * 0x34], out1[0x30], out2[0x30], out3[0x30], out4[0x30];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arrA, sizeof arrA);
    sc.add(arrB, sizeof arrB);
    sc.add(out1, sizeof out1);
    sc.add(out2, sizeof out2);
    sc.add(out3, sizeof out3);
    sc.add(out4, sizeof out4);
    g_self = self;
    g_alt = arrB + 2 * 0x34;                                         // records 1..7 of arrB are reachable with any index the test uses
    for (int it = 0; it < 6000; ++it) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arrA, sizeof arrA);
        lab::fill(c.rng, arrB, sizeof arrB);
        lab::fill(c.rng, out1, sizeof out1);
        lab::fill(c.rng, out2, sizeof out2);
        lab::fill(c.rng, out3, sizeof out3);
        lab::fill(c.rng, out4, sizeof out4);
        const int k = (int)c.rng.below(3);                           // the array pointer points at record k: negative indices stay inside the block
        const int rno = 1 + (int)c.rng.below(5);                     // record number 1..5
        const int32_t index = rno - k;
        lab::putp(self, 0x0F, arrA + k * 0x34);
        uint8_t* rec = arrA + rno * 0x34;
        void *p1 = out1, *p2 = out2, *p3 = out3, *p4 = out4;
        g_switch = true;
        switch (c.rng.below(12)) {
            case 0: p2 = rec + 0x28; break;                          // v24 destination overlaps its own source (shifted by one dword)
            case 1: p2 = rec + 0x20; break;
            case 2: p4 = rec + 0x1C; break;                          // v18 destination overlaps its own source
            case 3: p4 = rec + 0x14; break;
            case 4: p3 = rec + 0x20; break;                          // the mass dword lands on the third dword of the v18 source
            case 5: p3 = rec + 0x2C; break;
            case 6: {                                                // a v24 dword replaces the array pointer: the following reads use the other array
                const uint32_t j = c.rng.below(3);
                p2 = self + 0x0F - 4 * j;
                lab::putp(rec, 0x24 + 4 * j, g_alt);
                g_switch = false;                                    // (the record read must stay the one the geometry was built for)
                break;
            }
            case 7: p3 = self + 0x0F; lab::putp(rec, 0x30, g_alt); g_switch = false; break;     // the mass store replaces the pointer
            case 8: p4 = self + 0x0F - 4 * c.rng.below(3); break;          // the v18 copy overwrites the array pointer field (nothing reads it afterwards)
            case 9: p1 = rec + 0x0C; break;                          // the mock writes the position vector into the record itself
            default: break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, index, p1, p2, p3, p4); },
                  [&] { return h2::impl::ConstrainedParticleSystem_GetParticleValues_004DF630(self, nullptr, index, p1, p2, p3, p4); });
    }
}

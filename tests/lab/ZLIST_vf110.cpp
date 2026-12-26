// Differential test: ZLIST_vf110 (0x00445090): SEH frame, a 0xBC-byte stack frame with two game-visible locals (iterator T, temporary list L), 11 direct calls, one virtual call in a loop.
//   * every direct callee is mocked (callmock.h). Mocks that receive the address of T or L (stack addresses that differ between the original and our frame) log the CONTENTS (the first
//     dwords of T and L), never the pointer, and they WRITE: the L-constructor mock fills the whole 0xAC bytes from L to the end of the original's frame (R2: a smaller local would corrupt our
//     stack), the iterator mocks write T (T[0] = "an element was found" flag, zero about a third of the time so the loop runs 0..n times);
//   * the container (this+0x18) is one of two preset lists, or created on demand (0x004DFA10 / 0x005ADE50 mocked; the null allocation is driven too: the original only dereferences the
//     container inside the loop, and the mock then reports an empty iteration, so this path is compared as well);
//   * g_pSysInterface (0x006A8C64) = the SysIf fixture; 0x00424330 (GeomRefToPtr, RET 4) is mocked MockZ (0 half of the time: slot 1 of the container is skipped);
//   * the final EAX is the destructor mock's random result; 0x005BF900's random result must NOT be returned.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZLIST_vf110.cpp"

namespace {
alignas(16) uint8_t g_mem[2][0x40];
void* g_vtL = nullptr;
bool g_allocNull = false;
bool g_forceEmpty = false;

void logL(const void* L) { for (int k = 0; k < 7; ++k) lab::g_env.log.push_back(lab::get32(L, 4 * k)); }

void* __cdecl MAlloc(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    const uint32_t r = lab::ret32();
    if (g_allocNull) return nullptr;
    return g_mem[r & 1];
}
uint32_t __fastcall MCtor(void* self, void*, uint32_t a, uint32_t b) {
    lab::rec(0x005ADE50u, self, a, b);
    lab::putp(self, 0, g_vtL);
    return (uint32_t)(uintptr_t)self;
}
uint32_t __fastcall M590(void* L, void*) {                      // ctor of the temporary list: writes the whole region from L to the end of the original's frame
    lab::rec(0x005AE590u, nullptr);
    memset(L, (int)(lab::ret32() & 0xFF), 0xAC);
    lab::put32(L, 0x00, lab::ret32());
    lab::put32(L, 0x08, lab::ret32());
    lab::put32(L, 0x18, lab::ret32());
    lab::put32(L, 0xAC - 4, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M8F0(void* stream, void*, void* L) {         // stream->ReadList(&L)
    lab::rec(0x005C08F0u, stream);
    logL(L);
    lab::put32(L, 0x04, lab::ret32());
    lab::put32(L, 0x10, lab::ret32());
    lab::put32(L, 0x14, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M270(void* L, void*, void* T) {              // iterator init
    lab::rec(0x005AE270u, nullptr);
    logL(L);
    lab::put32(T, 0, lab::ret32());
    lab::put32(T, 4, lab::ret32());
    lab::put32(T, 8, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M2D0(void* L, void*, void* T) {              // next element: scripted element id, scripted "found" flag in T[0]
    lab::rec(0x005AE2D0u, nullptr);
    logL(L);
    for (int k = 0; k < 3; ++k) lab::g_env.log.push_back(lab::get32(T, 4 * k));
    const uint32_t r = lab::ret32();
    lab::put32(T, 0, (g_forceEmpty || (r % 3) == 0) ? 0u : (lab::ret32() | 1u));
    lab::put32(T, 4, lab::ret32());
    lab::put32(T, 8, lab::ret32());
    return lab::ret32();
}
uint32_t __fastcall M5C0(void* L, void*) {                       // destructor of the temporary list
    lab::rec(0x005AE5C0u, nullptr);
    logL(L);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00445090, 283, ZLIST_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00445090;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&lab::MockU32<0x0047E340, void*>::fn);
    cm.mock(0x005AE590, (void*)&M590);
    cm.mock(0x005C08F0, (void*)&M8F0);
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005ADE50, (void*)&MCtor);
    cm.mock(0x005AE270, (void*)&M270);
    cm.mock(0x005AE2D0, (void*)&M2D0);
    cm.mock(0x00424330, (void*)&lab::MockZ<0x00424330, uint32_t>::fn);
    cm.mock(0x005BF900, (void*)&lab::MockU32<0x005BF900>::fn);
    cm.mock(0x005AE5C0, (void*)&M5C0);
    cm.sites({0x004450B8, 0x004450C1, 0x004450D8, 0x004450E6, 0x00445104, 0x00445121, 0x0044512F, 0x00445167, 0x0044514C, 0x00445178, 0x0044518C});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtL;
    vtL.set(1, (void*)&lab::MockU32<1, uint32_t>::fn);
    g_vtL = vtL.slot;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stream[0x40];
    alignas(16) uint8_t list[2][0x40];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    sc.add(list[0], sizeof list[0]);
    sc.add(list[1], sizeof list[1]);
    sc.add(g_mem[0], sizeof g_mem[0]);
    sc.add(g_mem[1], sizeof g_mem[1]);
    sys.declare(sc);
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::fill(c.rng, list[0], sizeof list[0]);
        lab::fill(c.rng, list[1], sizeof list[1]);
        lab::fill(c.rng, g_mem[0], sizeof g_mem[0]);
        lab::fill(c.rng, g_mem[1], sizeof g_mem[1]);
        sys.fill(c.rng);
        lab::putp(list[0], 0, vtL.slot);
        lab::putp(list[1], 0, vtL.slot);
        g_allocNull = false;
        g_forceEmpty = false;
        switch (i % 5) {
            case 0: lab::putp(self, 0x18, list[0]); break;
            case 1: lab::putp(self, 0x18, list[1]); break;
            case 2: lab::put32(self, 0x18, 0); break;
            case 3: lab::put32(self, 0x18, 0); break;
            default: lab::put32(self, 0x18, 0); g_allocNull = true; g_forceEmpty = true; break;      // null allocation: the original never dereferences the container with an empty iteration
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::ZLIST_vf110(self, nullptr, stream); });
    }
}

// Differential test: ZLIST_vf132 (0x00445360).
//   * direct calls mocked: 0x004DFA10 (__cdecl allocator) and 0x005ADE50 (__thiscall ctor RET 8, args (2, 1); writes the container vtable, returns `this`);
//   * the container (this+0x1C) is one of two preset lists, or created on demand; its slot 1 (RET 4) logs its argument and returns a pointer INSIDE a record block (offset 8 + 4*k: the original
//     subtracts 4 and then writes two words at +4 / +6 of the result), so the post-state shows the right address, the right words (low words of the 2nd/3rd argument) and the order;
//   * the three arguments are full random dwords: only their low 16 bits may be stored.
//   NULL ALLOCATION PATH: executed on the ORIGINAL ONLY with a vectored handler that skips the faulting instructions (the original dereferences the null container and then writes through
//   a null-derived pointer); that covers the one instruction that exists only on that path (`xor eax,eax`); its outcome is not compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLIST_vf132.cpp"

namespace {
alignas(16) uint8_t g_mem[2][0x40];
alignas(16) uint8_t g_rec[0x40];
void* g_vtL = nullptr;
bool g_allocNull = false;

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
void* __fastcall Slot1(void* self, void*, uint32_t key) {
    lab::rec(1u, self, key);
    return g_rec + 8 + 4 * (lab::ret32() % 8);
}
struct Skip { uint32_t at, len, pop; };
const Skip kSkips[] = {{0x004453BB, 2, 0}, {0x004453BE, 3, 4}, {0x004453CE, 4, 0}, {0x004453D6, 4, 0}};
LONG CALLBACK SkipAV(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    for (const Skip& s : kSkips)
        if (e->ContextRecord->Eip == s.at) { e->ContextRecord->Eip += s.len; e->ContextRecord->Esp += s.pop; return EXCEPTION_CONTINUE_EXECUTION; }
    return EXCEPTION_CONTINUE_SEARCH;
}
} // namespace

LAB_TEST(0x00445360, 136, ZLIST_vf132) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, uint32_t, uint32_t);
    const Fn original = (Fn)0x00445360;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005ADE50, (void*)&MCtor);
    cm.sites({0x00445382, 0x004453A0});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtL;
    vtL.set(1, (void*)&Slot1);
    g_vtL = vtL.slot;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t list[2][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list[0], sizeof list[0]);
    sc.add(list[1], sizeof list[1]);
    sc.add(g_mem[0], sizeof g_mem[0]);
    sc.add(g_mem[1], sizeof g_mem[1]);
    sc.add(g_rec, sizeof g_rec);
    {   // null allocation: original only (traced first: lab::Orig traces only the first 3000 runs of a test)
        void* veh = AddVectoredExceptionHandler(1, SkipAV);
        for (int i = 0; i < 40; ++i) {
            lab::fill(c.rng, self, sizeof self);
            lab::fill(c.rng, g_rec, sizeof g_rec);
            lab::put32(self, 0x1C, 0);
            g_allocNull = true;
            sc.save();
            lab::g_env.reset(c.rng.u32());
            const uint32_t k = c.rng.u32(), lo = c.rng.u32(), hi = c.rng.u32();
            lab::Orig(c, [&] { return original(self, k, lo, hi); });
            sc.restore();
            ++c.cases;
        }
        g_allocNull = false;
        RemoveVectoredExceptionHandler(veh);
    }
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, list[0], sizeof list[0]);
        lab::fill(c.rng, list[1], sizeof list[1]);
        lab::fill(c.rng, g_mem[0], sizeof g_mem[0]);
        lab::fill(c.rng, g_mem[1], sizeof g_mem[1]);
        lab::fill(c.rng, g_rec, sizeof g_rec);
        lab::putp(list[0], 0, vtL.slot);
        lab::putp(list[1], 0, vtL.slot);
        switch (i % 3) {
            case 0: lab::putp(self, 0x1C, list[0]); break;
            case 1: lab::putp(self, 0x1C, list[1]); break;
            default: lab::put32(self, 0x1C, 0); break;
        }
        const uint32_t key = c.rng.u32(), lo = c.rng.u32(), hi = c.rng.u32();
        g_allocNull = false;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, key, lo, hi); }, [&] { return h2::impl::ZLIST_vf132(self, nullptr, key, lo, hi); });
    }
}

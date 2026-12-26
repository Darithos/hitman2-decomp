// Differential test: ZLIST_vf129 (0x00445240).
//   * direct calls mocked (callmock.h): 0x004DFA10 (__cdecl allocator, 1 arg, returns one of two scratch blocks) and 0x005ADE50 (__thiscall ctor RET 8, args (0x20, 0); like the real one it writes the
//     container vtable into the block and returns `this`);
//   * the container (this+0x18) is one of two preset lists, or created on demand (2 of 3 iterations pre-set, the others take the create path); its slot 10 is a NAKED pass-through mock (RET 4:
//     entry EAX = the container's vtable pointer, returned unchanged / 0 / random) and slot 1 returns a random full EAX (dead in the original);
//   * `this` slot 134 (RET 8, args (item, 1)) is a NAKED pass-through mock too: the original's EAX at that call is this' vtable pointer, so a reimplementation without the preload fails.
//   NULL ALLOCATION PATH: when 0x004DFA10 returns 0 the original stores 0 and then dereferences it (`mov eax,[ecx]` with ecx = 0): it crashes in the game, and page 0 cannot be mapped here. That path
//   is executed on the ORIGINAL ONLY (a vectored handler skips the faulting instructions and pops their pushed arguments) so the one instruction that exists only there (`xor eax,eax`) is
//   covered; its result is NOT compared (nothing to compare with: mine would fault as well).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZLIST_vf129.cpp"

namespace {
alignas(16) uint8_t g_mem[2][0x40];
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
uint32_t __cdecl H10(void* self, uint32_t eaxIn, uint32_t a1) {
    lab::rec(10u, self, a1);
    switch (lab::ret32() & 3) {
        case 0: return eaxIn;
        case 1: return 0u;
        case 2: return lab::ret32() | 1u;
        default: return 0u;
    }
}
__declspec(naked) void M10() {
    __asm {
        push dword ptr [esp + 4]
        push eax
        push ecx
        call H10
        add  esp, 12
        ret  4
    }
}
uint32_t __cdecl H134(void* self, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    lab::rec(134u, self, a1, a2);
    const uint32_t r = lab::ret32();
    return (r & 1) ? eaxIn : lab::ret32();
}
__declspec(naked) void M134() {
    __asm {
        push dword ptr [esp + 8]
        push dword ptr [esp + 8]
        push eax
        push ecx
        call H134
        add  esp, 16
        ret  8
    }
}

// Skip access violations raised by the ORIGINAL on the null path: {address of the faulting instruction, its length, bytes of pushed arguments to drop}
struct Skip { uint32_t at, len, pop; };
const Skip kSkips[] = {{0x0044529C, 2, 0}, {0x0044529F, 3, 4}, {0x004452A9, 2, 0}, {0x004452AC, 3, 4}};
LONG CALLBACK SkipAV(EXCEPTION_POINTERS* e) {
    if (e->ExceptionRecord->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    for (const Skip& s : kSkips)
        if (e->ContextRecord->Eip == s.at) { e->ContextRecord->Eip += s.len; e->ContextRecord->Esp += s.pop; return EXCEPTION_CONTINUE_EXECUTION; }
    return EXCEPTION_CONTINUE_SEARCH;
}
} // namespace

LAB_TEST(0x00445240, 143, ZLIST_vf129) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00445240;
    lab::CallMocks cm;
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.mock(0x005ADE50, (void*)&MCtor);
    cm.sites({0x00445263, 0x00445281});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtSelf, vtL;
    vtSelf.set(134, (void*)&M134);
    vtL.set(10, (void*)&M10);
    vtL.set(1, (void*)&lab::MockU32<1, uint32_t>::fn);
    g_vtL = vtL.slot;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t list[2][0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(list[0], sizeof list[0]);
    sc.add(list[1], sizeof list[1]);
    sc.add(g_mem[0], sizeof g_mem[0]);
    sc.add(g_mem[1], sizeof g_mem[1]);
    // null allocation: original only (see the header)
    {
        void* veh = AddVectoredExceptionHandler(1, SkipAV);
        for (int i = 0; i < 40; ++i) {
            lab::fill(c.rng, self, sizeof self);
            lab::putp(self, 0, vtSelf.slot);
            lab::put32(self, 0x18, 0);
            g_allocNull = true;
            sc.save();
            lab::g_env.reset(c.rng.u32());
            const uint32_t item = c.rng.u32();
            lab::Orig(c, [&] { return original(self, item); });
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
        lab::putp(self, 0, vtSelf.slot);
        lab::putp(list[0], 0, vtL.slot);
        lab::putp(list[1], 0, vtL.slot);
        switch (i % 3) {
            case 0: lab::putp(self, 0x18, list[0]); break;
            case 1: lab::putp(self, 0x18, list[1]); break;
            default: lab::put32(self, 0x18, 0); break;
        }
        const uint32_t item = c.rng.u32();
        g_allocNull = false;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, item); }, [&] { return h2::impl::ZLIST_vf129(self, nullptr, item); });
    }
}

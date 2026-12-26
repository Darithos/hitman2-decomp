// Differential test: FUN_00410870 (0x00410870) against the original code (__thiscall, one argument, RET 4). Three virtual calls through the container object at this+0x10:
//   slot 5  (no stack argument)  NAKED mock: logs ECX and its entry EAX (= the vtable pointer), returns the scripted count, or the entry EAX unchanged (a callee that leaves EAX alone);
//                                it also sometimes swaps this+0x10 to a second container (the original re-reads the field before the slot-12 call).
//   slot 12 (one stack argument) NAKED mock: logs ECX, the argument and the entry EAX (= idx); returns one of two element objects (the result is dereferenced).
//   slot 8  (no stack argument)  NAKED mock: logs ECX and the entry EAX (= the element); returns it unchanged / with only AL replaced / random.
// idx is driven around the count (0, n-1, n, n+1, 0xFFFFFFFF, random), the count includes 0 (n-1 wraps: the compare is unsigned); a null container is driven too. The full EAX is compared.
#include "lab.h"
#include "../../src/engine/FUN_00410870.cpp"

namespace {
uint32_t g_n = 0;
uint8_t* g_self = nullptr;
uint8_t* g_cont2 = nullptr;
uint8_t* g_elem[2] = {nullptr, nullptr};

uint32_t __cdecl H5(uint32_t eaxIn, void* self) {
    lab::rec(5, self, eaxIn);
    const uint32_t r = lab::ret32();
    if ((r & 7) == 0) lab::putp(g_self, 0x10, g_cont2);                 // the container field changes during the call
    return (r & 3) == 1 ? eaxIn : g_n;
}
__declspec(naked) void M5() { __asm { push ecx
                                      push eax
                                      call H5
                                      add  esp, 8
                                      ret } }
uint32_t __cdecl H12(uint32_t eaxIn, void* self, uint32_t a) {
    lab::rec(12, self, a, eaxIn);
    return (uint32_t)(uintptr_t)g_elem[lab::ret32() & 1];
}
__declspec(naked) void M12() { __asm { push dword ptr [esp + 4]
                                       push ecx
                                       push eax
                                       call H12
                                       add  esp, 12
                                       ret  4 } }
uint32_t __cdecl H8(uint32_t eaxIn, void* self) {
    lab::rec(8, self, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void M8() { __asm { push ecx
                                      push eax
                                      call H8
                                      add  esp, 8
                                      ret } }
}

LAB_TEST(0x00410870, 58, FUN_00410870) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x00410870;
    lab::MockVT cvt, evt;
    cvt.set(5, (void*)&M5);
    cvt.set(12, (void*)&M12);
    evt.set(8, (void*)&M8);
    alignas(16) uint8_t self[0x40], cont[0x40], cont2[0x40], elem0[0x40], elem1[0x40];
    g_self = self; g_cont2 = cont2; g_elem[0] = elem0; g_elem[1] = elem1;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(cont, sizeof cont);
    sc.add(cont2, sizeof cont2);
    sc.add(elem0, sizeof elem0);
    sc.add(elem1, sizeof elem1);
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, cont, sizeof cont);
        lab::fill(c.rng, cont2, sizeof cont2);
        lab::fill(c.rng, elem0, sizeof elem0);
        lab::fill(c.rng, elem1, sizeof elem1);
        lab::putp(cont, 0, cvt.slot);
        lab::putp(cont2, 0, cvt.slot);
        lab::putp(elem0, 0, evt.slot);
        lab::putp(elem1, 0, evt.slot);
        lab::putp(self, 0x10, c.rng.below(7) == 0 ? nullptr : (void*)cont);
        static const uint32_t ns[] = {0, 1, 2, 3, 7, 100};
        g_n = c.rng.below(5) == 0 ? c.rng.u32() : ns[c.rng.below(6)];
        uint32_t idx;
        switch (c.rng.below(7)) {
            case 0: idx = 0; break;
            case 1: idx = g_n - 1u; break;
            case 2: idx = g_n; break;
            case 3: idx = g_n + 1u; break;
            case 4: idx = 0xFFFFFFFFu; break;
            case 5: idx = c.rng.below(8); break;
            default: idx = c.rng.u32(); break;
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, idx); }, [&] { return h2::impl::FUN_00410870(self, nullptr, idx); });
    }
}

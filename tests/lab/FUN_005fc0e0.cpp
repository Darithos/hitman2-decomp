// Differential test: FUN_005fc0e0 (0x005FC0E0, RET 4) against the original code. Null sub-object at this+4: returns 0 (full EAX: the loaded zero) without a call. Otherwise slot 4 of the
// sub-object (COM Set-like, __stdcall, SEVEN stack arguments, RET 0x1C; ECX = the vtable pointer) is a NAKED mock that logs ECX, the entry EAX (= the sub-object pointer) and the arguments;
// argument 6 is the address of the caller's argument slot (differs between the two runs): the mock logs the 4 bytes it points at instead. Its EAX result is scripted (random, partial
// writes, entry EAX unchanged). The function writes ONLY AL (`setge al`): EAX = (r & 0xFFFFFF00) | (r >= 0), so the full EAX shows the callee-EAX preload.
#include "lab.h"
#include "../../src/engine/FUN_005fc0e0.cpp"

namespace {
uint32_t Leak(uint32_t eaxIn) {
    switch (lab::ret32() % 6) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return lab::ret32() & 0xFFFFFF00u;
        case 3: return 0u;                                     // hr == 0: the sign boundary
        case 4: return 0x80000000u | (lab::ret32() & 0xFFu);   // hr just below 0 (and a negative low-byte mix)
        default: return lab::ret32();
    }
}
uint32_t __cdecl H7(uint32_t eaxIn, void* self, const uint32_t* args) {
    lab::rec(4, self, eaxIn);
    for (int i = 0; i < 7; ++i) lab::g_env.log.push_back(i == 5 ? lab::get32(reinterpret_cast<const void*>(static_cast<uintptr_t>(args[5])), 0) : args[i]);
    return Leak(eaxIn);
}
__declspec(naked) void M4() {
    __asm {
        lea  edx, [esp + 4]
        push edx
        push ecx
        push eax
        call H7
        add  esp, 12
        ret  28
    }
}
} // namespace

LAB_TEST(0x005FC0E0, 47, FUN_005fc0e0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x005FC0E0;
    lab::MockVT vt;
    vt.set(4, (void*)&M4);
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t obj[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::putp(self, 4, (i % 4 == 0) ? nullptr : (void*)obj);
        const uint32_t v = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, v); }, [&] { return h2::impl::FUN_005fc0e0(self, nullptr, v); });
    }
}

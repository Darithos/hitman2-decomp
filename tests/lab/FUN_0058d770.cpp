// Differential test: FUN_0058d770 (0x0058D770, RET 4) against the original code: parent step 0x0058F460 (mocked at 0x0058D77A: __thiscall, one argument, RET 4, logs ECX and the argument; it
// sometimes REWRITES this's vtable pointer to a second mock vtable, so the `mov eax,[esi]` after the call must be a fresh read), then `r1 = this.vf14()` (slot 0x38, no argument; a NAKED mock
// that logs ECX and its entry EAX (= the vtable pointer), returns the entry EAX unchanged / with only AL replaced / random; it sometimes rewrites the STREAM's vtable pointer, which the
// original read BEFORE this call (EBX) and must not re-read), then `stream.vf0(r1)` (slot 0 of the stream's vtable value read earlier; a NAKED mock that pops its one argument, logs ECX,
// the argument and its entry EAX (= r1) and returns the entry EAX unchanged / with only AL replaced / random). The full EAX of the last call is the result.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_0058d770.cpp"

namespace {
lab::MockVT* g_vtA_58d770 = nullptr;
lab::MockVT* g_vtB_58d770 = nullptr;
lab::MockVT* g_svtA_58d770 = nullptr;
lab::MockVT* g_svtB_58d770 = nullptr;
void* g_stream_58d770 = nullptr;
uint32_t Leak_58d770(uint32_t eaxIn) {
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
uint32_t __cdecl H14_58d770(void* ecxIn, uint32_t eaxIn) {
    lab::rec(14, ecxIn, eaxIn);
    if (lab::ret32() & 1) lab::putp(g_stream_58d770, 0, (lab::ret32() & 1) ? g_svtB_58d770->slot : g_svtA_58d770->slot);
    return Leak_58d770(eaxIn);
}
__declspec(naked) void M14_58d770() {              // __thiscall, no stack argument, plain RET
    __asm {
        push eax
        push ecx
        call H14_58d770
        add  esp, 8
        ret
    }
}
uint32_t __cdecl H0_58d770(void* ecxIn, uint32_t eaxIn, uint32_t arg, uint32_t id) {
    lab::rec(id, ecxIn, arg, eaxIn);
    return Leak_58d770(eaxIn);
}
__declspec(naked) void M0A_58d770() { __asm { push 0x1000
                                             push dword ptr [esp + 8]
                                             push eax
                                             push ecx
                                             call H0_58d770
                                             add  esp, 16
                                             ret  4 } }
__declspec(naked) void M0B_58d770() { __asm { push 0x1001
                                             push dword ptr [esp + 8]
                                             push eax
                                             push ecx
                                             call H0_58d770
                                             add  esp, 16
                                             ret  4 } }
uint32_t __fastcall M58F460_58d770(void* self, void*, void* arg) {
    lab::rec(0x0058F460, self, arg);
    if (lab::ret32() & 1) lab::putp(self, 0, g_vtB_58d770->slot);
    return lab::ret32();
}
} // namespace

LAB_TEST(0x0058D770, 35, FUN_0058d770) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0058D770;
    lab::CallMocks cm;
    cm.mock(0x0058F460, (void*)&M58F460_58d770);
    cm.sites({0x0058D77A});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vtA, vtB, svtA, svtB;
    vtA.set(14, (void*)&M14_58d770);
    vtB.set(14, (void*)&M14_58d770);
    svtA.set(0, (void*)&M0A_58d770);
    svtB.set(0, (void*)&M0B_58d770);
    g_vtA_58d770 = &vtA; g_vtB_58d770 = &vtB; g_svtA_58d770 = &svtA; g_svtB_58d770 = &svtB;
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t stream[0x40];
    g_stream_58d770 = stream;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(stream, sizeof stream);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, stream, sizeof stream);
        lab::putp(self, 0, (i & 1) ? vtB.slot : vtA.slot);
        lab::putp(stream, 0, (i & 2) ? svtB.slot : svtA.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, stream); }, [&] { return h2::impl::FUN_0058d770(self, nullptr, stream); });
    }
}

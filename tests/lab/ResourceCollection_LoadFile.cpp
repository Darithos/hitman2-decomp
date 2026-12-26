// Differential test: ResourceCollection_LoadFile (0x0042A7F0, __thiscall(name), RET 4) against the original code. The global object pointer 0x006A8C60 is a Scene pointer fixture. Its virtual
// slot 12 (= [vtable+0x30], TWO stack arguments, RET 8) and slot 23 (= [vtable+0x5C], FIVE stack arguments, RET 20) are NAKED pass-throughs (return the entry EAX, or only AL replaced, or a
// random EAX; slot 12 sometimes returns a small positive / zero / negative size) and log the entry EAX, so a missing preload in the reimplementation shows up. operator delete 0x004029D0
// (__cdecl, one argument) and the allocator 0x004DFA10 (__cdecl, one argument) are mocked. Full EAX compared.
#include "lab.h"
#include "callmock.h"
#include "../../src/game/ResourceCollection_LoadFile.cpp"

namespace {
uint32_t __cdecl TRclfH12(uint32_t eaxIn, void* self, uint32_t name, uint32_t z) {
    lab::rec(12, self, name, z, eaxIn);
    switch (lab::ret32() % 5) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        case 2: return 1u + lab::ret32() % 0x400u;
        case 3: return (lab::ret32() & 1) ? 0u : 0xFFFFFFF0u;
        default: return lab::ret32();
    }
}
uint32_t __cdecl TRclfH23(uint32_t eaxIn, void* self, uint32_t name, uint32_t buf, uint32_t size, uint32_t z1, uint32_t z2) {
    lab::rec(23, self, name, buf, size, z1, z2);
    lab::rec(0xE0E0E0E0u, nullptr, eaxIn);
    switch (lab::ret32() % 3) {
        case 0: return eaxIn;
        case 1: return (eaxIn & 0xFFFFFF00u) | (lab::ret32() & 0xFFu);
        default: return lab::ret32();
    }
}
__declspec(naked) void TRclfM12() { __asm { push dword ptr [esp + 8]
                                            push dword ptr [esp + 8]
                                            push ecx
                                            push eax
                                            call TRclfH12
                                            add  esp, 16
                                            ret  8 } }
__declspec(naked) void TRclfM23() { __asm { push dword ptr [esp + 20]
                                            push dword ptr [esp + 20]
                                            push dword ptr [esp + 20]
                                            push dword ptr [esp + 20]
                                            push dword ptr [esp + 20]
                                            push ecx
                                            push eax
                                            call TRclfH23
                                            add  esp, 28
                                            ret  20 } }
void __cdecl TRclfDelete(void* p) { lab::rec(0x004029D0, nullptr, p); }
uint8_t g_trclfBuf[0x40];
void* __cdecl TRclfNew(uint32_t n) { lab::rec(0x004DFA10, nullptr, n); return (lab::ret32() & 1) ? static_cast<void*>(g_trclfBuf) : reinterpret_cast<void*>(static_cast<uintptr_t>(lab::ret32())); }
} // namespace

LAB_TEST(0x0042A7F0, 81, ResourceCollection_LoadFile) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t);
    const Fn original = (Fn)0x0042A7F0;
    lab::CallMocks cm;
    cm.mock(0x004029D0, (void*)&TRclfDelete);
    cm.mock(0x004DFA10, (void*)&TRclfNew);
    cm.sites({0x0042A815, 0x0042A81E});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(12, (void*)&TRclfM12);                              // [vtable+0x30] of the object in 0x006A8C60 (vtable address unknown: receiver loaded from the global)
    vt.set(23, (void*)&TRclfM23);                              // [vtable+0x5C]
    alignas(16) uint8_t self[0x20];
    alignas(16) uint8_t fsobj[0x40];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.globalPtr(0x006A8C60, fsobj, sizeof fsobj);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, fsobj, sizeof fsobj);
        lab::putp(fsobj, 0, vt.slot);
        if (c.rng.coin()) lab::put32(self, 4, 0u);
        const uint32_t name = c.rng.u32();
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, name); }, [&] { return h2::impl::ResourceCollection_LoadFile(self, nullptr, name); });
    }
}

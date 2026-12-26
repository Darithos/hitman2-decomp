// Differential test: FUN_00555300 (0x00555300, thiscall, RET 4; full EAX compared) against the original code.
// Mocks (all thiscall, ECX logged): 0x005529C0 (RET 0; a naked mock that keeps ECX like the real callee: the original does not reload ECX before the next
// call); 0x00552900 (RET 8: reader, &buffer, n): one call in 16 fails (returns a random value != n, or 0, and
// writes nothing), otherwise it writes n scripted bytes (for n == 4: a count of -1 .. 3) and returns n; in one success in four it leaves the first dword of the
// buffer alone (so the tag dword the original stores there before reading the count reaches the add callee). Buffer addresses are stack addresses: logged
// as n only. The five add callees 0x005558C0 / 0x00555A50 / 0x00555B80 / 0x00555CB0 / 0x00555E30 (RET 4) log their list pointer (this+0/0xC/0x18/0x24/0x30)
// and every dword of the record buffer, and return a random full EAX. Post-state: this and the reader block.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/FUN_00555300.cpp"

namespace {
uint32_t __fastcall f555300_M2900(void* self, void*, uint8_t* p, uint32_t n) {
    lab::rec(0x00552900, self, n);
    const uint32_t r = lab::ret32();
    if ((r & 15u) == 0) {
        const uint32_t v = lab::ret32();
        return (v & 1u) ? 0u : (v == n ? n + 1u : v);
    }
    if (n == 4) {
        const int32_t cnt = static_cast<int32_t>(lab::ret32() % 5u) - 1;
        memcpy(p, &cnt, 4);
        return n;
    }
    const uint32_t from = ((r >> 4) & 3u) == 0 ? 4u : 0u;       // memset + a few scripted dwords (a byte-per-ret32 fill is too slow under tracing)
    memset(p + from, static_cast<int>(r >> 24), n - from);
    for (uint32_t k = from; k + 4 <= n; k += 0x24) { const uint32_t v = lab::ret32(); memcpy(p + k, &v, 4); }
    return n;
}
void __cdecl f555300_H29C0(void* ecxv) { lab::rec(0x005529C0, ecxv); }
__declspec(naked) void f555300_M29C0() {     // __thiscall, RET 0; like the real `mov dword ptr [ecx],0 ; ret` it keeps ECX (the original relies on it)
    __asm {
        push ecx
        push ecx
        call f555300_H29C0
        add  esp, 4
        pop  ecx
        ret
    }
}
template <uint32_t ADDR, uint32_t SIZE> uint32_t __fastcall f555300_Add(void* self, void*, const uint8_t* p) {
    lab::rec(ADDR, self);
    for (uint32_t k = 0; k + 4 <= SIZE; k += 4) lab::g_env.log.push_back(lab::get32(p, k));
    return lab::ret32();
}
} // namespace

LAB_TEST(0x00555300, 478, FUN_00555300) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00555300;
    lab::CallMocks cm;
    cm.mock(0x005529C0, (void*)&f555300_M29C0);
    cm.mock(0x00552900, (void*)&f555300_M2900);
    cm.mock(0x005558C0, (void*)&f555300_Add<0x005558C0, 0xB1>);
    cm.mock(0x00555A50, (void*)&f555300_Add<0x00555A50, 0x84>);
    cm.mock(0x00555B80, (void*)&f555300_Add<0x00555B80, 0x84>);
    cm.mock(0x00555CB0, (void*)&f555300_Add<0x00555CB0, 0xBC>);
    cm.mock(0x00555E30, (void*)&f555300_Add<0x00555E30, 0x88>);
    cm.sites({0x00555315, 0x00555329, 0x0055534D, 0x00555364, 0x0055537F, 0x005553A3, 0x005553BB, 0x005553D6, 0x005553FC, 0x00555414,
              0x0055542F, 0x00555453, 0x00555467, 0x00555482, 0x005554A2, 0x005554B6});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t R[0x20];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(R, sizeof R);
    for (int i = 0; i < 4000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, R, sizeof R);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, R); }, [&] { return h2::impl::FUN_00555300(self, nullptr, R); });
    }
}

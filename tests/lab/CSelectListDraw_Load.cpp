// Differential test: CSelectListDraw_Load (0x0055C8C0, thiscall, RET 4; full EAX compared) against the original code.
// Own vtable: slot 9 (+0x24, no stack argument) is a NAKED pass-through mock: half of the time it returns its ENTRY EAX (the original enters it with EAX = the
// vtable pointer), otherwise a random EAX; 0x0055B230 (thiscall RET 4) logs that value. Readers (thiscall RET 4 on the stream, ECX logged): 0x0042BDE0 logs the
// dword behind its pointer and overwrites it three times in four (the loop's local `tmp` is a stack address: logged by value only, never by address);
// 0x0042BEA0 writes 12 bytes, 0x0042BE20 one byte (pointers into `this` logged). 0x00424330 (GeomRefToPtr on the engine object of g_pSysInterface, lab::SysIf)
// returns a random value that the function stores. Count this[0x275A]: -1, 0, 1 .. 6 or a big negative value. Post-state: this and the stream block.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/game/CSelectListDraw_Load.cpp"

namespace {
uintptr_t g_csld_load_self = 0;
uint32_t __fastcall csld_load_MBDE0(void* self, void*, uint32_t* p) {
    const uintptr_t a = reinterpret_cast<uintptr_t>(p);
    const bool inSelf = a >= g_csld_load_self && a < g_csld_load_self + 0x2800;
    lab::rec(0x0042BDE0, self, inSelf ? (uint32_t)a : 0u, *p);
    if (lab::ret32() & 3u) *p = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall csld_load_MBEA0(void* self, void*, uint32_t* p) {
    lab::rec(0x0042BEA0, self, p);
    for (int k = 0; k < 3; ++k) p[k] = lab::ret32();
    return lab::ret32();
}
uint32_t __fastcall csld_load_MBE20(void* self, void*, uint8_t* p) {
    lab::rec(0x0042BE20, self, p);
    *p = static_cast<uint8_t>(lab::ret32() & 1u);
    return lab::ret32();
}
uint32_t __cdecl csld_load_H9(void* ecxv, uint32_t eaxIn) {
    lab::rec(9, ecxv);
    if (lab::ret32() & 1) return eaxIn;
    return lab::ret32();
}
__declspec(naked) void csld_load_S9() {      // __thiscall, no stack argument, RET 0
    __asm {
        push eax
        push ecx
        call csld_load_H9
        add  esp, 8
        ret
    }
}
} // namespace

LAB_TEST(0x0055C8C0, 507, CSelectListDraw_Load) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x0055C8C0;
    lab::CallMocks cm;
    cm.mock(0x0055B230, (void*)&lab::MockU32<0x0055B230, uint32_t>::fn);
    cm.mock(0x0042BDE0, (void*)&csld_load_MBDE0);
    cm.mock(0x0042BEA0, (void*)&csld_load_MBEA0);
    cm.mock(0x0042BE20, (void*)&csld_load_MBE20);
    cm.mock(0x00424330, (void*)&lab::MockU32<0x00424330, uint32_t>::fn);
    cm.sites({0x0055C8D7, 0x0055C8E6, 0x0055C8F1, 0x0055C919, 0x0055C92F, 0x0055C939, 0x0055C96B, 0x0055C979, 0x0055C987, 0x0055C995,
              0x0055C9A3, 0x0055C9B1, 0x0055C9BF, 0x0055C9CD, 0x0055C9DB, 0x0055C9E9, 0x0055C9F7, 0x0055CA05, 0x0055CA13, 0x0055CA21,
              0x0055CA2F, 0x0055CA3D, 0x0055CA4B, 0x0055CA59, 0x0055CA67, 0x0055CA75, 0x0055CA83, 0x0055CA91, 0x0055CA9F, 0x0055CAAD});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::MockVT vt;
    vt.set(9, (void*)&csld_load_S9);
    alignas(16) uint8_t self[0x2800];
    alignas(16) uint8_t S[0x20];
    g_csld_load_self = reinterpret_cast<uintptr_t>(self);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(S, sizeof S);
    sys.declare(sc);
    for (int i = 0; i < 3000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, S, sizeof S);
        sys.fill(c.rng);
        lab::putp(self, 0, vt.slot);
        const uint32_t r = c.rng.u32() % 9u;
        const int32_t n = r == 0 ? -1 : r == 1 ? 0 : r == 2 ? (int32_t)(0x80000000u | c.rng.u32()) : (int32_t)(r - 2);
        lab::put32(self, 0x275A, (uint32_t)n);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, S); }, [&] { return h2::impl::CSelectListDraw_Load(self, nullptr, S); });
    }
}

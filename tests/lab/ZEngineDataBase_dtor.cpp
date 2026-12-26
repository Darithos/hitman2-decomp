// Differential test: ZEngineDataBase_dtor (0x0041C050) against the original code. Direct calls mocked (callmock.h): the six table helpers (thiscall, no args) log ECX; 0x004029D0 (cdecl
// free helper) logs its argument AND the current values of the three fields the destructor clears ([0x1C47], [0xBA1], [0xBA5]), so the order "store then call" / "call then store" shows
// up in the call log; 0x005B12D0 / 0x005B28D0 / 0x005AE5C0 / 0x005AEE20 (member destructors) log ECX; 0x005AEE20's result is random and becomes the function's EAX.
// The list at this+0x18 gets a MockVT: slot 18 (+0x48) writes the whole 12-byte cookie (R2), slot 21 (+0x54) logs the cookie BY VALUE (its address differs between the two runs' frames),
// rewrites it and returns an element (g_retPtrs: element blocks with a pointer to a mock object at +0x114, or null; null ends the loop) - about 40% of the calls return null.
// The MSVC 6 exception frame of the original (fs:[0]) is not reproduced. The `this+0x18 == 0` test of the original cannot be driven (it would need this == -0x18).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZEngineDataBase_dtor.cpp"

namespace {
uint8_t* g_eb = nullptr;
uint32_t __cdecl M4029D0(uint32_t a) {
    lab::rec(0x004029D0, nullptr, a, lab::get32(g_eb, 0x1C47), lab::get32(g_eb, 0xBA1), lab::get32(g_eb, 0xBA5));
    return lab::ret32();
}
uint32_t __fastcall Slot18(void* self, void*, uint32_t* ck) {
    lab::rec(18, self);
    for (int i = 0; i < 3; ++i) ck[i] = lab::ret32();                 // the callee may write all 12 bytes of the cookie
    return lab::ret32();
}
void* __fastcall Slot21(void* self, void*, uint32_t* ck) {
    lab::rec(21, self, ck[0], ck[1], ck[2]);
    for (int i = 0; i < 3; ++i) ck[i] = lab::ret32();
    return lab::retPtr();
}
} // namespace

LAB_TEST(0x0041C050, 344, ZEngineDataBase_dtor) {
    typedef uint32_t(__thiscall * Fn)(void*);
    const Fn original = (Fn)0x0041C050;
    lab::CallMocks cm;
    cm.mock(0x0042A850, (void*)&lab::MockU32<0x0042A850>::fn);
    cm.mock(0x00422DC0, (void*)&lab::MockU32<0x00422DC0>::fn);
    cm.mock(0x00420070, (void*)&lab::MockU32<0x00420070>::fn);
    cm.mock(0x0041FD30, (void*)&lab::MockU32<0x0041FD30>::fn);
    cm.mock(0x0041FD80, (void*)&lab::MockU32<0x0041FD80>::fn);
    cm.mock(0x00420B20, (void*)&lab::MockU32<0x00420B20>::fn);
    cm.mock(0x005B12D0, (void*)&lab::MockU32<0x005B12D0>::fn);
    cm.mock(0x005B28D0, (void*)&lab::MockU32<0x005B28D0>::fn);
    cm.mock(0x005AE5C0, (void*)&lab::MockU32<0x005AE5C0>::fn);
    cm.mock(0x005AEE20, (void*)&lab::MockU32<0x005AEE20>::fn);
    cm.mock(0x004029D0, (void*)&M4029D0);
    cm.sites({0x0041C087, 0x0041C08D, 0x0041C097, 0x0041C09E, 0x0041C0A5, 0x0041C0AC, 0x0041C107, 0x0041C117, 0x0041C121, 0x0041C131, 0x0041C14A, 0x0041C163, 0x0041C173, 0x0041C182, 0x0041C191});
    if (!cm.ok()) c.fail("call mock setup failed");
    lab::g_env.log.reserve(1 << 16);
    lab::MockVT vtList, vtObj;
    vtList.set(18, (void*)&Slot18);
    vtList.set(21, (void*)&Slot21);
    vtObj.set(0, (void*)&lab::MockU32<0, uint32_t>::fn);
    alignas(16) uint8_t eb[0x1D00];
    alignas(16) uint8_t el[3][0x120];
    alignas(16) uint8_t od[3][0x20];
    g_eb = eb;
    lab::Scene sc;
    sc.add(eb, sizeof eb);
    for (auto& e : el) sc.add(e, sizeof e);
    for (auto& o : od) sc.add(o, sizeof o);
    lab::g_retPtrs = {el[0], el[1], el[2], nullptr, nullptr};
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, eb, sizeof eb);
        for (int k = 0; k < 3; ++k) {
            lab::fill(c.rng, el[k], sizeof el[k]);
            lab::fill(c.rng, od[k], sizeof od[k]);
            lab::putp(od[k], 0, vtObj.slot);
            lab::putp(el[k], 0x114, (c.rng.u32() & 3) == 0 ? nullptr : (void*)od[k]);      // null: the element has no object to destroy
        }
        lab::putp(eb, 0x18, vtList.slot);
        static const uint32_t kOffs[5] = {0xAE0, 0x1C47, 0x40, 0xBA1, 0xBA5};
        const uint32_t mask = c.rng.u32();
        for (int k = 0; k < 5; ++k) {
            if (mask & (1u << k)) lab::put32(eb, kOffs[k], 0u);
            else if (lab::get32(eb, kOffs[k]) == 0u) lab::put32(eb, kOffs[k], 0x2000u + 8u * k);
        }
        lab::Both(c, sc, c.rng.u32(), [&] { return original(eb); }, [&] { return h2::impl::ZEngineDataBase_dtor(eb, nullptr); });
    }
    lab::g_retPtrs.clear();
}

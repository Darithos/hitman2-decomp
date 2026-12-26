// Differential test: ZCHAROBJ_vf083 (0x004BAE10) against the original code. Lab v2 mocks:
//   direct   0x0043E670 (__thiscall, no args, result dead)   0x005B2B40 (__thiscall, no args, length: 0 about half of the time = the early exit with EAX = 0)
//            0x005B3060 (__thiscall, no args, the character pointer: points at one of several test strings, picked per CALL, so the first and the second call can differ)
//   virtual  slot 149 (0x254, ONE stack arg)  and  slot 150 (0x258, TWO stack args): log everything and return a random full EAX that must come back unchanged
// The test strings start with '%' (0x25) or with bytes that a sloppy compare would take for it (0xA5, 0x65, 0x24, 0x26, 0x00, 0xFF), so a wrong mask / width shows up.
// Memory-order checks: the 0x005B3060 mock sometimes (a) flips the first byte of the string it returned on the PREVIOUS call and (b) swaps the object's vtable pointer for a second
// vtable (slots logged as 1149 / 1150). The original reads the first byte right after the first call and the vtable pointer right after that (kept in EBX across the second call), so
// a reimplementation that reads either later or earlier gives a different log.
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZCHAROBJ_vf083.cpp"

namespace {
uint8_t* g_obj = nullptr;                        // the mock object (its dword 0 is the vtable pointer)
void* g_vtAlt = nullptr;                         // the second vtable
char* g_last = nullptr;                          // the string returned by the previous 0x005B3060 call of this run
uint32_t __fastcall ZCHAROBJ_vf083_M43E670(void* self, void*) {            // first call of every run: reset the per-run state
    lab::rec(0x0043E670, self);
    g_last = nullptr;
    return lab::ret32();
}
void* __fastcall ZCHAROBJ_vf083_M5B3060(void* self, void*) {
    lab::rec(0x005B3060, self);
    void* const p = lab::retPtr();
    const uint32_t r = lab::ret32();
    if (g_last && (r & 3u) == 0) *g_last ^= 0x1D;                          // 0x25 <-> 0x38
    if ((r & 0xCu) == 0) lab::putp(g_obj, 0, g_vtAlt);
    g_last = static_cast<char*>(p);
    return p;
}
} // namespace

LAB_TEST(0x004BAE10, 87, ZCHAROBJ_vf083) {
    typedef uint32_t(__thiscall * Fn)(void*);                          // plain RET; EAX = 0 or the virtual method's result
    const Fn original = (Fn)0x004BAE10;
    static const char* const kStr[] = {"%abc", "xyz", "%", "", "\xA5%", "\x65z", "$a", "&b", "\xFF\xFF", "%%"};
    alignas(16) char strs[sizeof kStr / sizeof kStr[0]][8];
    lab::g_retPtrs.clear();
    for (size_t i = 0; i < sizeof kStr / sizeof kStr[0]; ++i) {
        memset(strs[i], 0x7E, sizeof strs[i]);
        memcpy(strs[i], kStr[i], strlen(kStr[i]) + 1);
        lab::g_retPtrs.push_back(strs[i]);
    }
    lab::MockVT vt, vtAlt;
    vt.set(149, (void*)&lab::MockU32<149, uint32_t>::fn);              // 0x254: RET 4
    vt.set(150, (void*)&lab::MockU32<150, uint32_t, uint32_t>::fn);    // 0x258: RET 8
    vtAlt.set(149, (void*)&lab::MockU32<1149, uint32_t>::fn);
    vtAlt.set(150, (void*)&lab::MockU32<1150, uint32_t, uint32_t>::fn);
    g_vtAlt = vtAlt.slot;
    lab::CallMocks cm;
    cm.mock(0x0043E670, (void*)&ZCHAROBJ_vf083_M43E670);
    cm.mock(0x005B2B40, (void*)&lab::MockZ<0x005B2B40>::fn);
    cm.mock(0x005B3060, (void*)&ZCHAROBJ_vf083_M5B3060);
    cm.sites({0x004BAE15, 0x004BAE22, 0x004BAE2D, 0x004BAE3D, 0x004BAE50});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t obj[0x120];                                    // the string object sits at +0xA0
    lab::Scene sc;
    sc.add(obj, sizeof obj);
    sc.add(strs, sizeof strs);
    g_obj = obj;
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, obj, sizeof obj);
        lab::putp(obj, 0, vt.slot);
        lab::Both(c, sc, c.rng.u32(), [&] { return original(obj); },
                  [&] { return h2::impl::ZCHAROBJ_vf083(obj, nullptr); });
    }
    lab::g_retPtrs.clear();
    g_obj = nullptr;
}

// Differential test: ZGATE_vf110 (0x0043A7D0) against the original code. Lab v2: all nine direct calls are mocked (all __thiscall on the STREAM except 0x005BBFA0 on the sub-object at this+8):
//   0x0047E340 (stream)            `ret 4` stub               0x005C0070 (ptr, count)  reads one 8-byte element into the original's 8-byte LOCAL
//   0x005C0460 x3 (ptr, count)     read one dword into the original's reused ARGUMENT SLOT (initially holding the stream pointer itself)
//   0x005C0150 (ptr, count)        reads 12 dwords into this+0x19 (whole 48-byte region written)
//   0x005C0240 (ptr, count)        thunk to 0x005C0460, one dword into this+0x53       0x005BF900 (no args)    the rest-skipper (rewrites this+8 sometimes)
//   0x005BBFA0 (a, b)              on the sub-object; its full EAX is the result of the original
// The 0x005C0460 mock writes 0, a non-zero dword, only a LOW BYTE of the dword (the original tests the whole dword: setnz after `test eax,eax`), or nothing at all (then the
// slot still holds the stream pointer / the previous value, so the flag is 1): it logs the dword it finds BEFORE writing (shows that the three calls share ONE slot that starts
// as the stream pointer) and whether the pointer equals the one of the previous call / of the 8-byte local (they must be one and the same slot, and not the local).
#include "lab.h"
#include "callmock.h"
#include "../../src/engine/ZGATE_vf110.cpp"

namespace {
uint8_t* g_self = nullptr;
uint8_t* g_sub[2] = {nullptr, nullptr};
void* g_pLocal = nullptr;        // the pointer the 0x005C0070 mock received
void* g_pLast = nullptr;         // the pointer of the previous 0x005C0460 call
uint32_t __fastcall M47E340(void* self, void*, void* stream) { lab::rec(0x0047E340, self, stream); return lab::ret32(); }
uint32_t __fastcall M5C0070(void* stream, void*, uint8_t* p, uint32_t n) {
    lab::rec(0x005C0070, stream, n);
    g_pLocal = p;
    g_pLast = nullptr;
    lab::put32(p, 0, lab::ret32());                                                 // the whole 8-byte element
    lab::put32(p, 4, lab::ret32());
    return lab::ret32();
}
void scriptedDword(uint32_t* p) {
    const uint32_t r = lab::ret32();
    switch (r & 7) {
    case 0: case 1: *p = 0; break;
    case 2: case 3: *p = lab::ret32() | 1u; break;                                  // non-zero dword
    case 4: *reinterpret_cast<uint8_t*>(p) = (uint8_t)lab::ret32(); break;         // only the low byte (upper bytes keep their old value)
    case 5: *reinterpret_cast<uint8_t*>(p) = 0; break;                              // low byte 0: old upper bytes decide
    case 6: *p = 0x01000000u; break;                                                // non-zero only in the top byte
    default: break;                                                                 // nothing written
    }
}
uint32_t __fastcall M5C0460(void* stream, void*, uint32_t* p, uint32_t n) {
    lab::rec(0x005C0460, stream, n, *p, p == g_pLast, p == g_pLocal);
    g_pLast = p;
    scriptedDword(p);
    return lab::ret32();
}
uint32_t __fastcall M5C0240(void* stream, void*, uint32_t* p, uint32_t n) {
    lab::rec(0x005C0240, stream, p, n, *p);
    scriptedDword(p);
    return lab::ret32();
}
uint32_t __fastcall M5C0150(void* stream, void*, uint8_t* p, uint32_t n) {
    lab::rec(0x005C0150, stream, p, n);
    for (uint32_t i = 0; i < n; ++i) lab::put32(p, 4 * i, lab::ret32());            // the whole 12-dword region
    return lab::ret32();
}
uint32_t __fastcall M5BF900(void* stream, void*) {
    lab::rec(0x005BF900, stream);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 0) lab::putp(g_self, 8, g_sub[(r >> 2) & 1]);                    // the original reads this+8 AFTER this call
    return r;
}
}

LAB_TEST(0x0043A7D0, 173, ZGATE_vf110) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);                                // RET 4
    const Fn original = (Fn)0x0043A7D0;
    typedef uint32_t U;
    lab::CallMocks cm;
    cm.mock(0x0047E340, (void*)&M47E340);
    cm.mock(0x005C0070, (void*)&M5C0070);
    cm.mock(0x005C0460, (void*)&M5C0460);
    cm.mock(0x005C0150, (void*)&M5C0150);
    cm.mock(0x005C0240, (void*)&M5C0240);
    cm.mock(0x005BF900, (void*)&M5BF900);
    cm.mock(0x005BBFA0, (void*)&lab::MockU32<0x005BBFA0, U, U>::fn);
    cm.sites({0x0043A7DC, 0x0043A7EE, 0x0043A7FC, 0x0043A816, 0x0043A830, 0x0043A849, 0x0043A856, 0x0043A85D, 0x0043A870});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[2][0x80];                                               // two different `this` objects: the accesses must follow the pointer
    alignas(16) uint8_t sub[2][0x40];
    alignas(16) uint8_t stream[2][0x40];                                             // never dereferenced by the function; its address is the slot's initial value
    lab::Scene sc;
    sc.add(self[0], sizeof self[0]);
    sc.add(self[1], sizeof self[1]);
    sc.add(sub[0], sizeof sub[0]);
    sc.add(sub[1], sizeof sub[1]);
    sc.add(stream[0], sizeof stream[0]);
    sc.add(stream[1], sizeof stream[1]);
    g_sub[0] = sub[0];
    g_sub[1] = sub[1];
    for (int i = 0; i < 4000; ++i) {
        for (int k = 0; k < 2; ++k) { lab::fill(c.rng, self[k], sizeof self[k]); lab::fill(c.rng, sub[k], sizeof sub[k]); lab::fill(c.rng, stream[k], sizeof stream[k]); }
        uint8_t* const me = self[c.rng.u32() & 1];
        uint8_t* const st = stream[c.rng.u32() & 1];
        lab::putp(me, 8, sub[c.rng.u32() & 1]);
        g_self = me;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(me, st); }, [&] { return h2::impl::ZGATE_vf110(me, nullptr, st); });
    }
}

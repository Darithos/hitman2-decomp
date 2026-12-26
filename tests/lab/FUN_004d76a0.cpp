// Differential test: FUN_004d76a0 (0x004D76A0) against the original code. __thiscall, two stack arguments (message id, a pointer to a pointer to a record), RET 8; returns 0 in full. Only when
// (uint16)id == word[this+0x7F] do the calls run: 0x00424330 (thiscall on [g_pSysInterface+0x98], one argument [this+0x73], RET 4; sites 0x004D76C5 and 0x004D7704: mocked, returns an object
// or null), then with byte[this+0x72] set the floats at record+0x28 / +0x2C / +0x30 are copied into a 12-byte stack local and handed to the object returned by the second 0x00424330 call
// ([this+0x77]): slot 36 (+0x90, one argument = &local: the mock logs and overwrites the local's three dwords) and slot 91 (+0x16C, two arguments (&local, 0): the mock logs the local's contents
// and returns a value with random upper bits, only AL is tested, driven 0 / non-zero); 0x004D7750 (plain RET thiscall; site 0x004D7737) runs when it is reached. The test compares the logs
// (call order, ECX/this, arguments incl. the stack local's contents) and the return value (always 0). Global g_pSysInterface 0x006A8C64: pointer fixture lab::SysIf. The stack local's address is
// never logged.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/FUN_004d76a0.cpp"

namespace {
uint8_t* g_o = nullptr;
int g_n = 0;                // number of 0x00424330 calls in this run: only the FIRST result may be null (the original dereferences the second unchecked)
void* __fastcall M424330(void* e, void*, uint32_t key) { lab::rec(0x00424330, e, key); const bool zero = (lab::ret32() % 5u) == 0u; const bool first = (g_n++ == 0); return (zero && first) ? nullptr : g_o; }
uint32_t __fastcall M36(void* self, void*, uint32_t* v) { lab::rec(36, self, v[0], v[1], v[2]); v[0] ^= lab::ret32(); v[2] = lab::ret32(); return lab::ret32(); }
uint32_t __fastcall M91(void* self, void*, const uint32_t* v, uint32_t z) { lab::rec(91, self, v[0], v[1], v[2], z); const uint32_t r = lab::ret32(); return (r & 2u) ? (r | 1u) : (r & 0xFFFFFF00u); }
uint32_t __fastcall M4D7750(void* self, void*) { lab::rec(0x004D7750, self); return lab::ret32(); }
}

LAB_TEST(0x004D76A0, 165, FUN_004d76a0) {
    typedef uint32_t(__thiscall * Fn)(void*, uint32_t, void*);
    const Fn original = (Fn)0x004D76A0;
    lab::CallMocks cm;
    cm.mock(0x00424330, (void*)&M424330);
    cm.mock(0x004D7750, (void*)&M4D7750);
    cm.sites({0x004D76C5, 0x004D7704, 0x004D7737});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) uint8_t self[0x100], obj[0x40], rec[0x60];
    uint8_t* recp = rec;                    // the argument is a pointer to this pointer
    g_o = obj;
    lab::MockVT ovt;
    ovt.set(36, (void*)&M36);
    ovt.set(91, (void*)&M91);
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(obj, sizeof obj);
    sc.add(rec, sizeof rec);
    sc.add(&recp, sizeof recp);
    sys.declare(sc);
    for (int i = 0; i < 5000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, obj, sizeof obj);
        lab::fill(c.rng, rec, sizeof rec);
        sys.fill(c.rng);
        lab::putp(obj, 0, ovt.slot);
        recp = rec;
        const uint32_t idw = c.rng.u32() & 0xFFFFu;
        uint16_t w = (uint16_t)idw;
        std::memcpy(self + 0x7F, &w, 2);
        const uint32_t id = (c.rng.u32() & 0xFFFF0000u) | (c.rng.below(4) != 0 ? idw : ((idw ^ (1u + c.rng.below(0xFFFF))) & 0xFFFFu));
        if (c.rng.below(4) == 0) self[0x72] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { g_n = 0; return original(self, id, &recp); }, [&] { g_n = 0; return h2::impl::FUN_004d76a0(self, nullptr, id, &recp); });
    }
}

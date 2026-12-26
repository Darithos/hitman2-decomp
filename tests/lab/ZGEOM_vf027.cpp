// Differential test: ZGEOM_vf027 (0x0043BC90) against the original code. Lab v2 + global fixture g_pSysInterface (sysif.h).
//   Mocked: DeleteCheck 0x00422230 (__thiscall, 1 stack arg; logs engine pointer + old string), the allocator 0x004DFA10 (__cdecl; logs the requested size, returns a pointer into a separate
//   destination block at a random offset so its low byte is random: the function must return the pointer with AL = 0).
//   The pool base lives at [engine+0x1C47] (unaligned) and points into the arena; the arena holds the strings below the pool, the pool (header size dword at buf-8 with random high bits)
//   and strings above it. Pointer cases: below buf (incl. buf-1), buf, inside, last byte of the pool, exactly the end (not in the pool), above, a null pool base, a huge pool size.
//   The strings are planted with a NUL at a random length 0..120 (strlen 0, 1, many). Post-state: arena, destination block, engine block, `this`.
#include "lab.h"
#include "callmock.h"
#include "sysif.h"
#include "../../src/engine/ZGEOM_vf027.cpp"

namespace {
alignas(16) uint8_t g_dst[0x200];
uint32_t __cdecl MAlloc(uint32_t n) {
    lab::rec(0x004DFA10u, nullptr, n);
    return (uint32_t)(uintptr_t)(g_dst + (lab::ret32() & 0x3Fu));
}
uint8_t* g_blk = nullptr;           // the system interface block (g_pSysInterface target)
uint8_t* g_alt = nullptr;           // an alternative engine object the DeleteCheck mock may switch [sys+0x98] to (the function must re-read it after the call)
uint8_t* g_pool = nullptr;
uint32_t __fastcall MDelete(void* self, void*, uint32_t a) {
    lab::rec(0x00422230u, self, a);
    const uint32_t r = lab::ret32();
    if ((r & 3) == 1) lab::putp(g_blk, 0x98, g_alt);                         // switch the engine object
    if ((r & 3) == 2) lab::put32(self, 0x1C47, 0u);                          // the pool base is cleared (e.g. everything released)
    if ((r & 3) == 3) lab::put32(self, 0x1C47, (uint32_t)(uintptr_t)g_pool);   // or moved to the alternative pool (header size 0x40 at g_pool-8)
    return r;
}
} // namespace

LAB_TEST(0x0043BC90, 127, ZGEOM_vf027) {
    typedef uint32_t(__thiscall * Fn)(void*, const char*);                              // RET 4
    const Fn original = (Fn)0x0043BC90;
    lab::CallMocks cm;
    cm.mock(0x00422230, (void*)&MDelete);
    cm.mock(0x004DFA10, (void*)&MAlloc);
    cm.sites({0x0043BCA4, 0x0043BCEB});
    if (!cm.ok()) c.fail("call mock setup failed");
    alignas(16) static uint8_t self[0x20];
    alignas(16) static uint8_t arena[0x600];
    alignas(16) static uint8_t alt[0x2000];
    lab::SysIf sys;
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arena, sizeof arena);
    sc.add(g_dst, sizeof g_dst);
    sc.add(alt, sizeof alt);
    sys.declare(sc);
    g_blk = sys.blk;
    g_alt = alt;
    g_pool = arena + 0x230;                                                              // the alternative pool base (header at arena+0x228)
    for (int i = 0; i < 8000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arena, sizeof arena);
        lab::fill(c.rng, g_dst, sizeof g_dst);
        sys.fill(c.rng);
        lab::fill(c.rng, alt, sizeof alt);
        uint8_t* const buf = arena + 0x210;
        const uint32_t size = 0x10u + c.rng.below(0xE0);                                // pool size (low 29 bits)
        uint32_t hdr = size | (c.rng.u32() & 0xE0000000u);                              // junk in the top 3 bits: masked off
        if (c.rng.below(16) == 0) hdr = 0x1FFFFFFFu;                                    // huge pool: everything above buf is inside
        lab::put32(arena, 0x208, hdr);
        const bool nullPool = c.rng.below(8) == 0;
        lab::put32(sys.engine, 0x1C47, nullPool ? 0u : (uint32_t)(uintptr_t)buf);       // unaligned dword
        lab::put32(alt, 0x1C47, c.rng.coin() ? (uint32_t)(uintptr_t)buf : (uint32_t)(uintptr_t)g_pool);   // the other engine's pool base
        lab::put32(arena, 0x228, 0x40u);                                                      // header of the alternative pool
        uint8_t* str;
        const uint32_t cs = c.rng.below(10);
        switch (cs) {
            case 0: str = arena + c.rng.below(0x188); break;                             // below the pool
            case 1: str = buf - 1; break;                                               // one below buf (unsigned JC)
            case 2: str = buf; break;                                                   // == buf
            case 3: str = buf + c.rng.below(size); break;                               // inside
            case 4: str = buf + size - 1; break;                                        // last byte of the pool
            case 5: str = buf + size; break;                                            // exactly the end: not in the pool
            case 6: str = buf + size + 1 + c.rng.below(0x40); break;                    // just above
            case 7: str = arena + 0x300 + c.rng.below(0x200); break;                    // far above
            case 8: str = arena + 0x400 + c.rng.below(0x100); break;                    // high above (inside a huge pool)
            default: str = arena + 0x300 + c.rng.below(0x80); break;
        }
        const uint32_t room = (uint32_t)((arena + sizeof arena) - str);
        if (room < 2) str = arena + sizeof arena - 8;                                   // keep a readable string
        uint32_t len = (c.rng.below(4) == 0) ? c.rng.below(2) : c.rng.below(120);
        const uint32_t room2 = (uint32_t)((arena + sizeof arena) - str);
        if (len + 1 > room2) len = room2 - 1;
        for (uint32_t k = 0; k < len; ++k) if (str[k] == 0) str[k] = 0x41;             // the chars before the NUL are non-zero
        str[len] = 0;
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, (const char*)str); }, [&] { return h2::impl::ZGEOM_vf027(self, nullptr, (const char*)str); });
    }
}

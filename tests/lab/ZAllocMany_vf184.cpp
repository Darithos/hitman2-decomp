// Differential test: ZAllocMany_vf184 (0x00447C30) against the original code: a message dispatcher (byte-index table + jump table, `jmp [edx*4+0x447CB0]`).
//   Every jump-table target is driven: message ids 1, 2, 4, 8, 16, 32, 64 (+ the default target through ids 0, 3, 5.., 65, 0x80000000, 0xFFFFFFFF, random).
//   The seven virtual slots are mocked with MockU32 taking exactly the arguments the ORIGINAL pushes (1, 0, 0, 0, 0, 2, 1 stack args); the log shows `this` and every argument,
//   so the pointer msg+8, the zero-extended word, the dword and the id-64 argument ((msg & 0xFFFFFF00) | flag, with msg at a random address so the low byte differs) are all compared.
//   The message block sits at a random offset (low pointer byte != 0) inside a bigger block.
#include "lab.h"
#include "../../src/engine/ZAllocMany_vf184.cpp"

LAB_TEST(0x00447C30, 127, ZAllocMany_vf184) {
    typedef uint32_t(__thiscall * Fn)(void*, void*);
    const Fn original = (Fn)0x00447C30;
    lab::MockVT vt;
    vt.set(26, (void*)&lab::MockU32<26, uint32_t>::fn);
    vt.set(27, (void*)&lab::MockU32<27>::fn);
    vt.set(29, (void*)&lab::MockU32<29>::fn);
    vt.set(10, (void*)&lab::MockU32<10>::fn);
    vt.set(11, (void*)&lab::MockU32<11>::fn);
    vt.set(13, (void*)&lab::MockU32<13, uint32_t, uint32_t>::fn);
    vt.set(12, (void*)&lab::MockU32<12, uint32_t>::fn);
    alignas(16) uint8_t self[0x40];
    alignas(16) uint8_t arena[0x200];
    lab::Scene sc;
    sc.add(self, sizeof self);
    sc.add(arena, sizeof arena);
    static const uint32_t ids[] = {1, 2, 4, 8, 16, 32, 64, 0, 3, 5, 6, 7, 9, 15, 17, 31, 33, 63, 65, 66, 0x80000000u, 0xFFFFFFFFu, 0x41u, 0x101u};
    for (int i = 0; i < 6000; ++i) {
        lab::fill(c.rng, self, sizeof self);
        lab::fill(c.rng, arena, sizeof arena);
        lab::putp(self, 0, vt.slot);
        uint8_t* msg = arena + 1 + (c.rng.u32() & 0x7F);                    // low pointer byte varies; the message fields stay inside the arena
        uint32_t id = (i & 3) == 3 ? c.rng.u32() : ids[c.rng.u32() % (sizeof ids / sizeof ids[0])];
        lab::put32(msg, 0x10, id);
        if ((c.rng.u32() & 3) == 0) lab::put32(msg, 0x14, 0);               // msg->0x14 == 0 for the id-64 flag
        lab::Both(c, sc, c.rng.u32(), [&] { return original(self, msg); }, [&] { return h2::impl::ZAllocMany_vf184(self, nullptr, msg); });
    }
}

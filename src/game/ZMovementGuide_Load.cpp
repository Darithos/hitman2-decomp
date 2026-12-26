// ZMovementGuide_Load -- 0x00459620 -- zmovement.cpp: Load(ZSaveGame&): base-class load 0x004587E0(this, stream), then the stream readers fill the guide's fields (every reader is __thiscall on the stream, ONE
// stack argument = the destination ADDRESS, RET 4): dword this+0x44C (0x0042BDE0), two dwords into the function's own frame (a local A and the argument slot a1 itself, which is overwritten), 12-byte vectors
// this+0x458 / this+0x464 (0x0042BEA0), dword this+0x474, bytes this+0x478 / 0x479 (0x0042BE20), vector this+0x47A, bytes this+0x486 / 0x487 / 0x488 / 0x489. Then two lookups through the engine object
// ([[0x006A8C64]+0x98], the global is RE-READ before each call): [this+0x454] = 0x00424330(engine, B) and [this+0x450] = 0x00424330(engine, A), where B = the dword read into the argument slot and A = the local.
//
//   uint32_t __thiscall ZMovementGuide_Load(void* this, void* stream);   // RET 4; EAX = (0x00424330 result & 0xFFFFFF00) | 1   (`mov al,1` after the last call)
//
// WRITES ITS OWN ARGUMENT SLOT: the original reads the third dword straight into [esp+0x10] (= a1 after the three pushes) and reloads it as B; here B is a local (callee-pop RET 4: the caller cannot observe the slot).
// The callee 0x00424330 (`mov ecx,[ecx+4] ; jmp 0x00428470`) writes EAX on every path (`mov eax,[esp+4]` first), so a plain call returns the callee's full EAX in the upper bits. No virtual calls, no EDX use.
// Verified in the function lab (tests/lab/ZMovementGuide_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMovementGuide_Load(void* self, void* /*edx*/, void* stream) {
    uint32_t a = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));   // the pushed ECX slot: overwritten by the reader below before it is used
    uint32_t b = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)); // the argument slot: overwritten by the reader below
    auto at = [&](uintptr_t off) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(static_cast<uint8_t*>(self) + off)); };
    auto addr = [](const uint32_t* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); };
    h2::callThis<uint32_t>(0x004587E0, self, reinterpret_cast<uintptr_t>(stream));
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0x44C));
    h2::callThis<uint32_t>(0x0042BDE0, stream, addr(&a));
    h2::callThis<uint32_t>(0x0042BDE0, stream, addr(&b));
    h2::callThis<uint32_t>(0x0042BEA0, stream, at(0x458));
    h2::callThis<uint32_t>(0x0042BEA0, stream, at(0x464));
    h2::callThis<uint32_t>(0x0042BDE0, stream, at(0x474));
    h2::callThis<uint32_t>(0x0042BE20, stream, at(0x478));
    h2::callThis<uint32_t>(0x0042BE20, stream, at(0x479));
    h2::callThis<uint32_t>(0x0042BEA0, stream, at(0x47A));
    h2::callThis<uint32_t>(0x0042BE20, stream, at(0x486));
    h2::callThis<uint32_t>(0x0042BE20, stream, at(0x487));
    h2::callThis<uint32_t>(0x0042BE20, stream, at(0x488));
    h2::callThis<uint32_t>(0x0042BE20, stream, at(0x489));
    const uint32_t keyB = b;
    void* eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    h2::wr<uint32_t>(self, 0x454, h2::callThis<uint32_t>(0x00424330, eng, keyB));
    const uint32_t keyA = a;
    eng = h2::rdp(h2::gp(0x006A8C64), 0x98);
    const uint32_t last = h2::callThis<uint32_t>(0x00424330, eng, keyA);
    h2::wr<uint32_t>(self, 0x450, last);
    return (last & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl

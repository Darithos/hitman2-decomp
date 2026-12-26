// FUN_00416c90 -- 0x00416C90 -- cconfiguration.cpp (module guess, census r1225; referenced by a slot of the table at 0x0063BEC0 (dword 0x0063BEF8,
// slot 14 of that vtable) and by no direct call): sends a message (0x3039) to the window [this+0x7D4] with a freshly allocated 8-byte packet
// {size = a3, data}: for codes 4 / 5 / 7 / 8 / 9 the data word is a2 itself, otherwise a copy of a3 bytes from a2 (a new block; 0 when a2 is 0).
// Codes 1 / 4 / 5 / 7 / 8 / 9 / 10 go through SendMessageA (IAT 0x0063B24C) and return its result; all the others through PostMessageA
// (IAT 0x0063B248), retried after this->vf61(100.0f) for as long as it returns 0. Nothing happens unless the byte [this+0x1898] is set and
// [this+0x7D4] is not 0.
//   uint32_t __thiscall FUN_00416c90(void* this, uint32_t code, const void* data, uint32_t size);   // RET 0xC; ECX is read first (mov ebx,ecx).
// EAX: entry EAX with AL = 0 when [this+0x1898] is 0 (`mov al,[ebx+0x1898]` only: entryEax), 0 when [this+0x7D4] is 0 (the loaded dword), else
// SendMessageA's / PostMessageA's full result.
// The original's `jmp [ecx*4 + 0x00416D90]` through the byte table 0x00416D98 (code - 1 = 0..9: 0,1,1,0,0,1,0,0,0,0; read from the exe bytes)
// is written as a switch (jump table -> switch, rule (ai)); codes outside 1..10 take the PostMessageA branch (the `ja` at 0x00416D20).
// Callees: 0x004DFA10 (operator-new style allocator, cdecl 1 argument, ECX not an input: its first instruction writes ECX) at 0x00416CB4 and
// 0x00416CF2; vf61 (+0xF4) of this pops 1 (frame evidence: the loop 0x00416D65..0x00416D86 pushes 0x42C80000 for it and nothing pops it but the
// callee, any other count would move ESP per iteration before `pop edi .. ret 0xC`); the two APIs are __stdcall with 4 arguments (RET 0xC follows
// SendMessageA directly). Receiver of vf61: this (the class of the table 0x0063BEC0; `receiver unknown slot 61` in the sense of rule (aw)).
// The copy is `rep movsd ; rep movsb` of [packet] bytes (re-read after the second allocation): memcpy of the same count, the source a2.
// [this+0x7D4] is re-read before each API call, PostMessageA's address is read once (the original keeps it in ESI).
// Verified in the function lab (tests/lab/FUN_00416c90.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00416c90(void* self, uint32_t entryEax, uint32_t code, const void* data, uint32_t size) {
    typedef uint32_t(__stdcall * Msg)(uint32_t, uint32_t, uint32_t, void*);
    if (h2::rd<uint8_t>(self, 0x1898) == 0) return entryEax & 0xFFFFFF00u;
    const uint32_t hwnd0 = h2::rd<uint32_t>(self, 0x7D4);
    if (hwnd0 == 0) return 0u;
    uint8_t* pkt = h2::callCdecl<uint8_t*>(0x004DFA10, 8u);
    h2::wr<uint32_t>(pkt, 0, size);
    if (code == 7 || code == 9 || code == 8 || code == 4 || code == 5) {
        h2::wr<uint32_t>(pkt, 4, (uint32_t)(uintptr_t)data);
    } else {
        h2::wr<uint32_t>(pkt, 4, 0u);
        if (data != nullptr) {
            uint8_t* copy = h2::callCdecl<uint8_t*>(0x004DFA10, size);
            memcpy(copy, data, h2::rd<uint32_t>(pkt, 0));
            h2::wr<uint32_t>(pkt, 4, (uint32_t)(uintptr_t)copy);
        }
    }
    switch (code) {
        case 1: case 4: case 5: case 7: case 8: case 9: case 10: {
            const Msg send = (Msg)(uintptr_t)h2::g<uint32_t>(0x0063B24C);
            return send(h2::rd<uint32_t>(self, 0x7D4), 0x3039u, code, pkt);
        }
        default: break;
    }
    const Msg post = (Msg)(uintptr_t)h2::g<uint32_t>(0x0063B248);
    uint32_t r = post(h2::rd<uint32_t>(self, 0x7D4), 0x3039u, code, pkt);
    while (r == 0) {
        h2::vcall<uint32_t>(self, 61, 0x42C80000u);
        r = post(h2::rd<uint32_t>(self, 0x7D4), 0x3039u, code, pkt);
    }
    return r;
}

} // namespace h2::impl

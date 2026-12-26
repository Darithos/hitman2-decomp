// FUN_004fe9b0 -- 0x004FE9B0 -- vtable method (data reference 0x00655ED4): convert the geom pointer at this+0x6E to a reference id through the engine object and register a UI action with it
// (Ghidra names the callees ZEngineDataBase::GeomPtrToRef = 0x00424310 and AddCUIAction = 0x004FE9F0).
//
//   uint32_t __thiscall FUN_004fe9b0(void* this);       // plain RET, no stack argument; EAX = the result of 0x004FE9F0 (all of EAX)
//
//   eng = *(g_pSysInterface + 0x98);                      // global 0x006A8C64 (pointer, read once, no null test); `mov ecx,[0x6a8c64] ; mov ecx,[ecx+0x98]`
//   id  = 0x00424310(eng /*ECX*/, *(this+0x6E));          // __thiscall, ONE stack argument (RET 4: `mov ecx,[ecx+4] ; jmp 0x004283E0`, RET 4 on every path)
//   return 0x004FE9F0(*(this+0x6E) /*ECX, re-read*/, *(this+0x85) /*EDX*/,   // __fastcall-like: ECX and EDX are inputs, SIX stack arguments (RET 0x18):
//                     *(this+0x85), 6, (uint16)*(this+0x7E), id, 0x64, 0x0A);  // push 0xa ; push 0x64 ; push this+0x6e ; call GeomPtrToRef (pops only its argument: 0xa and 0x64 stay) ; ... ; push eax ; push edx ; push 6 ; push edi
//
// The two constants 0x0A and 0x64 are pushed BEFORE the first call and stay on the stack as the last two arguments of the second one (the callee 0x00424310 -> 0x004283E0 pops only 4 bytes: the
// reading "5 pushes for the first call" is wrong; Ghidra's pseudo-C agrees: GeomPtrToRef(eng, geom) then AddCUIAction(a, 6, word, id, 100, 10)). The word at this+0x7E is zero-extended (`xor edx,edx ; mov dx,..`).
// Callee-EAX: 0x004FE9F0 writes EAX before every `ret` (it starts with `mov eax,[edi]`) and does not read the caller's EAX; 0x00424310 / 0x004283E0 / 0x00428370 write all of EAX on every path. No preload needed.
// Note the second read of this+0x6E after the first call (`mov ecx,[esi+0x6e]`): it is re-read, not kept. The first read (into EAX) happens before the global is loaded.
// No direct caller (vtable slot only): the convention comes from the asm (`mov esi,ecx`, no stack argument, plain `ret`).
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/FUN_004fe9b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004fe9b0(void* self, void* /*edx*/) {
    const uint32_t geom = h2::rd<uint32_t>(self, 0x6E);                                   // mov eax,[esi+0x6e]
    void* const eng = h2::rdp(h2::gp(0x006A8C64), 0x98);                                  // mov ecx,[0x6a8c64] ; mov ecx,[ecx+0x98]
    const uint32_t edi = h2::rd<uint32_t>(self, 0x85);                                    // mov edi,[esi+0x85]
    const uint32_t id = h2::callThis<uint32_t>(0x00424310, eng, geom);
    const uint32_t geom2 = h2::rd<uint32_t>(self, 0x6E);                                  // mov ecx,[esi+0x6e] : re-read
    const uint32_t word = h2::rd<uint16_t>(self, 0x7E);                                   // xor edx,edx ; mov dx,[esi+0x7e]
    return reinterpret_cast<uint32_t(__fastcall*)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t)>(h2::resolveCall(0x004FE9F0))(
        geom2, edi, edi, 6u, word, id, 0x64u, 0x0Au);
}

} // namespace h2::impl

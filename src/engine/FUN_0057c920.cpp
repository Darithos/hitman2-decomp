// FUN_0057c920 -- 0x0057C920 -- registered script method (a pointer in the method list of the Dialog_If interface, pushed by addMethodDefinitions): run RemoveText on this and return its EAX.
//
//   uint32_t __thiscall FUN_0057c920(void* this, uint32_t unused);     // RET 4 (the one pushed argument is never read); EAX = RemoveText's EAX
//
//   return RemoveText(this);       // `call 0x0057C840 ; ret 4`: __thiscall, no stack argument (RET 0), ECX passes through untouched
//
// Callers: 0x0057C048 (FUN_0057BF20) and 0x0057B1E1 (direct calls), data reference 0x0057A694 (addMethodDefinitions). The callee 0x0057C840 (RemoveText, 217 bytes) writes ALL of EAX on every path
// (every path runs through `mov eax,[esi+0xB1]` at 0x0057C8D9) and never reads EAX or EDX on entry, so a plain call is exact.
// Verified in the function lab (tests/lab/FUN_0057c920.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0057c920(void* self, void* /*edx*/, uint32_t /*unused*/) {
    return h2::callThis<uint32_t>(0x0057C840, self);
}

} // namespace h2::impl

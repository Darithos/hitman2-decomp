// ZConditionListIf::addMethodDefinitions -- 0x00586FC0 -- registers the script interface's 18 call methods: while the
// context's status byte (ctx->0x0C) is non-zero, calls registerCallMethod (0x00586F80, __thiscall, RET 4, on this) with
// each method-table address in turn; the byte is re-read after every call (the callee may clear it on overflow).
//
//   uint32_t __thiscall ZConditionListIf_addMethodDefinitions(ZConditionListIf* this, Ctx* ctx);   // RET 4
//
// EAX at return (partial writes, R1):
//   stopped on a zero status byte: AL = 0 (the `mov al,[esi+0xc]`), bits 8..31 = the EAX before that load, i.e. the
//   caller's EAX on entry (`entryEax`) before the first call, else the previous registerCallMethod result;
//   all 18 calls done: the last registerCallMethod result (that callee writes all of EAX on every path: `mov eax,[..]`
//   + `inc eax`, or the result of the `call eax` null handler).
// Verified in the function lab (tests/lab/ZConditionListIf_addMethodDefinitions.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;

uint32_t __fastcall ZConditionListIf_addMethodDefinitions(void* self, uint32_t entryEax, void* ctx) {
    static const uint32_t kMethods[18] = {
        0x00587180u, 0x005872A0u, 0x005872F0u, 0x005873A0u, 0x00587450u, 0x00587500u,
        0x005875B0u, 0x005876A0u, 0x005876F0u, 0x00587770u, 0x00587870u, 0x00587970u,
        0x00587A50u, 0x00587B30u, 0x00587C00u, 0x00587D70u, 0x00587DE0u, 0x00482D70u,
    };
    uint32_t eax = entryEax;
    for (int i = 0; i < 18; ++i) {
        const uint8_t st = rd<uint8_t>(ctx, 0x0C);
        eax = (eax & 0xFFFFFF00u) | st;
        if (st == 0) return eax;
        eax = h2::callThis<uint32_t>(0x00586F80u, self, kMethods[i]);   // registerCallMethod
    }
    return eax;
}

} // namespace h2::impl

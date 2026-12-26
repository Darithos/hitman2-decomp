// FUN_00415e10 -- 0x00415E10 -- cconfiguration.cpp (module guess, prep17-near 0x00415D60): the game's structured-exception translator. It writes a crash
// report through the game's log printf 0x00415D60 (variadic __cdecl; each format string's conversions match the dwords pushed for it): the time
// (time 0x005A1D58 into the local, ctime 0x005A1D3F of it), the EXCEPTION_RECORD (code + its name from 0x00415BC0, flags, address + its module
// name from 0x00415C70, the parameter count and each ExceptionInformation dword, the nested-record pointer) and the CONTEXT groups whose
// ContextFlags bits are set (integer 0x10002, control 0x10001, segments 0x10004, debug 0x10010, float 0x10008; Dr6 is printed twice for
// Dr6 and Dr7: the original passes the format 0x00683C2C for both).
// Census r1225 (no Ghidra function); referenced only by `push 0x00415E10 ; call 0x005A1E34 ; add esp,4` at 0x00416966 (the CConfiguration ctor
// registers it as the handler kept in 0x006B675C: the translator slot of the static CRT, signature (unsigned code, EXCEPTION_POINTERS*)).
//
//   uint32_t __cdecl FUN_00415e10(uint32_t code, EXCEPTION_POINTERS* ep);   // plain RET; reads [esp+8] (ep) only, never `code`; ECX / EDX
//                                                                            // are written before use (`push ecx` only reserves the time_t local)
// EAX AT THE RET: the result of the last 0x00415D60 call of a CONTEXT group that printed, or ContextFlags (ep->ContextRecord->ContextFlags, loaded
// into EAX by the first group test) when no group printed. 0x00415D60 sets all of EAX itself on every path
// (`xor eax,eax` before its own calls), so the caller's EAX at the call does not leak.
// Callees: 0x005A1D58 time(time_t*) / 0x005A1D3F ctime(const time_t*) (CRT, __cdecl, ECX not read); 0x00415BC0 (ECX = code: the name table
// lookup, plain RET, writes all of EAX) and 0x00415C70 (ECX = an address: VirtualQuery + GetModuleFileNameA, plain RET) take ECX only;
// none of them reads EDX on entry.
// Verified in the function lab (tests/lab/FUN_00415e10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
inline uint32_t FUN_00415e10_P(uint32_t fmt) { return h2::callCdecl<uint32_t>(0x00415D60, fmt); }
inline uint32_t FUN_00415e10_P(uint32_t fmt, uint32_t a) { return h2::callCdecl<uint32_t>(0x00415D60, fmt, a); }
inline uint32_t FUN_00415e10_P(uint32_t fmt, uint32_t a, uint32_t b) { return h2::callCdecl<uint32_t>(0x00415D60, fmt, a, b); }
} // namespace

uint32_t __cdecl FUN_00415e10(uint32_t /*code*/, void* ep) {
    uint32_t t;                                                  // the time_t local (`push ecx`), written by time() before ctime reads it
    h2::callCdecl<uint32_t>(0x005A1D58, &t);
    const uint32_t when = h2::callCdecl<uint32_t>(0x005A1D3F, &t);
    FUN_00415e10_P(0x00683FC0, when);                            // "\n\nException intercepted on: %s~~~..."

    // ep->ExceptionRecord (ep+0) is re-read for every field, as the original does
    FUN_00415e10_P(0x00683FA4, h2::rd<uint32_t>(ep, 0));         // "Exception Record (0x%x):\n"
    const uint32_t code = h2::rd<uint32_t>(h2::rdp(ep, 0), 0);
    const uint32_t name = h2::callThis<uint32_t>(0x00415BC0, (const void*)(uintptr_t)code);
    FUN_00415e10_P(0x00683F8C, code, name);                      // "   Code  : 0x%x (%s)\n"
    const uint32_t flags = h2::rd<uint32_t>(h2::rdp(ep, 0), 4);
    FUN_00415e10_P(0x00683F40, flags, flags ? 0x00683F70u : 0x00683F58u);   // Non-Continuable / Continuable
    const uint32_t mod = h2::callThis<uint32_t>(0x00415C70, (const void*)(uintptr_t)h2::rd<uint32_t>(h2::rdp(ep, 0), 0xC));
    FUN_00415e10_P(0x00683F28, h2::rd<uint32_t>(h2::rdp(ep, 0), 0xC), mod);   // "   Addr  : 0x%x (%s)\n" (address re-read after the call)
    FUN_00415e10_P(0x00683F18, h2::rd<uint32_t>(h2::rdp(ep, 0), 0x10) ? 0x006A537Cu : 0x00680EA0u);   // "   Info  : %s\n" ("" / "None")
    {
        const uint8_t* rec = (const uint8_t*)h2::rdp(ep, 0);
        uint32_t n = h2::rd<uint32_t>(rec, 0x10);
        for (uint32_t i = 0; i < n;) {                           // unsigned compare (jbe / jb)
            FUN_00415e10_P(0x00683F04, h2::rd<uint32_t>(rec, 0x14 + 4 * i));   // "         : 0x%x\n"
            rec = (const uint8_t*)h2::rdp(ep, 0);
            n = h2::rd<uint32_t>(rec, 0x10);
            ++i;
        }
    }
    const uint32_t parent = h2::rd<uint32_t>(h2::rdp(ep, 0), 8);
    FUN_00415e10_P(0x00683EC4, parent, parent ? 0x00683EECu : 0x00683EDCu);   // "   Parent: 0x%x (%s)\n"
    FUN_00415e10_P(0x00683EC0);                                  // "\n\n"
    FUN_00415e10_P(0x00683EAC);                                  // "Processor Record:\n"
    FUN_00415e10_P(0x00683E94, h2::rd<uint32_t>(h2::rdp(ep, 4), 0));   // "   Context Flags: 0x%x\n"

    // ep->ContextRecord (ep+4), re-read for every field. The first group test loads ContextFlags into EAX (`mov eax,[ecx] ; test eax,0x10002`):
    // that value is the function's EAX when no group prints anything (the later tests use `test dword ptr [reg],imm` and leave EAX alone).
    uint32_t r = h2::rd<uint32_t>(h2::rdp(ep, 4), 0);
    if (r & 0x10002u) {                                          // CONTEXT_INTEGER
        FUN_00415e10_P(0x00683E78);
        FUN_00415e10_P(0x00683E60, h2::rd<uint32_t>(h2::rdp(ep, 4), 0xB0));   // Eax
        FUN_00415e10_P(0x00683E48, h2::rd<uint32_t>(h2::rdp(ep, 4), 0xA4));   // Ebx
        FUN_00415e10_P(0x00683E30, h2::rd<uint32_t>(h2::rdp(ep, 4), 0xAC));   // Ecx
        FUN_00415e10_P(0x00683E18, h2::rd<uint32_t>(h2::rdp(ep, 4), 0xA8));   // Edx
        FUN_00415e10_P(0x00683E00, h2::rd<uint32_t>(h2::rdp(ep, 4), 0xA0));   // Esi
        r = FUN_00415e10_P(0x00683DE8, h2::rd<uint32_t>(h2::rdp(ep, 4), 0x9C));   // Edi
    }
    if (h2::rd<uint32_t>(h2::rdp(ep, 4), 0) & 0x10001u) {        // CONTEXT_CONTROL
        FUN_00415e10_P(0x00683DCC);
        FUN_00415e10_P(0x00683DB4, h2::rd<uint32_t>(h2::rdp(ep, 4), 0xB4));   // Ebp
        const uint32_t eipMod = h2::callThis<uint32_t>(0x00415C70, (const void*)(uintptr_t)h2::rd<uint32_t>(h2::rdp(ep, 4), 0xB8));
        FUN_00415e10_P(0x00683D94, h2::rd<uint32_t>(h2::rdp(ep, 4), 0xB8), eipMod);   // Eip (re-read after the call)
        FUN_00415e10_P(0x00683D7C, h2::rd<uint32_t>(h2::rdp(ep, 4), 0xC4));   // Esp
        FUN_00415e10_P(0x00683D64, h2::rd<uint32_t>(h2::rdp(ep, 4), 0xC0));   // EFlags
        FUN_00415e10_P(0x00683D4C, h2::rd<uint32_t>(h2::rdp(ep, 4), 0xBC));   // SegCs
        r = FUN_00415e10_P(0x00683D34, h2::rd<uint32_t>(h2::rdp(ep, 4), 0xC8));   // SegSs
    }
    if (h2::rd<uint32_t>(h2::rdp(ep, 4), 0) & 0x10004u) {        // CONTEXT_SEGMENTS
        FUN_00415e10_P(0x00683D20);
        FUN_00415e10_P(0x00683D08, h2::rd<uint32_t>(h2::rdp(ep, 4), 0x8C));   // SegGs
        FUN_00415e10_P(0x00683CF0, h2::rd<uint32_t>(h2::rdp(ep, 4), 0x90));   // SegFs
        FUN_00415e10_P(0x00683CD8, h2::rd<uint32_t>(h2::rdp(ep, 4), 0x94));   // SegEs
        r = FUN_00415e10_P(0x00683CC0, h2::rd<uint32_t>(h2::rdp(ep, 4), 0x98));   // SegDs
    }
    if (h2::rd<uint32_t>(h2::rdp(ep, 4), 0) & 0x10010u) {        // CONTEXT_DEBUG_REGISTERS
        FUN_00415e10_P(0x00683CA4);
        FUN_00415e10_P(0x00683C8C, h2::rd<uint32_t>(h2::rdp(ep, 4), 0x04));   // Dr0
        FUN_00415e10_P(0x00683C74, h2::rd<uint32_t>(h2::rdp(ep, 4), 0x08));   // Dr1
        FUN_00415e10_P(0x00683C5C, h2::rd<uint32_t>(h2::rdp(ep, 4), 0x0C));   // Dr2
        FUN_00415e10_P(0x00683C44, h2::rd<uint32_t>(h2::rdp(ep, 4), 0x10));   // Dr3
        FUN_00415e10_P(0x00683C2C, h2::rd<uint32_t>(h2::rdp(ep, 4), 0x14));   // Dr6
        r = FUN_00415e10_P(0x00683C2C, h2::rd<uint32_t>(h2::rdp(ep, 4), 0x18));   // Dr7, printed with the Dr6 format (as the original)
    }
    if (h2::rd<uint32_t>(h2::rdp(ep, 4), 0) & 0x10008u) {        // CONTEXT_FLOATING_POINT
        FUN_00415e10_P(0x00683C10);
        FUN_00415e10_P(0x00683BF4, h2::rd<uint32_t>(h2::rdp(ep, 4), 0x1C));   // ControlWord
        FUN_00415e10_P(0x00683BD8, h2::rd<uint32_t>(h2::rdp(ep, 4), 0x20));   // StatusWord
        FUN_00415e10_P(0x00683BBC, h2::rd<uint32_t>(h2::rdp(ep, 4), 0x24));   // TagWord
        FUN_00415e10_P(0x00683BA0, h2::rd<uint32_t>(h2::rdp(ep, 4), 0x28));   // ErrorOffset
        FUN_00415e10_P(0x00683B84, h2::rd<uint32_t>(h2::rdp(ep, 4), 0x2C));   // ErrorSelector
        FUN_00415e10_P(0x00683B68, h2::rd<uint32_t>(h2::rdp(ep, 4), 0x30));   // DataOffset
        r = FUN_00415e10_P(0x00683B4C, h2::rd<uint32_t>(h2::rdp(ep, 4), 0x34));   // DataSelector
    }
    return r;
}

} // namespace h2::impl

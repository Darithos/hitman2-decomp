// CreateConsoleCommand (0x004E3D40; the Ghidra symbol sits under ConstrainedParticleSystem) -- when the first particle system registers, create the two console-command objects
// (counterpart of DeleteConsoleCommand 0x004E3E20, which runs when the last one goes away).
//
//   uint32_t __fastcall CreateConsoleCommand(void);          // plain RET, no stack arguments; ECX / EDX are not used by the original (`push ecx` only reserves a frame slot)
//
// c = [0x006AECCC];  [0x006AECCC] = c + 1;                  // a use counter (global, read-modify-write)
// if (c != 0) return c + 1;                                  // EAX = the incremented counter (`inc eax`)
// p1 = cdecl 0x004DFA10(0x108);   o1 = p1 ? callThis(0x005B3510, p1, 0x0068BD18, 0, 0x006AECC0) : 0;       // RET 12; the three arguments are ADDRESSES of globals / 0
// sys = [0x006A8C64];  [0x006AECC4] = o1;  sys.vf67(o1);    // vtable +0x10C, __thiscall, 1 stack arg (RET 4); g_pSysInterface is used unchecked, the vtable is read AFTER the store
// p2 = cdecl 0x004DFA10(0x108);   o2 = p2 ? callThis(0x005B3510, p2, 0x0068BD10, 0, 0x0068BC24) : 0;
// sys = [0x006A8C64] (RE-READ);  [0x006AECC8] = o2;  return sys.vf67(o2);
//
// EAX AT THE RET: the counter path returns c + 1; otherwise EAX is the RESULT OF THE LAST VIRTUAL CALL (callee-EAX): sys.vf67 is a method of the system-interface object (unknown/any class
// for the audit) that may return without writing EAX, in which case EAX is what it was at the call: o2 (`push eax` leaves it unchanged; o2 = the constructor result or 0). The call goes
// through a naked thunk that preloads ECX and EAX like the original (CallThisEax1); the lab mock sometimes returns its ENTRY EAX unchanged. The result of 0x005B3510 (constructor, single
// `ret 0xC` after `mov eax,esi`) is stored as is. Both new objects are allocated with the global allocator helper, cdecl, 1 stack argument (add esp,4).
// Globals: 0x006AECCC (counter, rw), 0x006AECC4 / 0x006AECC8 (written), 0x006A8C64 (pointer, read twice); 0x0068BD18, 0x0068BD10, 0x0068BC24, 0x006AECC0 are passed by ADDRESS (h2::gaddr).
// The MSVC 6 exception frame (push -1 / handler / fs:[0]) is not reproduced (not observable).
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_CreateConsoleCommand.cpp).
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline void* P(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline uint32_t A(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall CreateConsoleCommand_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ConstrainedParticleSystem_CreateConsoleCommand(void* /*ecx*/, void* /*edx*/) {
    const uint32_t c = h2::g<uint32_t>(0x006AECCC);
    h2::gset<uint32_t>(0x006AECCC, c + 1u);
    if (c != 0u) return c + 1u;

    const uint32_t p1 = h2::callCdecl<uint32_t>(0x004DFA10, 0x108u);
    uint32_t o1 = 0u;
    if (p1 != 0u) o1 = h2::callThis<uint32_t>(0x005B3510, P(p1), A(h2::gaddr(0x0068BD18)), 0u, A(h2::gaddr(0x006AECC0)));
    void* sys = h2::gp(0x006A8C64);
    h2::gset<uint32_t>(0x006AECC4, o1);
    uint32_t vt = rd<uint32_t>(sys, 0);
    CreateConsoleCommand_CallThisEax1(static_cast<uintptr_t>(rd<uint32_t>(P(vt), 0x10C)), A(sys), o1, o1);

    const uint32_t p2 = h2::callCdecl<uint32_t>(0x004DFA10, 0x108u);
    uint32_t o2 = 0u;
    if (p2 != 0u) o2 = h2::callThis<uint32_t>(0x005B3510, P(p2), A(h2::gaddr(0x0068BD10)), 0u, A(h2::gaddr(0x0068BC24)));
    sys = h2::gp(0x006A8C64);
    h2::gset<uint32_t>(0x006AECC8, o2);
    vt = rd<uint32_t>(sys, 0);
    return CreateConsoleCommand_CallThisEax1(static_cast<uintptr_t>(rd<uint32_t>(P(vt), 0x10C)), A(sys), o2, o2);
}

} // namespace h2::impl

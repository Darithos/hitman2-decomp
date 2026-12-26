// DeleteConsoleCommand (0x004E3E20; the Ghidra symbol sits under ConstrainedParticleSystem) -- release the two console-command objects when the last user goes away.
//
//   uint32_t __fastcall DeleteConsoleCommand(void);          // plain RET, no stack arguments; ECX is not used on entry. EAX: see below
//
// if (--[0x006AECCC] != 0) return;                          // a use counter (global, wraps from 0 to 0xFFFFFFFF)
// sys = [0x006A8C64];                                       // g_pSysInterface (global POINTER, may be null)
// if (sys) sys.vf68([0x006AECC4]);                          // vtable +0x110, __thiscall, 1 stack arg (RET 4); sys is RE-READ after the call
// obj = [0x006AECC4]; if (obj) { obj.vf0(1); sys = [0x006A8C64]; }       // scalar-deleting destructor, argument 1; then sys is re-read again
// [0x006AECC4] = 0;
// if (sys) sys.vf68([0x006AECC8]);
// obj = [0x006AECC8]; if (obj) obj.vf0(1);
// [0x006AECC8] = 0;
// Globals: 0x006AECCC (counter, read-modify-write), 0x006A8C64 / 0x006AECC4 / 0x006AECC8 (pointers; the last two are written to 0). Declared in the lab test (Scene::global / globalPtr).
//
// EAX AT THE RET (callee-EAX + entry-EAX): the counter path returns the caller EAX unchanged (`entryEax`). Otherwise EAX is whatever the last executed instruction left: the result of the
// last virtual call, or `mov eax,[ecx]` / `mov eax,[0x6AECC4]` when the following block is skipped. The callees are virtual methods of unknown classes that may return without writing
// EAX, so every call goes through a small naked thunk that preloads ECX and EAX like the original (EAX = the vtable pointer, or the object pointer for the destructor call);
// the lab mocks sometimes return their entry EAX unchanged to prove it.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_DeleteConsoleCommand.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument that may return without writing EAX
__declspec(naked) uint32_t __stdcall DeleteConsoleCommand_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uintptr_t slotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
uint32_t ptrBits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ConstrainedParticleSystem_DeleteConsoleCommand(void* /*ecx*/, uint32_t entryEax) {
    const uint32_t n = h2::g<uint32_t>(0x006AECCC) - 1;
    h2::gset<uint32_t>(0x006AECCC, n);
    if (n != 0) return entryEax;
    uint32_t eax = entryEax;
    void* ecx = h2::gp(0x006A8C64);
    if (ecx) {
        const uint32_t edx = h2::g<uint32_t>(0x006AECC4);
        eax = h2::rd<uint32_t>(ecx, 0);                                          // mov eax,[ecx]: the vtable pointer is EAX at the call
        eax = DeleteConsoleCommand_CallEax1(slotFn(ecx, 68), ptrBits(ecx), eax, edx);
        ecx = h2::gp(0x006A8C64);
    }
    void* obj = h2::gp(0x006AECC4);
    eax = ptrBits(obj);                                                          // mov eax,[0x6AECC4]
    if (obj) {
        eax = DeleteConsoleCommand_CallEax1(slotFn(obj, 0), ptrBits(obj), eax, 1u);   // mov ecx,eax: EAX still holds the object pointer at the call
        ecx = h2::gp(0x006A8C64);
    }
    h2::gset<uint32_t>(0x006AECC4, 0);
    if (ecx) {
        const uint32_t edx = h2::g<uint32_t>(0x006AECC8);
        eax = h2::rd<uint32_t>(ecx, 0);
        eax = DeleteConsoleCommand_CallEax1(slotFn(ecx, 68), ptrBits(ecx), eax, edx);
    }
    void* obj2 = h2::gp(0x006AECC8);
    if (obj2) {
        eax = h2::rd<uint32_t>(obj2, 0);
        eax = DeleteConsoleCommand_CallEax1(slotFn(obj2, 0), ptrBits(obj2), eax, 1u);
    }
    h2::gset<uint32_t>(0x006AECC8, 0);
    return eax;
}

} // namespace h2::impl

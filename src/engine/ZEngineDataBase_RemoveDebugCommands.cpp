// ZEngineDataBase_RemoveDebugCommands -- 0x004216D0 -- ZEngineDataBase::RemoveDebugCommands() (enginedatabase.cpp): unregister and delete the 22 debug console-command
// objects the engine database owns at this+0x5D2F .. this+0x5D83 (22 unaligned dword pointers, stride 4).
//
//   uint32_t __thiscall ZEngineDataBase::RemoveDebugCommands(void);   // plain RET, no stack arguments (caller: CloseDown 0x00421C33)
//
// sys = [0x006A8C64];                                       // g_pSysInterface (global POINTER, may be null); kept in ECX, re-read after every call
// for each field f (0x5D2F, 0x5D33, ..., 0x5D83):
//     if (sys) { sys.vf68(this->f); sys = [0x006A8C64]; }    // vtable +0x110, one stack argument (RET 4); the field is read for the argument ...
//     obj = this->f;                                         // ... and read AGAIN after the call
//     if (obj) { obj.vf0(1); sys = [0x006A8C64]; }           // scalar deleting destructor, argument 1
// (the last field's block does not re-read the global after its calls: nothing follows them).
// The PS2 build's RemoveDebugCommands is empty (8 bytes): the PC body is the PC build's own; nothing to compare.
//
// EAX AT THE RET (callee-EAX): what the last executed block left: for fields 0..20 `mov eax,[this+f]` (0 when null) or the destructor's EAX; in the last block the
// slot-68 call's EAX (when sys != 0) and then the destructor's EAX (when the last field != 0). The callees are virtual methods of classes the code does not name
// (g_pSysInterface's class; the command objects' classes), which may return without writing EAX, so every call whose EAX can reach the RET goes through a naked
// preload thunk that enters the callee with the original's EAX: the object pointer for the destructors of fields 0..20 (`mov ecx,eax`), the vtable pointer for the
// last block's two calls (`mov eax,[ecx]`). The slot-68 calls of blocks 0..20 are plain vcalls: their EAX is overwritten by `mov eax,[this+f]`.
// Slots: 68 = +0x110 of g_pSysInterface's vtable, 0 = the scalar deleting destructor of each command object (receivers' stored vtables are not known here: slot =
// displacement / 4). Every call pops its one push (the original has no frame and ends `pop esi ; ret`: see the test's limits).
// Written as C++ (no x87, no EDX use, no leftover pushes). Verified in the function lab (tests/lab/ZEngineDataBase_RemoveDebugCommands.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push arg ; mov ecx, ecxv ; mov eax, eaxIn ; call fn   -- a __thiscall virtual method with ONE stack argument (RET 4) that may return without writing EAX
__declspec(naked) uint32_t __stdcall RemoveDebugCommands_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t arg) {
    __asm {
        push dword ptr [esp + 16]
        mov  edx, [esp + 8]
        mov  ecx, [esp + 12]
        mov  eax, [esp + 16]
        call edx
        ret  16
    }
}
uintptr_t RemoveDebugCommands_SlotFn(const void* obj, unsigned slot) {
    return static_cast<uintptr_t>(h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(h2::rd<uint32_t>(obj, 0))), slot * 4));
}
uint32_t RemoveDebugCommands_Bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
} // namespace

uint32_t __fastcall ZEngineDataBase_RemoveDebugCommands(void* self, void* /*edx*/) {
    constexpr uintptr_t kSysIf = 0x006A8C64;          // g_pSysInterface
    constexpr unsigned kFirst = 0x5D2F, kLast = 0x5D83;
    void* sys = h2::gp(kSysIf);
    uint32_t eax = 0;
    for (unsigned f = kFirst; f < kLast; f += 4) {     // fields 0..20
        if (sys) {
            const uint32_t cmd = h2::rd<uint32_t>(self, f);
            h2::vcall<uint32_t>(sys, 68, cmd);         // call [eax+0x110]: EAX overwritten just below
            sys = h2::gp(kSysIf);
        }
        void* obj = h2::rdp(self, f);
        eax = RemoveDebugCommands_Bits(obj);           // mov eax,[esi+f]
        if (obj) {
            eax = RemoveDebugCommands_CallEax1(RemoveDebugCommands_SlotFn(obj, 0), RemoveDebugCommands_Bits(obj), eax, 1u);   // EAX = the object at the call
            sys = h2::gp(kSysIf);
        }
    }
    // the last field (0x5D83): no re-read of the global after its calls
    if (sys) {
        const uint32_t cmd = h2::rd<uint32_t>(self, kLast);
        eax = h2::rd<uint32_t>(sys, 0);                // mov eax,[ecx]: the vtable pointer is EAX at the call
        eax = RemoveDebugCommands_CallEax1(RemoveDebugCommands_SlotFn(sys, 68), RemoveDebugCommands_Bits(sys), eax, cmd);
    }
    void* obj = h2::rdp(self, kLast);
    if (obj) {
        eax = h2::rd<uint32_t>(obj, 0);                // mov eax,[ecx]
        eax = RemoveDebugCommands_CallEax1(RemoveDebugCommands_SlotFn(obj, 0), RemoveDebugCommands_Bits(obj), eax, 1u);
    }
    return eax;
}

} // namespace h2::impl

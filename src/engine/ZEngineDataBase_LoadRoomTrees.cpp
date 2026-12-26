// ZEngineDataBase::LoadRoomTrees -- 0x0041FDE0 -- load the room inside-tree (this->0xBA1) and the room collision tree (this->0xBA5) of the scene through g_pSysMem and the sound-style loader.
//
//   uint32_t __thiscall ZEngineDataBase_LoadRoomTrees(ZEngineDataBase* this);     // RET, no stack arguments; EAX: see below (`entryEax`: the first call may hand the caller's EAX back)
//
// id = 0x0041D330(this);                                        // __thiscall, RET 0: the size/id of the first tree, -1 = none
// if (id != -1) {
//     mark = [0x006A8C58].vf17(0x00FF8080);                     // g_pSysMem (global POINTER, unchecked): `call [eax+0x44]`, __thiscall, 1 stack argument (RET 4); pushes a profiler colour
//     buf = 0x004DFA10(id);                                     // cdecl, 1 argument (`push edi; call; add esp,4`), RET 0: allocator
//     this->0xBA1 = buf;
//     0x0041D3C0(this, buf, id);                                // __thiscall, 2 stack arguments (RET 8): fill the buffer
//     L = [[0x006A8C64]->0x18A0]->0x1C;                         // g_pSysInterface (global POINTER, unchecked), unchecked loads
//     L.vf2(this->0xBA1 /*re-read*/, id);                       // `call [eax+8]`, 2 stack arguments (RET 8)
//     [0x006A8C58].vf17(mark);                                  // g_pSysMem re-read, 1 stack argument
// }
// id = 0x0041D460(this);                                        // the same for the second tree:
// if (id != -1) { mark = [0x006A8C58].vf17(0x00FF8080); buf = 0x004DFA10(id); this->0xBA5 = buf; 0x0041D4F0(this, buf, id); L.vf3(this->0xBA5, id); [0x006A8C58].vf17(mark); }   // L.vf3 = `call [edx+0xC]`
//
// EAX AT THE RET (callee-EAX + entry-EAX): the LAST instruction that wrote EAX. With nothing but `cmp edi,-1; jz` between calls, EAX at every call is the previous call's result (or a load): the
// chain starts at `entryEax` (the first call, 0x0041D330, is entered with the caller's EAX), and the result is the last executed call's result (0x0041D460's if the second block is skipped,
// otherwise the last vf17). All of those callees are either unknown virtual methods (g_pSysMem / the loader object) or direct functions that could return without writing EAX, so every call goes through
// a naked thunk that preloads EAX with the value the original has at that point: the vtable pointer where it did `mov eax,[ecx]` (block 1: vf17 calls and vf2), the previous result where it loaded the
// vtable through EDX (block 2's vf17 calls), the value just loaded from this->0xBA5 for the vf3 call. The lab mocks are naked pass-throughs (also returning exactly -1, to drive the `cmp edi,-1` tests).
// Arities are read from the call sites (1 push for vf17 and 0x004DFA10, 2 pushes for vf2/vf3/0x0041D3C0/0x0041D4F0, none for 0x0041D330/0x0041D460). EDX/ECX at calls that do not load them are
// whatever the previous call left (unspecified): 0 is passed for EDX, `this` for the direct calls whose original ECX is `this`.
// NOT driven by the lab: null [sys->0x18A0] / null [that+0x1C] (unchecked loads). Global reads: 0x006A8C58 four times, 0x006A8C64 twice. The lab mocks every callee, so the real tree loaders (0x0041D3C0
// etc., which are not leaves) are not exercised. Verified in the function lab (tests/lab/ZEngineDataBase_LoadRoomTrees.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// ecx = ecxv ; edx = edxv ; eax = eaxIn ; push a1 ; call fn      (__thiscall virtual method with ONE stack argument, RET 4)
__declspec(naked) uint32_t __stdcall LoadRoomTrees_VCall1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1) {
    __asm {
        push dword ptr [esp + 20]
        mov  ecx, [esp + 12]
        mov  edx, [esp + 20]
        mov  eax, [esp + 16]
        call dword ptr [esp + 8]
        ret  20
    }
}
// ecx = ecxv ; edx = edxv ; eax = eaxIn ; push a2 ; push a1 ; call fn      (__thiscall virtual method with TWO stack arguments, RET 8)
__declspec(naked) uint32_t __stdcall LoadRoomTrees_VCall2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t edxv, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 24]       // a2
        push dword ptr [esp + 24]       // a1
        mov  ecx, [esp + 16]
        mov  edx, [esp + 24]
        mov  eax, [esp + 20]
        call dword ptr [esp + 12]
        ret  24
    }
}
// ecx = ecxv ; eax = eaxIn ; call fn      (original __thiscall callee without stack arguments, RET 0)
__declspec(naked) uint32_t __stdcall LoadRoomTrees_Call0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
// ecx = ecxv ; eax = eaxIn ; push a2 ; push a1 ; call fn      (original __thiscall callee with TWO stack arguments, RET 8)
__declspec(naked) uint32_t __stdcall LoadRoomTrees_Call2(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1, uint32_t a2) {
    __asm {
        push dword ptr [esp + 20]       // a2
        push dword ptr [esp + 20]       // a1
        mov  edx, [esp + 12]
        mov  ecx, [esp + 16]
        mov  eax, [esp + 20]
        call edx
        ret  20
    }
}
// eax = eaxIn ; push a1 ; call fn ; add esp,4      (original CDECL callee with ONE argument, RET 0; ECX/EDX are whatever the compiler has)
__declspec(naked) uint32_t __stdcall LoadRoomTrees_Cdecl1(uintptr_t fn, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 12]
        mov  edx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        add  esp, 4
        ret  12
    }
}
uint32_t bits(const void* p) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p)); }
void* ptr(uint32_t v) { return reinterpret_cast<void*>(static_cast<uintptr_t>(v)); }
uint32_t slotFn(uint32_t vt, unsigned byteOff) { return h2::rd<uint32_t>(ptr(vt), byteOff); }
} // namespace

uint32_t __fastcall ZEngineDataBase_LoadRoomTrees(void* self, uint32_t entryEax) {
    uint32_t eax = LoadRoomTrees_Call0(h2::resolveCall(0x0041D330), bits(self), entryEax);
    uint32_t edi = eax;
    if (edi != 0xFFFFFFFFu) {
        void* mem = h2::gp(0x006A8C58);
        uint32_t vt = h2::rd<uint32_t>(mem, 0);
        eax = LoadRoomTrees_VCall1(slotFn(vt, 0x44), bits(mem), vt, 0u, 0x00FF8080u);                  // mov eax,[ecx]: EAX = vtable pointer
        const uint32_t ebx = eax;
        eax = LoadRoomTrees_Cdecl1(h2::resolveCall(0x004DFA10), eax, edi);
        h2::wr<uint32_t>(self, 0xBA1, eax);
        eax = LoadRoomTrees_Call2(h2::resolveCall(0x0041D3C0), bits(self), eax, eax, edi);
        void* const sys = h2::gp(0x006A8C64);
        void* const loader = h2::rdp(h2::rdp(sys, 0x18A0), 0x1C);
        const uint32_t a1 = h2::rd<uint32_t>(self, 0xBA1);                                              // mov edx,[esi+0xBA1]: re-read after the call
        vt = h2::rd<uint32_t>(loader, 0);
        eax = LoadRoomTrees_VCall2(slotFn(vt, 8), bits(loader), vt, a1, a1, edi);                       // mov eax,[ecx]: EAX = vtable pointer, EDX = a1
        mem = h2::gp(0x006A8C58);
        vt = h2::rd<uint32_t>(mem, 0);
        eax = LoadRoomTrees_VCall1(slotFn(vt, 0x44), bits(mem), vt, a1, ebx);
    }
    eax = LoadRoomTrees_Call0(h2::resolveCall(0x0041D460), bits(self), eax);
    edi = eax;
    if (edi != 0xFFFFFFFFu) {
        void* mem = h2::gp(0x006A8C58);
        uint32_t vt = h2::rd<uint32_t>(mem, 0);                                                          // mov edx,[ecx]: EAX keeps the previous result
        eax = LoadRoomTrees_VCall1(slotFn(vt, 0x44), bits(mem), eax, vt, 0x00FF8080u);
        const uint32_t ebx = eax;
        eax = LoadRoomTrees_Cdecl1(h2::resolveCall(0x004DFA10), eax, edi);
        h2::wr<uint32_t>(self, 0xBA5, eax);
        eax = LoadRoomTrees_Call2(h2::resolveCall(0x0041D4F0), bits(self), eax, eax, edi);
        void* const sys = h2::gp(0x006A8C64);
        void* const loader = h2::rdp(h2::rdp(sys, 0x18A0), 0x1C);
        const uint32_t a1 = h2::rd<uint32_t>(self, 0xBA5);                                              // mov eax,[esi+0xBA5]: EAX = a1
        vt = h2::rd<uint32_t>(loader, 0);
        eax = LoadRoomTrees_VCall2(slotFn(vt, 0xC), bits(loader), a1, vt, a1, edi);
        mem = h2::gp(0x006A8C58);
        vt = h2::rd<uint32_t>(mem, 0);
        eax = LoadRoomTrees_VCall1(slotFn(vt, 0x44), bits(mem), eax, vt, ebx);
    }
    return eax;
}

} // namespace h2::impl

// SendActorExecuteAnimation -- 0x005276F0 -- send the "execute animation" message to an actor: register a message id through the engine object, then call virtual slot 70 of the actor.
// Called from ExecuteCutThroat 0x00523862, Execute 0x005245ED and Execute 0x00525D88 as `mov ecx,[esi+..] ; mov edx,<string> ; call` (nothing pushed).
//
//   uint32_t __fastcall SendActorExecuteAnimation(ZGEOM* actor /*ECX*/, const char* animName /*EDX*/);    // true register convention (ECX and EDX are inputs), plain RET, no stack argument
//
//   vt   = actor->vtable;                                                   // `mov edi,[esi]`: read BEFORE the registration call and kept in EDI across it
//   msg  = g_pSysInterface[+0x98]->0x004206E0(0x690454, 0, 0x6902F8, 0xF89);   // __thiscall, RET 0x10 (4 stack arguments: a name string, 0, a file string, a line number); ECX = the engine object
//   return vt[70](actor, msg, animName, 0);                                 // call [edi+0x118], ECX = actor, 3 stack arguments; EAX = its result (the last instruction)
//
// Globals: g_pSysInterface (0x006A8C64) is read once (a pointer; its +0x98 field is the engine object). 0x006902F8 / 0x00690454 are passed as ADDRESSES (string constants).
// Callee-EAX (R1): the virtual call is the last instruction, so its EAX is ours; a callee of unknown class may return without writing EAX, then the original returns the EAX it
// had at the call = msg (the result of 0x004206E0, pushed as the first argument and still in EAX): the call goes through a naked thunk that loads ECX, EDI (the vtable pointer
// read before the registration call), EAX = msg and the three stack arguments like the original (the lab mocks sometimes return without writing EAX or only AL).
// Verified in the function lab (tests/lab/SendActorExecuteAnimation.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// push edi ; mov ecx,obj ; mov edi,vt ; mov eax,msg ; push 0 ; push name ; push eax ; call [edi+0x118] ; pop edi      (EAX = msg at the call)
__declspec(naked) uint32_t __stdcall SendActor_Call118(void* /*obj*/, void* /*vt*/, uint32_t /*msg*/, const char* /*name*/) {
    __asm {
        push edi
        mov  ecx, [esp + 8]
        mov  edi, [esp + 12]
        mov  eax, [esp + 16]
        mov  edx, [esp + 20]
        push 0
        push edx
        push eax
        call dword ptr [edi + 118h]
        pop  edi
        ret  16
    }
}
} // namespace

uint32_t __fastcall SendActorExecuteAnimation(void* actor, const char* animName) {
    void* const sys = h2::gp(0x006A8C64);
    void* const engine = h2::rdp(sys, 0x98);
    void* const vt = h2::rdp(actor, 0);
    const uint32_t msg = h2::callThis<uint32_t>(0x004206E0, engine,
                                                static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x00690454))), 0u,
                                                static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x006902F8))), 0xF89u);
    return SendActor_Call118(actor, vt, msg, animName);
}

} // namespace h2::impl

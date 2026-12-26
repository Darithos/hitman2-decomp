// Calls from a reimplementation into the game: virtual methods and original functions at fixed addresses.
//
// MSVC 6 member functions use __thiscall: `this` in ECX, the remaining arguments on the stack, the callee pops them. Floats are passed on the
// stack as 4-byte values, float results come back in ST0. hitman2.exe is x86 and loaded at 0x00400000, so original addresses are used as-is.
#pragma once
#include <cstdint>
#include "h2/mem.h"

namespace h2 {

// Virtual call: the vtable pointer is the dword at offset 0 of `obj`; `slot` = displacement of the `call [reg+disp]` / 4.
template <class R, class... A> inline R vcall(const void* obj, unsigned slot, A... args) {
    void** vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(obj, 0)));
    return reinterpret_cast<R(__thiscall*)(const void*, A...)>(vt[slot])(obj, args...);
}

// Virtual call where the object passed as `this` (ECX) is not the object whose vtable is used (rare).
template <class R, class... A> inline R vcallOn(const void* vtableOwner, unsigned slot, const void* self, A... args) {
    void** vt = reinterpret_cast<void**>(static_cast<uintptr_t>(rd<uint32_t>(vtableOwner, 0)));
    return reinterpret_cast<R(__thiscall*)(const void*, A...)>(vt[slot])(self, args...);
}

// Direct call of an original __thiscall method / __stdcall / __cdecl function.
// In the function lab (H2_LAB) the callee address goes through a resolver so a test can stand a mock in for any original callee (tests/lab/callmock.h);
// in the hook DLL it is the identity and compiles away.
#ifdef H2_LAB
inline uintptr_t (*g_labResolve)(uintptr_t) = nullptr;
inline uintptr_t resolveCall(uintptr_t a) { return g_labResolve ? g_labResolve(a) : a; }
#else
constexpr uintptr_t resolveCall(uintptr_t a) { return a; }
#endif
template <class R, class... A> inline R callThis(uintptr_t addr, const void* self, A... args) {
    return reinterpret_cast<R(__thiscall*)(const void*, A...)>(resolveCall(addr))(self, args...);
}
template <class R, class... A> inline R callStd(uintptr_t addr, A... args) {
    return reinterpret_cast<R(__stdcall*)(A...)>(resolveCall(addr))(args...);
}
template <class R, class... A> inline R callCdecl(uintptr_t addr, A... args) {
    return reinterpret_cast<R(__cdecl*)(A...)>(resolveCall(addr))(args...);
}

} // namespace h2

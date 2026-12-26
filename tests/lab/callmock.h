// Lab v2: mocking DIRECT calls of the original (the vtable mocks of lab.h only cover `call [reg+disp]`).
//
// An original that calls another original by address (`call 0x00412340`) normally runs that callee for real, which only works when the callee is itself runnable in the
// lab (no imports, no runtime globals, no SEH...). With CallMocks the call SITES of the original are rewritten (in the lab's private copy of the image) to land on a mock,
// and the reimplementation's h2::callThis / callStd / callCdecl (include/h2/vcall.h) resolves the same callee address to the same mock, so
//   * both sides log every call (callee address, `this`, every argument) and get the same scripted results,
//   * the callee's real code never runs: any callee can be mocked, whatever it does.
//
//     lab::CallMocks cm;
//     cm.mock(0x00412340, (void*)&lab::MockU32<0x00412340, uint32_t>::fn);      // __thiscall callee, 1 stack arg, returns EAX (mock = __fastcall(self, edx, args...))
//     cm.mock(0x00455100, (void*)&MyStdcallMock);                                // __stdcall / __cdecl callee: a mock with the SAME calling convention
//     cm.sites({0x0045AB12, 0x0045AB40});                                        // the `call`/`jmp` instruction addresses inside the original (decomp/lab/<ADDR>.calls.txt)
//     ... lab::Both(...) ...                                                     // patches are active while `cm` is alive and restored by its destructor
//
// Only E8 (call rel32) and E9 (jmp rel32) sites are supported; a call through memory or a register is a vtable call or a computed call (not handled here).
#pragma once
#include <windows.h>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <map>
#include <vector>
#include "h2/vcall.h"

namespace lab {

class CallMocks {
public:
    CallMocks() { prev_ = ::h2::g_labResolve; ::h2::g_labResolve = &CallMocks::Resolve; cur_ = this; }
    ~CallMocks() {
        for (auto it = patches_.rbegin(); it != patches_.rend(); ++it) Write(it->at, it->oldRel);
        ::h2::g_labResolve = prev_;
        cur_ = nullptr;
    }
    CallMocks(const CallMocks&) = delete;
    CallMocks& operator=(const CallMocks&) = delete;

    // The mock that stands in for the original function at `callee`.
    void mock(uintptr_t callee, void* fn) { mocks_[callee] = fn; }

    // Rewrite these call/jmp sites (instruction addresses) so they reach the registered mock of their target.
    void sites(std::initializer_list<uintptr_t> addrs) { for (uintptr_t a : addrs) site(a); }
    void site(uintptr_t at) {
        uint8_t* p = reinterpret_cast<uint8_t*>(at);
        if (p[0] != 0xE8 && p[0] != 0xE9) { bad("site %08X is not E8/E9 (%02X)", (unsigned)at, p[0]); return; }
        int32_t rel;
        memcpy(&rel, p + 1, 4);
        const uintptr_t target = at + 5 + rel;
        auto it = mocks_.find(target);
        if (it == mocks_.end()) { bad("site %08X targets %08X: no mock registered", (unsigned)at, (unsigned)target); return; }
        patches_.push_back({p + 1, rel});
        Write(p + 1, static_cast<int32_t>(reinterpret_cast<uintptr_t>(it->second) - (at + 5)));
    }
    bool ok() const { return ok_; }

private:
    struct Patch { uint8_t* at; int32_t oldRel; };
    std::map<uintptr_t, void*> mocks_;
    std::vector<Patch> patches_;
    uintptr_t (*prev_)(uintptr_t) = nullptr;
    bool ok_ = true;
    static inline CallMocks* cur_ = nullptr;

    static uintptr_t Resolve(uintptr_t a) {
        if (cur_) {
            auto it = cur_->mocks_.find(a);
            if (it != cur_->mocks_.end()) return reinterpret_cast<uintptr_t>(it->second);
        }
        return a;
    }
    static void Write(uint8_t* at, int32_t rel) {
        DWORD old;
        VirtualProtect(at, 4, PAGE_EXECUTE_READWRITE, &old);
        memcpy(at, &rel, 4);
        VirtualProtect(at, 4, old, &old);
        FlushInstructionCache(GetCurrentProcess(), at, 4);
    }
    void bad(const char* fmt, ...) {
        ok_ = false;
        va_list ap;
        va_start(ap, fmt);
        printf("  CALLMOCK ERROR: ");
        vprintf(fmt, ap);
        printf("\n");
        va_end(ap);
    }
};

} // namespace lab

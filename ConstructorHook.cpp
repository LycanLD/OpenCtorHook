#include "ConstructorHook.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

#include <android/log.h>

#include "MemoryPatch.h"

#ifndef ANDROID_LOG_ERROR
#define ANDROID_LOG_ERROR 6
#endif

namespace Tools {
void Hook(void *target, void *replace, void **backup);
}

extern "C" void A64HookFunction(void *target, void *replace, void **backup);

struct HookData {
    void *original;
    std::vector<void *> *instances;
};

template <int Slot>
struct HookTemplate {
    static HookData *data;

    static void HookFunc(void *instance) {
        HookData *hook = data;
        if (hook != nullptr) {
            if (hook->instances != nullptr)
                hook->instances->push_back(instance);
            if (hook->original != nullptr)
                reinterpret_cast<void (*)(void *)>(hook->original)(instance);
        }
    }
};

template <int Slot>
HookData *HookTemplate<Slot>::data = nullptr;

template struct HookTemplate<0>;
template struct HookTemplate<1>;
template struct HookTemplate<2>;
template struct HookTemplate<3>;
template struct HookTemplate<4>;
template struct HookTemplate<5>;
template struct HookTemplate<6>;
template struct HookTemplate<7>;
template struct HookTemplate<8>;
template struct HookTemplate<9>;
template struct HookTemplate<10>;
template struct HookTemplate<11>;
template struct HookTemplate<12>;
template struct HookTemplate<13>;
template struct HookTemplate<14>;
template struct HookTemplate<15>;

namespace {
std::array<HookData *, 16> hooks{};
std::size_t nextHook = 0;
}

void hook2(void *target, void *replacement, void **original) {
    A64HookFunction(target, replacement, original);
}

extern "C" void hookConstructor(void *targetFunc, std::vector<void *> &container) {
    static constexpr std::array<void (*)(void *), 16> callbacks = {
        HookTemplate<0>::HookFunc, HookTemplate<1>::HookFunc,
        HookTemplate<2>::HookFunc, HookTemplate<3>::HookFunc,
        HookTemplate<4>::HookFunc, HookTemplate<5>::HookFunc,
        HookTemplate<6>::HookFunc, HookTemplate<7>::HookFunc,
        HookTemplate<8>::HookFunc, HookTemplate<9>::HookFunc,
        HookTemplate<10>::HookFunc, HookTemplate<11>::HookFunc,
        HookTemplate<12>::HookFunc, HookTemplate<13>::HookFunc,
        HookTemplate<14>::HookFunc, HookTemplate<15>::HookFunc
    };

    if (targetFunc == nullptr || nextHook >= hooks.size())
        return;

    HookData *data = new HookData{nullptr, &container};
    hooks[nextHook] = data;
    switch (nextHook) {
        case 0: HookTemplate<0>::data = data; break;
        case 1: HookTemplate<1>::data = data; break;
        case 2: HookTemplate<2>::data = data; break;
        case 3: HookTemplate<3>::data = data; break;
        case 4: HookTemplate<4>::data = data; break;
        case 5: HookTemplate<5>::data = data; break;
        case 6: HookTemplate<6>::data = data; break;
        case 7: HookTemplate<7>::data = data; break;
        case 8: HookTemplate<8>::data = data; break;
        case 9: HookTemplate<9>::data = data; break;
        case 10: HookTemplate<10>::data = data; break;
        case 11: HookTemplate<11>::data = data; break;
        case 12: HookTemplate<12>::data = data; break;
        case 13: HookTemplate<13>::data = data; break;
        case 14: HookTemplate<14>::data = data; break;
        case 15: HookTemplate<15>::data = data; break;
    }

    const std::size_t slot = nextHook;
    ++nextHook;
    Tools::Hook(targetFunc, reinterpret_cast<void *>(callbacks[slot]), &data->original);
}

std::vector<MemoryPatch> memoryPatchesclone;
std::vector<std::uintptr_t> offsetVectorclone;

namespace {
void applyPatch(MemoryPatch patch, std::uintptr_t address, bool enable) {
    memoryPatchesclone.push_back(patch);
    offsetVectorclone.push_back(address);
    if (!patch.isValid())
        return;
    if (enable) {
        if (!patch.Modify())
            __android_log_print(ANDROID_LOG_ERROR, "ctorHook", "patch modify failed at %p", reinterpret_cast<void *>(address));
    } else if (!patch.Restore()) {
        __android_log_print(ANDROID_LOG_ERROR, "ctorHook", "patch restore failed at %p", reinterpret_cast<void *>(address));
    }
}
}

void patchOffsetClone(const char *libraryName, std::size_t offset, std::string hex, bool enable) {
    MemoryPatch patch = MemoryPatch::createWithHex(libraryName, offset, std::move(hex), true);
    applyPatch(std::move(patch), offset, enable);
}

void patchOffsetSymclone(std::uintptr_t address, std::string hex, bool enable) {
    MemoryPatch patch = MemoryPatch::createWithHex(address, std::move(hex));
    applyPatch(std::move(patch), address, enable);
}

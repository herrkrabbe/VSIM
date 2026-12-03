//
// Created by mhalden on 16/10/2026.
//

#ifndef SPURV_HANDLE_H
#define SPURV_HANDLE_H

#include <cstdint>
#include <optional>
#include <vector>
#include <utility>
#include <nlohmann_json/json.hpp>


namespace Spurv::Internal
{

template <typename Type>
struct Handle
{
    uint32_t index = UINT32_MAX;
    uint32_t generation = 0;

    bool operator==(const Handle &) const = default;
    NLOHMANN_DEFINE_TYPE_INTRUSIVE(Handle, index, generation);
};

template <typename Type>
class Pool
{
    struct Slot
    {
        std::optional<Type> item;
        uint32_t generation = 0;
    };

    std::vector<Slot> Slots;
    std::vector<uint32_t> FreeSlots;


public:
    Handle<Type> Add(Type&& item)
    {
        uint32_t freeSlotIndex = 0;
        if (FreeSlots.empty())
        {
            freeSlotIndex = static_cast<uint32_t>(Slots.size());
            Slots.emplace_back();
        }
        else
        {
            freeSlotIndex = FreeSlots.back();
            FreeSlots.pop_back();
        }

        Slot& freeSlot = Slots[freeSlotIndex];
        freeSlot.item = std::move(item);

        return {freeSlotIndex, Slots[freeSlotIndex].generation};
    }

    bool IsValid(Handle<Type> handle) const
    {
        if (handle.index >= Slots.size())
            return false;

        if (Slots[handle.index].item.has_value())
        {
            if (Slots[handle.index].generation == handle.generation)
                return true;
        }

        return false;
    }

    Type* Get(Handle<Type> handle)
    {
        if (not IsValid(handle))
            return nullptr;

        return &*Slots[handle.index].item;
    }

    const Type* Get(Handle<Type> handle) const
    {
        if (not IsValid(handle))
            return nullptr;

        return &*Slots[handle.index].item;
    }

    bool Remove(Handle<Type> handle)
    {
        if (not IsValid(handle))
            return false;

        Slots[handle.index].item.reset();
        Slots[handle.index].generation += 1;
        FreeSlots.push_back(handle.index);
        return true;
    }
};

}

template <typename Type>
struct std::hash<Spurv::Internal::Handle<Type>>
{
    // This might be hard to understand, trust me it was for me
    // This gives std::hash a () operator that works with handle
    // Will allow us to use hashmaps with handles as keys and not just values as we only could previously
    size_t operator()(const Spurv::Internal::Handle<Type>& handle) const
    {
        // This line alone is really greek, unless your name's Kris, then its mandarin to you
        // We basically split a uint64_t in 2
        // The first 32 bits are for handle.index
        // The second 32 bits are for handle.generation
        // Hash needs it to be using a single slot. Best way to get handles to work with a 64-bit system
        uint64_t uint64CombinedHandle = uint64_t(handle.generation) << 32 | handle.index;
        return uint64CombinedHandle;
    }
};

#endif //SPURV_HANDLE_H

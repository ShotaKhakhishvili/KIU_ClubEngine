#pragma once

#include <Core/Types/CoreTypes.h>

namespace CE
{
template<typename Tag>
class THandle
{
public:
    uint32 id{0};

    void Invalidate() noexcept              { id = 0; }
    bool IsValid() const noexcept           { return id != 0; }

    bool operator==(const THandle& other) const noexcept { return id == other.id; }
    bool operator!=(const THandle& other) const noexcept { return id != other.id; }
};
}
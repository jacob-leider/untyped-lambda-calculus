#include "Flags.h"

// Default: no flags set
Flags::Flags() : Flags(0) {}

// Copy from int: Note that cast-to-int is not implemented. This is an
// intentional design choice to encourage callers to be aware of what they
// are constructing.
Flags::Flags(int mask, const std::vector<int> &flags) : _mask(mask)
{
    Set(flags);
}

bool Flags::Test(int flag) const { return (_mask & flag) != 0; }

bool Flags::AreSet(std::vector<int> flags)
{
    return std::ranges::any_of(flags,
                               [this](const auto &flag) { return Test(flag); });
}

void Flags::Set(int flag) { _mask |= flag; }

void Flags::Set(const std::vector<int> &flags)
{
    std::ranges::for_each(flags, [this](const auto &flag) { Set(flag); });
}

void Flags::Reset(int flag) { _mask &= (~flag); }

void Flags::Reset(const std::vector<int> &flags)
{
    std::ranges::for_each(flags, [this](const auto &flag) { Reset(flag); });
}

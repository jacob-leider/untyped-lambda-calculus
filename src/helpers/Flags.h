#ifndef JL_LAMBDACALCULUS_FLAGS_H
#define JL_LAMBDACALCULUS_FLAGS_H

#include <vector>

class Flags
{
  public:
    // Default: no flags set
    Flags();
    // Copy from int: Note that cast-to-int is not implemented. This is an
    // intentional design choice to encourage callers to be aware of what they
    // are constructing.
    // TODO: Require that each flag is < 32
    Flags(int mask, const std::vector<int> &flags = {});
    Flags(Flags &&) = default;
    Flags(const Flags &) = default;
    Flags &operator=(Flags &&) = default;
    Flags &operator=(const Flags &) = default;
    ~Flags() = default;

    bool Test(int flag) const;
    bool AreSet(std::vector<int> flags);
    void Set(int flag);
    void Set(const std::vector<int> &flags);
    void Reset(int flag);
    void Reset(const std::vector<int> &flags);

  private:
    int _mask;
};

#endif // !JL_LAMBDACALCULUS_FLAGS_H

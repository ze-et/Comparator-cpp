// DEBUG lets you see each individual comparison printed out, as well as construction and destruction
//#define DEBUG
#include "comparator.hpp"

#include <cassert>
#include <string>

int main()
{
    static constexpr Comparator_Begin<int>         CompInt;
    static constexpr Comparator_Begin<float>       CompFloat;
    static constexpr Comparator_Begin<std::string> CompStr;

    assert(CompInt   << 1   < 2    < 3   > 2 < 4 > 1 == true);
    assert(CompInt   << 1   < 2    < 3   < 2 < 4 > 1 == false);

    assert(CompFloat << 0.1 > -1.3 < 4.2 > 1.4                   == true);
    assert(CompFloat <<       -0.0 < 0.0                         == false);

    assert(CompStr   << std::string("A fun little class")
                      < std::string("Lots of applications")
                      < std::string("This will be part of C++32, I std::promise") == true);

    // Doesn't compile!
    //assert(CompStr << std::string("You wouldn't compare a sentence against a number, would you?" < 2));
}

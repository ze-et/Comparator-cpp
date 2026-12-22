#pragma once

#ifdef DEBUG
#include <print>
#define debug_print(...) std::println(__VA_ARGS__)
#else
#define debug_print(...)
#endif


template<class T> class Comparator_Begin;

template<class T>
class Comparator
{
private:
    T compared_value;
    bool comparisons_passed;

    Comparator(T const& value)
    :
    compared_value(value),
    comparisons_passed(true)
    {
        debug_print("Comparator has been created; comparison chain begin");
    }
public:
#define COMP_OVERLOAD_OPERATOR(OP_NAME)                                        \
    template<class Tparam>                                                     \
    friend Comparator& operator OP_NAME (Comparator<T>& a, Tparam const& b)    \
    {                                                                          \
        debug_print("Compare: [{}] " #OP_NAME " [{}]; State {:s}",             \
                    a.compared_value,          b, a.comparisons_passed);       \
        if(a.comparisons_passed && a.compared_value OP_NAME b)                 \
            a.compared_value = b;                                              \
        else                                                                   \
            a.comparisons_passed = false;                                      \
        debug_print("Resulting state: {:s}", a.comparisons_passed);            \
        return a;                                                              \
    }
    COMP_OVERLOAD_OPERATOR(<);
    COMP_OVERLOAD_OPERATOR(<=);
    COMP_OVERLOAD_OPERATOR(>);
    COMP_OVERLOAD_OPERATOR(>=);
    operator bool()
    {
        debug_print("The comparison chain evaluated to {:s}; Deleting Comparator", comparisons_passed);
        bool final_state = comparisons_passed;
        delete this;
        return final_state;
    }

    // No instance of Comparator to be created in any other way than Comparator_Begin
    Comparator() = delete;
    Comparator(Comparator&) = delete;
    Comparator(Comparator&&) = delete;
    Comparator& operator=(Comparator const&) = delete;
    Comparator& operator=(Comparator const&&) = delete;

    friend Comparator_Begin<T>;
};

template<class T>
class Comparator_Begin
{
public:
    Comparator<T>& operator<<(T const& a) const
    {
        return *(new Comparator(a));
    }
};

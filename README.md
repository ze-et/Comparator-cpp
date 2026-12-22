# Comparator-cpp
Minimally obstrusive, header-only implementation of a chain comparison system in C++... but mainly a fun project.

## Motivation
My main inspiration for this was seeing how Python lets you chain comparisons. In fact, I used Python's behavior as a standard, comparing its resulting values to my class.

While C++ in no way lets you do clean chain comparisons (as operators for primitive classes like `int` cannot be overloaded), the closest thing it has to offer in my opinion is creating a class that has an unique overload for the comparison operators, hence my implementation.

## Using the header
The header provides the classes `Comparator<T>` and `Comparator_Begin<T>`. For all intents and purposes, the only class you have to care about is `Comparator_Begin<T>`, as it will do the job for you.
1. Create a `Comparator_Begin<T>`, with a class of your choice. It will be constant, so I recommend making it const or constexpr.
```c++
static constexpr Comparator_Begin<int> Comp;
```
2. Start a comparison chain! Use your instance of `Comparator_Begin` with the stream operator `<<` at the start, then you are free to write the comparison chain exactly as you would in Python.
```c++
int a = 2;
bool result = Comp << 3 < 5 > 1 < a > ...;
```

**Note**: Evaluating the end result is what officially ends the comparison chain. Not doing so results in a memory leak. However, the only way to not have that happen is to do a comparison chain whose value gets never used, or in other words has no use in the code.

## Other
- Why the stream operator `<<`? As it happens, the comparison operators are shockingly high priority. Only the unary operators and arithmetic operators, member access, and scope operators beat them. There's no use in using the unary operators and the arithmetic operators aren't as clear cut for me. Meanwhile, the stream operator already is an indicator of fun shenanigans. Thus, it gets the honor of being my operator of choice here.
- Should you be interested in seeing what is being calculated behind the scenes, the `DEBUG` define prints out every individual comparison. Do note that C++23 is required to support `std::print`.

## Licensing
This repository uses the MIT license.

## Generative AI disclosure
No Generative AI was used in this project. This includes, but is not limited to: Writing, checking, and debugging the code; as well as research and documentation.

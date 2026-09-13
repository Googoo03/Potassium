#ifndef SEPARATORS_H
#define SEPARATORS_H

#include "Symbols.h"

using namespace Symbols;

template <typename S>
struct is_separator : std::false_type
{
};

#define SEPARATOR(name, ...)                   \
    template <>                                \
    struct is_separator<name> : std::true_type \
    {                                          \
    };
#include "Separators.def"
#undef SEPARATOR

#endif
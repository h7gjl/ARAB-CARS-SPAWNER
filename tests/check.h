#pragma once
#include <cstdio>
#include <cstdlib>

// Unlike assert(), CHECK remains active when NDEBUG is defined.
#define CHECK(cond)                                                          \
    do {                                                                     \
        if (!(cond)) {                                                       \
            std::fprintf(stderr, "CHECK FAILED %s:%d: %s\\n", __FILE__,    \
                         __LINE__, #cond);                                   \
            std::exit(1);                                                    \
        }                                                                    \
    } while (0)

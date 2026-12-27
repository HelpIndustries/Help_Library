#ifdef _WIN32
#include <windows.h>
#elif defined(__unix__) || defined(__APPLE__)
#include <csignal>
#include <unistd.h>
#endif

#define enforce(cond, ...)                                                                                  \
    do {                                                                                                    \
        if (!(cond)) [[unlikely]] {                                                                         \
            auto loc = std::source_location::current();                                                     \
            std::println(stderr, "\033[31m{}:{}: failed: {}{}\033[0m",                                      \
                         loc.file_name(), loc.line(), #cond __VA_OPT__(, ": " + std::format(__VA_ARGS__))); \
            std::abort();                                                                                   \
        }                                                                                                   \
    } while (false)

#define quick_enforce(cond, ...)    \
    do {                            \
        if (!(cond)) [[unlikely]] { \
            std::abort();           \
        }                           \
    } while (false)

#define hp_ignore(cond, ...) ((void)0)

#ifndef hp_assert
#define hp_assert hp_ignore
#endif

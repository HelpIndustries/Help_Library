#pragma once

#include <cstdint>
#include <string>

#if defined(__has_include)
#if __has_include(<source_location>)
#include <source_location>
#endif
#endif

namespace hp {

    struct source_location {
      private:
        std::uint_least32_t line_ = 0;
        std::uint_least32_t column_ = 0;
        std::string file_;
        std::string function_;

      public:
        constexpr source_location() noexcept = default;
        constexpr source_location(const source_location &) noexcept = default;
        constexpr source_location &operator=(const source_location &) noexcept = default;

        [[nodiscard]] static constexpr source_location current(
            std::uint_least32_t line = __builtin_LINE(),
            std::uint_least32_t column =
#if defined(__has_builtin) && __has_builtin(__builtin_COLUMN)
                __builtin_COLUMN(),
#else
                0,
#endif
            std::string file = __builtin_FILE(),
            std::string function = __builtin_FUNCTION()) noexcept {
            source_location loc;
            loc.line_ = line;
            loc.column_ = column;
            loc.file_ = file;
            loc.function_ = function;
            return loc;
        }

        [[nodiscard]] constexpr std::uint_least32_t line() const noexcept {
            return line_;
        }
        [[nodiscard]] constexpr std::uint_least32_t column() const noexcept {
            return column_;
        }
        [[nodiscard]] constexpr std::string file_name() const noexcept {
            return file_;
        }
        [[nodiscard]] constexpr std::string function_name() const noexcept {
            return function_;
        }
    };

} // namespace hp

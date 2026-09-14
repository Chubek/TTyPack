#pragma once

#include <TTyTk/TTyTk-Core.hpp>
#include <TTyTk/TTyTk-CellBuffer.hpp>

#include <cstdint>
#include <algorithm>
#include <string>
#include <type_traits>
#include <vector>

namespace ttytk::rect {

// NOTE(agent): The manifest requires operations on CellBuffer, but CellBuffer
// is scheduled for Phase 3 and has no declared API yet. These templates retain
// the required symbols without imposing an undeclared rectangle or cell layout.
/** Inclusive terminal rectangle: top, left, bottom, right. */
struct Region {
    std::size_t top{};
    std::size_t left{};
    std::size_t bottom{};
    std::size_t right{};
};

template <typename RegionLike>
[[nodiscard]] inline auto region(const RegionLike& value) noexcept -> Region {
    return {static_cast<std::size_t>(value[0]), static_cast<std::size_t>(value[1]),
            static_cast<std::size_t>(value[2]), static_cast<std::size_t>(value[3])};
}

template <typename Buffer, typename Source, typename Destination>
inline void copy(Buffer& buffer, const Source& source, const Destination& destination) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<Buffer>, CellBuffer>) {
        const auto src = region(source);
        const auto dst = region(destination);
        if (src.bottom < src.top || src.right < src.left || dst.bottom < dst.top || dst.right < dst.left) return;
        const auto height = std::min(src.bottom - src.top + 1, dst.bottom - dst.top + 1);
        const auto width = std::min(src.right - src.left + 1, dst.right - dst.left + 1);
        std::vector<Cell> snapshot;
        snapshot.reserve(height * width);
        for (std::size_t r = 0; r < height; ++r)
            for (std::size_t c = 0; c < width; ++c)
                snapshot.push_back(buffer.at(src.top + r, src.left + c));
        for (std::size_t r = 0; r < height; ++r)
            for (std::size_t c = 0; c < width; ++c)
                buffer.put(dst.top + r, dst.left + c, snapshot[r * width + c]);
    }
}

template <typename Buffer, typename Region, typename Character, typename Attributes>
inline void fill(Buffer& buffer, const Region& area, const Character& character, const Attributes& attributes) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<Buffer>, CellBuffer>) {
        const auto normalized = region(area);
        for (std::size_t r = normalized.top; r <= normalized.bottom && r < buffer.rows(); ++r)
            for (std::size_t c = normalized.left; c <= normalized.right && c < buffer.columns(); ++c)
                buffer.put(r, c, Cell{std::string(1, static_cast<char>(character)), static_cast<std::uint32_t>(attributes)});
    }
}

template <typename Buffer, typename Region>
inline void erase(Buffer& buffer, const Region& area) noexcept {
    const auto normalized = region(area);
    fill(buffer, normalized, ' ', std::uint32_t{});
}

template <typename Buffer, typename Region>
[[nodiscard]] inline auto checksum(const Buffer& buffer, const Region& area) noexcept -> std::uint16_t {
    if constexpr (std::is_same_v<std::remove_cvref_t<Buffer>, CellBuffer>) {
        const auto normalized = region(area);
        std::uint32_t sum = 0;
        for (std::size_t r = normalized.top; r <= normalized.bottom && r < buffer.rows(); ++r)
            for (std::size_t c = normalized.left; c <= normalized.right && c < buffer.columns(); ++c) {
                const auto& cell = buffer.at(r, c);
                for (const auto byte : cell.grapheme) sum += static_cast<unsigned char>(byte);
                sum += cell.attributes;
            }
        return static_cast<std::uint16_t>(sum & 0xffffU);
    } else return 0;
}

}  // namespace ttytk::rect

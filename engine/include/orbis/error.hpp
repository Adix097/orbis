#pragma once

#include <string_view>

namespace orbis {

    enum class Error {
        UnexpectedEnd, // tried to read more bytes than remain in the input
        PayloadTooLarge, // payload does not fit in the 2 byte length field
        UnsupportedVersion, // version byte is not one we understand
        TrailingBytes,  // input continues after the end of the packet
    };

    constexpr std::string_view to_string(Error e) noexcept {
        switch (e) {
            case Error::UnexpectedEnd: return "unexpected end of input";
            case Error::PayloadTooLarge: return "payload too large";
            case Error::UnsupportedVersion: return "unsupported version";
            case Error::TrailingBytes: return "trailing bytes after packet";
        }
        return "unknown error";
    }

}  // namespace orbis
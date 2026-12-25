#include <orbis/packet_codec.hpp>
#include <orbis/byte_reader.hpp>
#include <orbis/byte_writer.hpp>

namespace orbis {

    Result<std::vector<std::uint8_t>> encode(const Packet& packet) {
        // we only know how to write version 1
        if (packet.version != kPacketVersion) return Error::UnsupportedVersion;

        // check before casting or a large size would be silently cut to 16 bits
        if (packet.payload.size() > kMaxPayloadSize) return Error::PayloadTooLarge;

        ByteWriter writer;
        writer.u8(packet.version)
              .u16(packet.source.value())
              .u16(packet.destination.value())
              .u16(static_cast<std::uint16_t>(packet.payload.size()))
              .bytes(packet.payload);

        return writer.release();
    }

    Result<Packet> decode(std::span<const std::uint8_t> input) {
        ByteReader reader(input);

        // check each read before using its value
        const auto version = reader.u8();
        if (!version) return version.error();
        if (version.value() != kPacketVersion) return Error::UnsupportedVersion;

        const auto source = reader.u16();
        if (!source) return source.error();

        const auto destination = reader.u16();
        if (!destination) return destination.error();

        const auto length = reader.u16();
        if (!length) return length.error();

        const auto view = reader.bytes(length.value());
        if (!view) return view.error();

        if (!reader.at_end()) return Error::TrailingBytes;

        return Packet{
            .version = version.value(),
            .source = NodeId{source.value()},
            .destination = NodeId{destination.value()},
            .payload = {view.value().begin(), view.value().end()},
        };

    }

}  // namespace orbis
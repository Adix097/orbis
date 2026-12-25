#include <orbis/packet_codec.hpp>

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

}  // namespace orbis
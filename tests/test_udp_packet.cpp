#include <arpa/inet.h>

#include <array>
#include <cassert>
#include <cstdint>
#include <cstring>

int main()
{
    constexpr std::size_t id_size = 16;
    constexpr std::size_t value_size = 2;
    constexpr std::size_t packet_size = id_size + value_size;

    const char id[] = "input-device-001";
    const uint16_t expected_value = 513;
    const uint16_t network_value = htons(expected_value);

    std::array<unsigned char, packet_size> packet{};
    std::memcpy(packet.data(), id, id_size);
    std::memcpy(packet.data() + id_size, &network_value, value_size);

    assert(packet.size() == 18);
    assert(std::memcmp(packet.data(), id, id_size) == 0);

    uint16_t received_network_value;
    std::memcpy(&received_network_value, packet.data() + id_size, value_size);
    assert(ntohs(received_network_value) == expected_value);
}

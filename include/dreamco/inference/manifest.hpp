#pragma once
#include <cstddef>
#include <cstdint>
#include <string>
namespace dreamco::inference {
struct ModelManifest { std::string model_id; std::string revision; std::string license; std::string artifact_sha256; std::size_t context_length; std::size_t max_memory_bytes; bool remote_download_allowed=false; };
struct Validation { bool accepted; std::string reason; };
Validation validate(const ModelManifest& manifest);
bool verify_buddy_hmac(const std::uint8_t* canonical_payload, std::size_t payload_size, const std::uint8_t* key, std::size_t key_size, const std::uint8_t* signature, std::size_t signature_size);
}

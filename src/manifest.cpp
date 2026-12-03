#include "dreamco/inference/manifest.hpp"
#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/hmac.h>
#include <regex>
namespace dreamco::inference {
Validation validate(const ModelManifest& m) {
    static const std::regex sha256("^[0-9a-f]{64}$");
    if (m.model_id.empty()) return {false,"model_id is required"};
    if (m.revision.size()!=40 || !std::regex_match(m.revision,std::regex("^[0-9a-f]{40}$"))) return {false,"revision must be a pinned 40-character commit"};
    if (m.license.empty()) return {false,"license identifier is required"};
    if (!std::regex_match(m.artifact_sha256,sha256)) return {false,"artifact_sha256 must be a 64-character SHA-256 digest"};
    if (m.context_length==0 || m.max_memory_bytes==0) return {false,"context and memory limits must be positive"};
    if (m.remote_download_allowed) return {false,"remote downloads require a separate explicit approval workflow"};
    return {true,"manifest accepted for local preflight only"};
}
bool verify_buddy_hmac(const std::uint8_t* payload,std::size_t payload_size,const std::uint8_t* key,std::size_t key_size,const std::uint8_t* signature,std::size_t signature_size) {
    unsigned char digest[EVP_MAX_MD_SIZE]; unsigned int length=0;
    if(!payload||!key||!signature||key_size==0||signature_size!=32)return false;
    if(!HMAC(EVP_sha256(),key,static_cast<int>(key_size),payload,payload_size,digest,&length))return false;
    return length==32 && CRYPTO_memcmp(digest,signature,32)==0;
}
}

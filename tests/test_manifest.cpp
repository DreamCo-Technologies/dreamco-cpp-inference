#include "dreamco/inference/manifest.hpp"
#include <cassert>
#include <openssl/evp.h>
#include <openssl/hmac.h>
#include <string>
int main(){
    using namespace dreamco::inference;
    ModelManifest ok{"model-a",std::string(40,'a'),"Apache-2.0",std::string(64,'b'),4096,1024*1024,false};
    assert(validate(ok).accepted);
    auto remote=ok;remote.remote_download_allowed=true;assert(!validate(remote).accepted);
    auto floating=ok;floating.revision="main";assert(!validate(floating).accepted);
    auto nohash=ok;nohash.artifact_sha256="latest";assert(!validate(nohash).accepted);
    const std::string payload="canonical-buddy-envelope-v1",key="test-key";unsigned char mac[EVP_MAX_MD_SIZE];unsigned int n=0;
    assert(HMAC(EVP_sha256(),key.data(),static_cast<int>(key.size()),reinterpret_cast<const unsigned char*>(payload.data()),payload.size(),mac,&n));
    assert(verify_buddy_hmac(reinterpret_cast<const std::uint8_t*>(payload.data()),payload.size(),reinterpret_cast<const std::uint8_t*>(key.data()),key.size(),mac,n));
    mac[0]^=1;assert(!verify_buddy_hmac(reinterpret_cast<const std::uint8_t*>(payload.data()),payload.size(),reinterpret_cast<const std::uint8_t*>(key.data()),key.size(),mac,n));
}

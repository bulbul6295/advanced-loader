#ifndef ENCRYPTION_UTILS_H
#define ENCRYPTION_UTILS_H

#include <openssl/evp.h>
#include <openssl/rand.h>
#include <openssl/err.h>
#include <string>
#include <vector>
#include <cstring>
#include <stdexcept>
#include <Windows.h>
#include <tchar.h>
#include <type_traits>

constexpr size_t AES_KEY_SIZE     = 32;
constexpr size_t AES_IV_SIZE      = 12;
constexpr size_t AES_GCM_TAG_SIZE = 16;

inline void _enc_handle_errors()
{
    unsigned long e;
    while ((e = ERR_get_error()))
    {
        char buf[256];
        ERR_error_string_n(e, buf, sizeof(buf));
        throw std::runtime_error(buf);
    }
}

template<typename T>
inline void _enc_secure_wipe(T* p, size_t n)
{
    if (p) SecureZeroMemory(const_cast<void*>(static_cast<const void*>(p)), n);
}

inline std::vector<unsigned char> _enc_aes_gcm_encrypt(
    const std::vector<unsigned char>& pt,
    const std::vector<unsigned char>& key,
    const std::vector<unsigned char>& iv,
    std::vector<unsigned char>&       tag)
{
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) _enc_handle_errors();

    std::vector<unsigned char> ct(pt.size());
    int len = 0;

    if (EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, key.data(), iv.data()) != 1)
        _enc_handle_errors();
    if (EVP_EncryptUpdate(ctx, ct.data(), &len, pt.data(), static_cast<int>(pt.size())) != 1)
        _enc_handle_errors();
    if (EVP_EncryptFinal_ex(ctx, ct.data() + len, &len) != 1)
        _enc_handle_errors();

    tag.resize(AES_GCM_TAG_SIZE);
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, AES_GCM_TAG_SIZE, tag.data()) != 1)
        _enc_handle_errors();

    EVP_CIPHER_CTX_free(ctx);
    return ct;
}

inline std::vector<unsigned char> _enc_aes_gcm_decrypt(
    const std::vector<unsigned char>& ct,
    const std::vector<unsigned char>& key,
    const std::vector<unsigned char>& iv,
    const std::vector<unsigned char>& tag)
{
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    if (!ctx) _enc_handle_errors();

    std::vector<unsigned char> pt(ct.size());
    int len = 0;

    if (EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(), nullptr, key.data(), iv.data()) != 1)
        _enc_handle_errors();
    if (EVP_DecryptUpdate(ctx, pt.data(), &len, ct.data(), static_cast<int>(ct.size())) != 1)
        _enc_handle_errors();
    if (EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG, static_cast<int>(tag.size()),
            const_cast<unsigned char*>(tag.data())) != 1)
        _enc_handle_errors();
    if (EVP_DecryptFinal_ex(ctx, pt.data() + len, &len) != 1)
        throw std::runtime_error("AES-GCM auth tag mismatch");

    EVP_CIPHER_CTX_free(ctx);
    return pt;
}

template<typename CharT, std::size_t N>
struct _XorStr
{
    CharT data[N]{};

    constexpr _XorStr(const CharT(&s)[N])
    {
        for (std::size_t i = 0; i < N - 1; ++i)
            data[i] = static_cast<CharT>(s[i] ^ static_cast<CharT>(0xAA));
        data[N - 1] = CharT(0);
    }
};

template<typename CharT, std::size_t N>
inline std::basic_string<CharT> _enc_decrypt_impl(const CharT(&obf)[N])
{
    std::basic_string<CharT> plain(N - 1, CharT(0));
    for (std::size_t i = 0; i < N - 1; ++i)
        plain[i] = static_cast<CharT>(obf[i] ^ static_cast<CharT>(0xAA));

    std::vector<unsigned char> key(AES_KEY_SIZE), iv(AES_IV_SIZE);
    RAND_bytes(key.data(), static_cast<int>(key.size()));
    RAND_bytes(iv.data(),  static_cast<int>(iv.size()));

    const unsigned char* raw = reinterpret_cast<const unsigned char*>(plain.data());
    std::vector<unsigned char> pt(raw, raw + plain.size() * sizeof(CharT));

    _enc_secure_wipe(plain.data(), plain.size() * sizeof(CharT));
    plain.clear();

    std::vector<unsigned char> tag;
    auto ct      = _enc_aes_gcm_encrypt(pt, key, iv, tag);
    auto pt_back = _enc_aes_gcm_decrypt(ct, key, iv, tag);

    _enc_secure_wipe(pt.data(),  pt.size());
    _enc_secure_wipe(ct.data(),  ct.size());
    _enc_secure_wipe(key.data(), key.size());
    _enc_secure_wipe(iv.data(),  iv.size());
    _enc_secure_wipe(tag.data(), tag.size());

    std::basic_string<CharT> result(
        reinterpret_cast<const CharT*>(pt_back.data()),
        pt_back.size() / sizeof(CharT));

    _enc_secure_wipe(pt_back.data(), pt_back.size());
    return result;
}

#define encrypt(str)                                                                             \
    ([&]() -> std::basic_string<                                                                 \
        std::remove_const_t<std::remove_pointer_t<std::decay_t<decltype(str)>>>> {               \
        using _CharT = std::remove_const_t<std::remove_pointer_t<std::decay_t<decltype(str)>>>;  \
        static constexpr _XorStr<_CharT, sizeof(str) / sizeof((str)[0])> _obf(str);             \
        return _enc_decrypt_impl(_obf.data);                                                     \
    }())

#endif

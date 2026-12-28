#include <mrX/test/mr_test.h>
#include <mrX/libc/mr_string.h>
#include <mrX/components/crypto/sha/mr_sha256.h>
#include <mrX/components/crypto/sha/mr_hmac_sha256.h>
#include <mrX/components/crypto/ecc/mr_ecdsa_p256.h>

static void decode(mr_uint8_t out[32], const char *hex) {
    for (unsigned int i = 0; i < 32; i++) {
        unsigned int a = (unsigned int)hex[2 * i];
        unsigned int b = (unsigned int)hex[2 * i + 1];
        out[i] = (mr_uint8_t)(((a <= '9' ? a - '0' : a - 'a' + 10U) << 4)
                              | (b <= '9' ? b - '0' : b - 'a' + 10U));
    }
}

MR_TEST(crypto, sha256) {
    mr_uint8_t expected[32], actual[32];
    mr_sha256_t ctx;

    decode(expected, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    mr_sha256("abc", 3, actual);
    MR_TEST_EXPECT_EQ_INT(mr_memcmp(expected, actual, 32), 0);
    mr_sha256_init(&ctx);
    mr_sha256_update(&ctx, "a", 1);
    mr_sha256_update(&ctx, "bc", 2);
    mr_sha256_final(&ctx, actual);
    MR_TEST_EXPECT_EQ_INT(mr_memcmp(expected, actual, 32), 0);
    decode(expected, "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    mr_sha256("", 0, actual);
    MR_TEST_EXPECT_EQ_INT(mr_memcmp(expected, actual, 32), 0);
}

#if defined(MR_USE_COMPONENT_CRYPTO_HMAC_SHA256)
MR_TEST(crypto, rfc4231_case_1) {
    mr_uint8_t key[20], expected[32], actual[32];

    mr_memset(key, 0x0b, sizeof(key));
    decode(expected, "b0344c61d8db38535ca8afceaf0bf12b881dc200c9833da726e9376c2e32cff7");
    mr_hmac_sha256(key, sizeof(key), "Hi There", 8, actual);
    MR_TEST_EXPECT_EQ_INT(mr_memcmp(expected, actual, 32), 0);
}
#endif

#if defined(MR_USE_COMPONENT_CRYPTO_ECDSA_P256)
/* RFC 6979 A.2.5: P-256, SHA-256, message "sample". */
MR_TEST(crypto, rfc6979_verify) {
    mr_ecdsa_p256_t ctx;
    mr_p256_public_key_t key;
    mr_ecdsa_p256_signature_t sig;
    mr_uint8_t digest[32];

    decode(key.x, "60fed4ba255a9d31c961eb74c6356d68c049b8923b61fa6ce669622e60f29fb6");
    decode(key.y, "7903fe1008b8bc99a41ae9e95628bc64f2f1b20c2d7e9f5177a3c294d4462299");
    decode(sig.r, "efd48b2aacb6a8fd1140dd9cd45e81d69d2c877b56aaf991c34d0ea84eaf3716");
    decode(sig.s, "f7cb1c942d657c41d436c7a1b6e29f65f3e900dbb9aff4064dc4ab2f843acda8");
    mr_sha256("sample", 6, digest);
    MR_TEST_EXPECT_EQ_INT(mr_ecdsa_p256_verify(&ctx, &key, digest, &sig), MR_TRUE);
    digest[0] ^= 1U;
    MR_TEST_EXPECT_EQ_INT(mr_ecdsa_p256_verify(&ctx, &key, digest, &sig), MR_FALSE);
}
#endif

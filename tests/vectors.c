/**
 * @copyright (c) 2026, MacRsh
 *
 * @license SPDX-License-Identifier: Apache-2.0
 */

#include <mrX/tests/mr_test.h>
#if defined(MR_USE_TEST) && defined(MR_USE_COMPONENT_CRYPTO)
#include <mrX/components/crypto/sha/mr_sha256.h>
#if defined(MR_USE_COMPONENT_CRYPTO_SHA256)
#include <mrX/components/crypto/ecc/mr_ecdsa_p256.h>
#include <mrX/components/crypto/sha/mr_hmac_sha256.h>
#include <mrX/libc/mr_string.h>

/* Decode a lower-case hexadecimal string into 32 bytes */
static void decode_hex(mr_uint8_t out[32], const char *hex) {
    unsigned int high, low;
    unsigned int i;

    for (i = 0; i < 32; i++) {
        high = (unsigned int)hex[2 * i];
        low = (unsigned int)hex[2 * i + 1];
        out[i]
            = (mr_uint8_t)(((high <= '9' ? high - '0' : high - 'a' + 10U) << 4)
                           | (low <= '9' ? low - '0' : low - 'a' + 10U));
    }
}

MR_TEST(crypto, sha256_digest) {
    mr_uint8_t expected[32], actual[32];
    mr_sha256_t ctx;

    /* Check SHA-256 of "abc" */
    decode_hex(
        expected,
        "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    mr_sha256("abc", 3, actual);
    MR_TEST_EXPECT_EQ_INT(mr_memcmp(expected, actual, sizeof(actual)), 0);

    /* Check incremental SHA-256 of "abc" */
    mr_sha256_init(&ctx);
    mr_sha256_update(&ctx, "a", 1);
    mr_sha256_update(&ctx, "bc", 2);
    mr_sha256_final(&ctx, actual);
    MR_TEST_EXPECT_EQ_INT(mr_memcmp(expected, actual, sizeof(actual)), 0);

    /* Check SHA-256 of the empty message */
    decode_hex(
        expected,
        "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    mr_sha256("", 0, actual);
    MR_TEST_EXPECT_EQ_INT(mr_memcmp(expected, actual, sizeof(actual)), 0);
}

#if defined(MR_USE_COMPONENT_CRYPTO_HMAC_SHA256)
MR_TEST(crypto, hmac_sha256_rfc4231) {
    mr_uint8_t key[20], expected[32], actual[32];

    /* Check RFC 4231 test case 1 */
    mr_memset(key, 0x0b, sizeof(key));
    decode_hex(
        expected,
        "b0344c61d8db38535ca8afceaf0bf12b881dc200c9833da726e9376c2e32cff7");
    mr_hmac_sha256(key, sizeof(key), "Hi There", 8, actual);
    MR_TEST_EXPECT_EQ_INT(mr_memcmp(expected, actual, sizeof(actual)), 0);
}
#endif /* defined(MR_USE_COMPONENT_CRYPTO_HMAC_SHA256) */

#if defined(MR_USE_COMPONENT_CRYPTO_ECDSA_P256)
/* RFC 6979 A.2.5: P-256, SHA-256, message "sample" */
MR_TEST(crypto, ecdsa_p256_rfc6979_verify) {
    mr_ecdsa_p256_t ctx;
    mr_p256_public_key_t key;
    mr_ecdsa_p256_signature_t sig;
    mr_uint8_t digest[32];

    /* Prepare public key, signature and digest */
    decode_hex(
        key.x,
        "60fed4ba255a9d31c961eb74c6356d68c049b8923b61fa6ce669622e60f29fb6");
    decode_hex(
        key.y,
        "7903fe1008b8bc99a41ae9e95628bc64f2f1b20c2d7e9f5177a3c294d4462299");
    decode_hex(
        sig.r,
        "efd48b2aacb6a8fd1140dd9cd45e81d69d2c877b56aaf991c34d0ea84eaf3716");
    decode_hex(
        sig.s,
        "f7cb1c942d657c41d436c7a1b6e29f65f3e900dbb9aff4064dc4ab2f843acda8");
    mr_sha256("sample", 6, digest);

    /* Check a valid signature */
    MR_TEST_EXPECT_EQ_INT(mr_ecdsa_p256_verify(&ctx, &key, digest, &sig),
                          MR_TRUE);

    /* Check a modified digest is rejected */
    digest[0] ^= 1U;
    MR_TEST_EXPECT_EQ_INT(mr_ecdsa_p256_verify(&ctx, &key, digest, &sig),
                          MR_FALSE);
}
#endif /* defined(MR_USE_COMPONENT_CRYPTO_ECDSA_P256) */
#endif /* defined(MR_USE_COMPONENT_CRYPTO_SHA256) */
#endif /* defined(MR_USE_TEST) && defined(MR_USE_COMPONENT_CRYPTO) */

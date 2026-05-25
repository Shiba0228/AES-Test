#include <iostream>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <cstring>

using namespace std;

int main() {
    unsigned char key[32];
    unsigned char iv[16];

    RAND_bytes(key, sizeof(key));
    RAND_bytes(iv, sizeof(iv));

    const char* plaintext = "Hello AES Encryption";

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();

    unsigned char ciphertext[128];
    int len;
    int ciphertext_len;

    EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv);

    EVP_EncryptUpdate(
        ctx,
        ciphertext,
        &len,
        (unsigned char*)plaintext,
        strlen(plaintext)
    );

    ciphertext_len = len;

    EVP_EncryptFinal_ex(ctx, ciphertext + len, &len);

    ciphertext_len += len;

    cout << "Encrypted data:" << endl;

    for (int i = 0; i < ciphertext_len; i++) {
        printf("%02X ", ciphertext[i]);
    }

    cout << endl;

    EVP_CIPHER_CTX_free(ctx);

    return 0;
}

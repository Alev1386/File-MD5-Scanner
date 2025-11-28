#pragma once
#include <cstddef>
#include <cstdint>

typedef struct
{
    uint32_t state[4];
    uint64_t count;
    unsigned char buffer[64];
} MD5_CTX;

void MD5_Init(MD5_CTX *c);
void MD5_Update(MD5_CTX *c, const unsigned char *data, size_t len);
void MD5_Final(unsigned char *md, MD5_CTX *c);

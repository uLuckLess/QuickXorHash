#pragma once

#include <cstdint>
#include <string>

class QuickXorHash
{
public:
    static constexpr size_t HashSizeInBytes = 20;
    static constexpr size_t HashSizeInBits = HashSizeInBytes * 8;

private:
    unsigned char hashValue_[HashSizeInBytes] = {};
    unsigned currentBitOffset_ = 0;

    bool finalized_ = false;
    std::uint64_t bytesProcessed_ = 0;

    void AddData (unsigned char byte);
public:
    void AddData (const unsigned char *data, size_t size);
    void Finalize ();

    const unsigned char * GetHash () const;
};

namespace
{
    constexpr size_t DEFAULT_QUICK_XOR_HASH_FILE_READ_CHUNK_SIZE = 128 * 1024;
}

void CalculateFileQuickXorHash (const wchar_t *fileName, unsigned char *hashBuffer, size_t hashBufferSize, const size_t chunkSize = DEFAULT_QUICK_XOR_HASH_FILE_READ_CHUNK_SIZE);
std::wstring CalculateFileQuickXorHashBase64w (const wchar_t* fileName, const size_t chunkSize = DEFAULT_QUICK_XOR_HASH_FILE_READ_CHUNK_SIZE);
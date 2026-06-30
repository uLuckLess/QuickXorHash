#include "quickXorHash.h"
#include "external\ll_base64\base64.h"

#include <stdexcept>
#include <fstream>
#include <vector>

void QuickXorHash::AddData (unsigned char byte)
{
    unsigned firstByteOffset = currentBitOffset_ / 8;
    unsigned bitsInFirstByteOffset = currentBitOffset_ % 8;

    hashValue_[firstByteOffset] ^= (byte << bitsInFirstByteOffset);

    if (bitsInFirstByteOffset)
    {
        unsigned secondByteOffset = firstByteOffset + 1;
        if (secondByteOffset >= HashSizeInBytes)
            secondByteOffset = 0;

        unsigned numberOfBitsForSecondByte = bitsInFirstByteOffset;
        hashValue_[secondByteOffset] ^=  (byte >> (8 - numberOfBitsForSecondByte));
    }

    currentBitOffset_ = (currentBitOffset_ + 11) % HashSizeInBits;
    ++bytesProcessed_;
}

void QuickXorHash::AddData (const unsigned char* data, size_t size)
{
    if (finalized_)
        throw std::runtime_error ("already finalized");

    for (size_t i = 0; i < size; ++i)
        AddData (data [i]);
}

void QuickXorHash::Finalize ()
{
    if (finalized_)
        throw std::runtime_error("already finalized");

    std::uint64_t *xorTo = reinterpret_cast<std::uint64_t*> (&hashValue_ [HashSizeInBytes - 8]);
    *xorTo ^= bytesProcessed_;

    finalized_ = true;
}

const unsigned char* QuickXorHash::GetHash () const
{
    if (!finalized_)
        throw std::runtime_error ("not finalized");

    return &hashValue_ [0];
}

void CalculateFileQuickXorHash (const wchar_t* fileName, unsigned char* hashBuffer, size_t hashBufferSize, const size_t chunkSize)
{
    if (!hashBuffer || hashBufferSize < QuickXorHash::HashSizeInBytes)
        throw std::runtime_error ("buffer is too small");

    std::ifstream file (fileName, std::ios_base::binary);
    if (!file)
        throw std::runtime_error ("no file");

    QuickXorHash hashCalculator;

    std::vector<unsigned char> buffer;
    buffer.resize (chunkSize);


    while (1)
    {
        file.read (reinterpret_cast<char*> (&buffer[0]), chunkSize);
        hashCalculator.AddData (&buffer [0], file.gcount ());

        if (!file)
            break;
    }
 
    hashCalculator.Finalize ();
    memcpy (hashBuffer, hashCalculator.GetHash (), QuickXorHash::HashSizeInBytes);
}

std::wstring CalculateFileQuickXorHashBase64w (const wchar_t* fileName, const size_t chunkSize)
{
    unsigned char hash[QuickXorHash::HashSizeInBytes] = {};
    CalculateFileQuickXorHash (fileName, &hash [0], QuickXorHash::HashSizeInBytes, chunkSize);

    return ConvertToBase64String (&hash [0], QuickXorHash::HashSizeInBytes);
}
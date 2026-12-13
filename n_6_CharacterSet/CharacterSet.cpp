#include "CharacterSet.h"

CharacterSet::CharacterSet()
    : BooleanVector(NUM_CHARS, false)
{
}

CharacterSet::CharacterSet(const char* string)
    : BooleanVector(NUM_CHARS, false)
{
    if (string == nullptr)
    {
        return;
    }

    size_t length = std::strlen(string);
    for (size_t i = 0; i < length; ++i)
    {
        uint8_t index = static_cast<uint8_t>(string[i]);
        setValue(index, true);
    }
}

void CharacterSet::outputToConsole() const
{
    std::cout << *this;
}

void CharacterSet::inputFromConsole()
{
    std::cin >> *this;
}

bool CharacterSet::contains(const char symbol) const
{
    uint8_t index = static_cast<uint8_t>(symbol);
    return BooleanVector::operator[](index);
}

uint32_t CharacterSet::getCardinality() const
{
    return weight();
}

bool CharacterSet::operator==(const CharacterSet& other) const
{
    return BooleanVector::operator==(other);
}

bool CharacterSet::operator!=(const CharacterSet& other) const
{
    return !(*this == other);
}


CharacterSet CharacterSet::operator|(const CharacterSet& other) const
{
    CharacterSet result(*this);
    result |= other;
    return result;
}

CharacterSet CharacterSet::operator&(const CharacterSet& other) const
{
    CharacterSet result(*this);
    result &= other;
    return result;
}

CharacterSet CharacterSet::operator~() const
{
    CharacterSet result(*this);
    result.invertAll();
    return result;
}

std::istream& operator>>(std::istream& inputStream, CharacterSet& charSet)
{
    std::string buffer;
    if (inputStream >> buffer)
    {
        charSet = CharacterSet(buffer.c_str());
    }
    return inputStream;
}

std::ostream& operator<<(std::ostream& outputStream, const CharacterSet& charSet)
{
    outputStream << "{ ";
    bool isFirst = true;

    for (uint32_t i = 0; i < 256; ++i)
    {
        if (charSet.contains(char(i)))
        {
            if (!isFirst)
            {
                outputStream << ", ";
            }
            outputStream << "'" << char(i) << "'";
            isFirst = false;
        }
    }

    outputStream << " }";
    return outputStream;
}

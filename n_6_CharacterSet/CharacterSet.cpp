#include "CharacterSet.h"

#include <iomanip>
#include <string>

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
        uint8_t index = static_cast<uint8_t>(static_cast<unsigned char>(string[i]));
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
    uint8_t index = static_cast<uint8_t>(static_cast<unsigned char>(symbol));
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

// Difference: elements of *this that are not in other.
CharacterSet CharacterSet::operator/(const CharacterSet& other) const
{
    CharacterSet result(*this);
    result &= ~other;
    return result;
}

CharacterSet CharacterSet::operator~() const
{
    CharacterSet result(*this);
    result.invertAll();
    return result;
}

// Adds a single symbol to the set (set union with {symbol}).
CharacterSet CharacterSet::operator+(const char symbol) const
{
    CharacterSet result(*this);
    result.setValue(static_cast<uint8_t>(static_cast<unsigned char>(symbol)), true);
    return result;
}

// Removes a single symbol from the set (set difference with {symbol}).
CharacterSet CharacterSet::operator-(const char symbol) const
{
    CharacterSet result(*this);
    result.setValue(static_cast<uint8_t>(static_cast<unsigned char>(symbol)), false);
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
    std::ios::fmtflags oldFlags = outputStream.flags();
    char oldFill = outputStream.fill();

    outputStream << "{ ";
    bool isFirst = true;

    for (uint32_t i = 0; i < 256; ++i)
    {
        if (charSet.contains(static_cast<char>(i)))
        {
            if (!isFirst)
            {
                outputStream << ", ";
            }

            unsigned char symbol = static_cast<unsigned char>(i);

            if (std::isprint(symbol))
            {
                outputStream << "'" << static_cast<char>(symbol) << "'";
            }
            else
            {
                // Non-printable characters are shown as hex escapes (\xNN),
                // so the output stays readable on any console.
                outputStream << "\\x" << std::hex << std::uppercase
                             << std::setw(2) << std::setfill('0')
                             << static_cast<int>(symbol)
                             << std::dec << std::nouppercase;
            }

            isFirst = false;
        }
    }

    outputStream << " }";

    outputStream.flags(oldFlags);
    outputStream.fill(oldFill);
    return outputStream;
}

#pragma once

#include <cstdint>
#include <iostream>
#include <cstring>
#include <cassert>

#include "BooleanVector.h"

class CharacterSet : public BooleanVector
{
public:
    CharacterSet();
    CharacterSet(const char* string);
    CharacterSet(const CharacterSet& other) = default;
    CharacterSet(CharacterSet&& other) noexcept = default;
    virtual ~CharacterSet() = default;

    CharacterSet& operator=(const CharacterSet& other) = default;
    CharacterSet& operator=(CharacterSet&& other) noexcept = default;

    virtual void outputToConsole() const ;
    virtual void inputFromConsole();

    bool contains(const char symbol) const;
    uint32_t getCardinality() const;

    bool operator==(const CharacterSet& other) const;
    bool operator!=(const CharacterSet& other) const;

    CharacterSet operator|(const CharacterSet& other) const;

    CharacterSet operator&(const CharacterSet& other) const;

    CharacterSet operator/(const CharacterSet& other) const;

    CharacterSet operator~() const;

    CharacterSet operator+(const char symbol) const;

    CharacterSet operator-(const char symbol) const;

private:
    static const uint32_t NUM_CHARS = 256;
};

std::istream& operator>>(std::istream& inputStream, CharacterSet& charSet);
std::ostream& operator<<(std::ostream& outputStream, const CharacterSet& charSet);

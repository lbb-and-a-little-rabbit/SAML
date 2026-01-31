#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

namespace sa{

class Real_Integer{
    bool isPositive();
    std::string absolute();

public:
    bool positive;
    std::string val;

    Real_Integer();
    Real_Integer(std::string value);
    Real_Integer(bool pos,std::string value);
    Real_Integer(const sa::Real_Integer &real_integer);

    Real_Integer operator + (const sa::Real_Integer &other) const;
    Real_Integer operator - (const sa::Real_Integer &other) const;
    Real_Integer operator * (const sa::Real_Integer &other) const;
    Real_Integer operator / (const sa::Real_Integer &other) const;
    Real_Integer& operator = (const sa::Real_Integer &real_integer);

    bool operator == (const sa::Real_Integer &other) const;
    bool operator != (const sa::Real_Integer &other) const;
};

}
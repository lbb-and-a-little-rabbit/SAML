#include <SAML/Super_Calculator.h>
#include <iostream>

int main() {
    sa::Real_Integer a("123456789");
    sa::Real_Integer b("987654321");

    std::cout << (a * b).val << std::endl;
}
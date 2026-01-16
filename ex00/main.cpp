#include "Bureaucrat.hpp"
#include <iostream>

int main()
{
    try {
        Bureaucrat b("John", 1);
        std::cout << b.getName() << ", Grade: " << b.getGrade() << std::endl;
        std::cout << b << std::endl;
        b.incrementGrade(); // This should throw GradeTooHighException
    } catch (const std::exception& e) {
        std::cout << "Caught general exception: " << e.what() << std::endl;
    }

    return 0;
}
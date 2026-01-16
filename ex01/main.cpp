#include <iostream>
#include "Bureaucrat.hpp"
#include "Form.hpp"

int main()
{
    try
    {
        Bureaucrat bur("Alice", 50);
        Form formA("FormA", 30, 20);
        Form formB("FormB", 60, 40);

        std::cout << bur << std::endl;
        std::cout << formA << std::endl;
        std::cout << formB << std::endl;

        bur.signForm(formA); // Should fail
        bur.signForm(formB); // Should succeed

        std::cout << formA << std::endl;
        std::cout << formB << std::endl;

        bur.incrementGrade();
        bur.incrementGrade();
        std::cout << "After incrementing grade: " << bur << std::endl;

        bur.signForm(formA); // Should succeed now
        std::cout << formA << std::endl;
    }
    catch (const std::exception& e) // this don't catch any things from FORM because we catch them in signForm method
                                    // this is catch for Bureaucrat exceptions   || or when create Form with invalid grades.
    {
        std::cerr << "Exception: " << e.what() << std::endl;
    }

    return 0;
}
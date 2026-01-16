#include "AForm.hpp"
#include "Bureaucrat.hpp"
#include "PresidentialPardonForm.hpp"
#include "RobotomyRequestForm.hpp"
#include "ShrubberyCreationForm.hpp"

int main()
{
    Bureaucrat bur("Yael", 3);
    // ShrubberyCreationForm form1("home");
    // RobotomyRequestForm form2("Bender");
    PresidentialPardonForm form3("Marvin");
    // std::cout << bur << std::endl;
    // std::cout << form1 << std::endl;
    // std::cout << form2 << std::endl;
    std::cout << form3 << std::endl;
    try
    {
        bur.signForm(form3);
        bur.executeForm(form3);
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    return 0;
}
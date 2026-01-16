#include "Intern.hpp"

int main()
{
    Intern someRandomIntern;
    Bureaucrat bur("Yael", 1);

    // AForm* rrf;
    // rrf = someRandomIntern.makeForm("robotomy request", "Bender");
    // delete rrf;

    // AForm* scf;
    // scf = someRandomIntern.makeForm("shrubbery creation", "Home");
    // delete scf;

    AForm* ppf;
    ppf = someRandomIntern.makeForm("presidential pardon", "Fry");
    bur.signForm(*ppf);
    bur.executeForm(*ppf);
    delete ppf;
    std::cout << "-------------------" << std::endl;
    AForm* unknown;
    unknown = someRandomIntern.makeForm("unknown form", "Target");
    delete unknown;

    return 0;
}
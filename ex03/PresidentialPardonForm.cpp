#include "PresidentialPardonForm.hpp"
#include "Bureaucrat.hpp"

PresidentialPardonForm::PresidentialPardonForm() : AForm("PresidentialPardonForm", 25, 5), target("Default")
{
    std::cout << "PresidentialPardonForm Default constructor called" << std::endl;
}
PresidentialPardonForm::PresidentialPardonForm(const std::string& target) : AForm("PresidentialPardonForm", 25, 5), target(target)
{
    std::cout << "PresidentialPardonForm " << target << " constructor called" << std::endl;
}

PresidentialPardonForm::PresidentialPardonForm(const PresidentialPardonForm& copy) : AForm(copy)
{
    this->target = copy.target; 
    std::cout << "PresidentialPardonForm Copy constructor called" << std::endl;
}

PresidentialPardonForm& PresidentialPardonForm::operator=(const PresidentialPardonForm& copy)
{
    std::cout << "PresidentialPardonForm copy Assignment operator called" << std::endl;
    this->target = copy.target;
    return *this;
}

PresidentialPardonForm::~PresidentialPardonForm()
{
    std::cout << "PresidentialPardonForm " << target << " Destructor called" << std::endl;
}

void PresidentialPardonForm::execute(Bureaucrat const & bru) const
{
    if (this->getIsSigned() == false)
        throw AForm::GradeTooLowException();
    if (bru.getGrade() <= this->getGradeToExecute())
        std::cout << target << " has been pardoned by Zaphod Beeblebrox." << std::endl;
    else
        throw AForm::GradeTooLowException();
}


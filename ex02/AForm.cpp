#include "AForm.hpp"
#include "Bureaucrat.hpp"

AForm::AForm() : name("Default"), isSigned(false), gradeToSign(50), gradeToExecute(50)
{
    std::cout << "AForm Default constructor called" << std::endl;
}

AForm::AForm(const std::string& name, const int gradeToSign, const int gradeToExecute)
    : name(name), isSigned(false), gradeToSign(gradeToSign), gradeToExecute(gradeToExecute)
{
    std::cout << "AForm " << name << " constructor called" << std::endl;

    if (gradeToSign < 1 || gradeToExecute < 1)
        throw GradeTooHighException();
    if (gradeToSign > 150 || gradeToExecute > 150)
        throw GradeTooLowException();
}

AForm::AForm(const AForm& copy)
    : name(copy.name), isSigned(copy.isSigned), gradeToSign(copy.gradeToSign), gradeToExecute(copy.gradeToExecute)
{
    std::cout << "AForm " << name << " copy constructor called" << std::endl;
}
AForm& AForm::operator=(const AForm& copy)
{   
    std::cout << "AForm " << name << " assignment operator called" << std::endl;
    this->isSigned = copy.isSigned;
    return *this;
}

AForm::~AForm()
{
    std::cout << "AForm " << name << " destructor called" << std::endl;
}

const std::string& AForm::getName() const
{
    return name;
}

bool AForm::getIsSigned() const
{
    return isSigned;
}

int AForm::getGradeToSign() const
{
    return gradeToSign;
}

int AForm::getGradeToExecute() const
{
    return gradeToExecute;
}


const char* AForm::GradeTooHighException::what() const throw()
{
    return "Grade is too high";
}
const char* AForm::GradeTooLowException::what() const throw()
{
    return "Grade is too low";
}

std::ostream& operator<<(std::ostream& os, const AForm& form)
{
    os << form.getName() << ", Signed: " << form.getIsSigned() << ", Grade to Sign: " << form.getGradeToSign() << ", Grade to Execute: " << form.getGradeToExecute();
    return os;
}

void AForm::beSigned(const Bureaucrat& bur)
{
    if(bur.getGrade() <= this->getGradeToSign())
    {
        if(this->isSigned == false)
            this->isSigned = true;
    }
    else
        throw AForm::GradeTooLowException();
}

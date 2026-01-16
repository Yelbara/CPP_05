#include "Form.hpp"
#include "Bureaucrat.hpp"

Form::Form() : name("Default"), isSigned(false), gradeToSign(50), gradeToExecute(50)
{
    std::cout << "Form Default constructor called" << std::endl;
}

Form::Form(const std::string& name, const int gradeToSign, const int gradeToExecute)
    : name(name), isSigned(false), gradeToSign(gradeToSign), gradeToExecute(gradeToExecute)
{
    std::cout << "Form " << name << " constructor called" << std::endl;

    if (gradeToSign < 1 || gradeToExecute < 1)
        throw GradeTooHighException();
    if (gradeToSign > 150 || gradeToExecute > 150)
        throw GradeTooLowException();
}

Form::Form(const Form& copy)
    : name(copy.name), isSigned(copy.isSigned), gradeToSign(copy.gradeToSign), gradeToExecute(copy.gradeToExecute)
{
    std::cout << "Form " << name << " copy constructor called" << std::endl;
}
Form& Form::operator=(const Form& copy)
{   
    std::cout << "Form " << name << " assignment operator called" << std::endl;
    this->isSigned = copy.isSigned;
    return *this;
}

Form::~Form()
{
    std::cout << "Form " << name << " destructor called" << std::endl;
}

const std::string& Form::getName() const
{
    return name;
}

bool Form::getIsSigned() const
{
    return isSigned;
}

int Form::getGradeToSign() const
{
    return gradeToSign;
}

int Form::getGradeToExecute() const
{
    return gradeToExecute;
}


const char* Form::GradeTooHighException::what() const throw()
{
    return "Grade is too high";
}
const char* Form::GradeTooLowException::what() const throw()
{
    return "Grade is too low";
}

std::ostream& operator<<(std::ostream& os, const Form& form)
{
    os << form.getName() << ", Signed: " << form.getIsSigned() << ", Grade to Sign: " << form.getGradeToSign() << ", Grade to Execute: " << form.getGradeToExecute();
    return os;
}

void Form::beSigned(const Bureaucrat& bur)
{
    if(bur.getGrade() <= this->getGradeToSign())
    {
        if(this->isSigned == false)
            this->isSigned = true;
    }
    else
        throw Form::GradeTooLowException();
}






/*
    c++:
        int x = 5;
        int ref = x;
------------------------------------------------------------------------------------------------------------------------
    assembly:
        mov     DWORD PTR [rbp-12], 5 // ✅ mov → copies the value stored in memory  to register (or vice versa)., does not give address of memory itself.
        lea     rax, [rbp-12]
        mov     QWORD PTR [rbp-8], rax
------------------------------------------------------------------------------------------------------------------------
        //information:
            [rbp-12] =:> thi is memory.
            rax =:> this is register.
            // ✅ mov →::> copies the value stored in memory  to register (or vice versa)., does not give address of memory itself.
            // ✅ lea →::> loads the effective address of the source operand into the destination register. It gives the address of memory itself.
------------------------------------------------------------------------------------------------------------------------
        //explanation:
        [rbp-12] = x, not &x.
        lea rax, [rbp-12] → puts the address of x into rax. => ref = &x
        mov QWORD PTR [rbp-8], rax → stores the address of x
-------------------------------------------------------------------------------------------------------------------
        _____
        ___>>>>>> Explanation <<<<<___
            [rbp-8] = stack slot reserved by compiler for reference helper
            rax (which is &x) is copied into [rbp-8]
            [rbp-8] does not belong to C++ ref — it’s just compiler storage

*/

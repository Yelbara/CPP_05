#include "Bureaucrat.hpp"

Bureaucrat::Bureaucrat() : name("Default"), grade(150)  
{
    std::cout << "Default constructor called" << std::endl;
}

Bureaucrat::Bureaucrat(std::string name, int grade) : name(name), grade(grade)
{
    std::cout << name << " constructor called" << std::endl;
    if (grade < 1)
        throw Bureaucrat::GradeTooHighException();
    if (grade > 150)
        throw Bureaucrat::GradeTooLowException();
}

Bureaucrat::Bureaucrat(const Bureaucrat& copy) : name(copy.name), grade(copy.grade)
{
    std::cout << "Copy constructor called" << std::endl;
}

Bureaucrat& Bureaucrat::operator =(const Bureaucrat& copy)
{
    std::cout << "copy Assignment operator called" << std::endl;
    this->grade = copy.grade;
    return *this;
}

Bureaucrat::~Bureaucrat()
{
    std::cout << name << " Destructor called" << std::endl;
}

std::string Bureaucrat::getName() const
{
    return this->name;
}

int Bureaucrat::getGrade() const
{
    return this->grade;
}

void Bureaucrat::incrementGrade()
{
   /*
            Bureaucrat::GradeTooHighException
                // This is a TYPE, not an object.
                // Types do not exist in memory, so they cannot be thrown.

            // throw requires a VALUE (an object), not a type.

            Bureaucrat::GradeTooHighException();
                // This creates a temporary object (a value).
                // The object exists in memory (like 5 or 'c'),
                // so it can be thrown.
                // The exception system will destroy it automatically after catch.
    */
    if (this->grade <= 1)
        throw Bureaucrat::GradeTooHighException();
    this->grade--;
}

void Bureaucrat::decrementGrade()
{
    if (this->grade >= 150)
        throw Bureaucrat::GradeTooLowException();
    this->grade++;
}

const char* Bureaucrat::GradeTooHighException::what() const throw()
{
    return "Grade is too high";
}

const char* Bureaucrat::GradeTooLowException::what() const throw()
{
    return "Grade is too low";
}

std::ostream& operator<<(std::ostream& os, Bureaucrat& ref)
{
    os << ref.getName() << ", bureaucrat grade " << ref.getGrade() << "." << std::endl;
    return os;
}
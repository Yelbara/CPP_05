#include "RobotomyRequestForm.hpp"
#include "Bureaucrat.hpp"

RobotomyRequestForm::RobotomyRequestForm() : AForm("RobotomyRequestForm", 72, 45), target("Default")
{
    // :Form("RobotomyRequestForm", 72, 45) :> if don't use this so compiler will try to call Form default constructor and make defult valuse for sign grade and execute grade. !!!
    std::cout << "RobotomyRequestForm Default constructor called" << std::endl;
}
RobotomyRequestForm::RobotomyRequestForm(const std::string& target) : AForm("RobotomyRequestForm", 72, 45), target(target)
{
    std::cout << "RobotomyRequestForm " << target << " constructor called" << std::endl;
}

RobotomyRequestForm::RobotomyRequestForm(const RobotomyRequestForm& copy) : AForm(copy)
{
    this->target = copy.target; 
    std::cout << "RobotomyRequestForm Copy constructor called" << std::endl;
}

RobotomyRequestForm& RobotomyRequestForm::operator=(const RobotomyRequestForm& copy)
{
    std::cout << "RobotomyRequestForm copy Assignment operator called" << std::endl;
    this->target = copy.target;
    return *this;
}

RobotomyRequestForm::~RobotomyRequestForm()
{
    std::cout << "RobotomyRequestForm " << target << " Destructor called" << std::endl;
}

void RobotomyRequestForm::execute(Bureaucrat const & bru) const
{
    if (this->getIsSigned() == false)
        throw AForm::GradeTooLowException();
    if (bru.getGrade() <= this->getGradeToExecute())
    {
        std::cout << "Brrrr... drilling noises " << std::endl;
        srand(time(NULL)); // time(NULL) :> to get useconds_t. || srand(unsigned int seed); :> seed value to initialize the random number generator.
        int random = rand() % 2; // generates one number: 0 or 1 in all execution
        if (random == 0)
            std::cout << target << " has been robotomized successfully." << std::endl;
        else
            std::cout << "Robotomy failed on " << target << "." << std::endl;
    }
    else
        throw AForm::GradeTooLowException();
}

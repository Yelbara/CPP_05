#include "ShrubberyCreationForm.hpp"
#include "Bureaucrat.hpp"

ShrubberyCreationForm::ShrubberyCreationForm() : AForm("ShrubberyCreationForm", 145, 137), target("Default")
{
    std::cout << "ShrubberyCreationForm Default constructor called" << std::endl;
}
ShrubberyCreationForm::ShrubberyCreationForm(const std::string& target) : AForm("ShrubberyCreationForm", 145, 137), target(target)
{
    std::cout << "ShrubberyCreationForm " << target << " constructor called" << std::endl;
}
ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm& copy) : AForm(copy)
{
    this->target = copy.target; 
    std::cout << "ShrubberyCreationForm Copy constructor called" << std::endl;
}
ShrubberyCreationForm& ShrubberyCreationForm::operator=(const ShrubberyCreationForm& copy)
{
    std::cout << "ShrubberyCreationForm copy Assignment operator called" << std::endl;
    this->target = copy.target;
    return *this;
}
ShrubberyCreationForm::~ShrubberyCreationForm()
{
    std::cout << "ShrubberyCreationForm " << target << " Destructor called" << std::endl;
}

void ShrubberyCreationForm::execute(Bureaucrat const & bru) const
{
    if (this->getIsSigned() == false)
        throw AForm::GradeTooLowException();
    if (bru.getGrade() <= this->getGradeToExecute())
    {
        std::string n_file;
        n_file = target + "_shrubbery";
        std::ofstream o_file;
        o_file.open((const char*)n_file.c_str()); // this is == ths two line :> // std::ofstream o_file(n_file);
        if(! o_file.is_open())
        {
            std::cout << "Error in creating file!" << std::endl;
            return ;
        }
        o_file << "     _-_" << std::endl;
        o_file << "  /~~   ~~\\" << std::endl;
        o_file << " /~~       ~~\\" << std::endl;
        o_file << "{             }" << std::endl;
        o_file << " \\  _- _-  /" << std::endl;
        o_file << "   ~  \\\\ //  ~" << std::endl;
        o_file << "_- -   | | _- _" << std::endl;
        o_file << "  _ -  | |   -_" << std::endl;
        o_file << "      // \\\\" << std::endl;
        o_file.close();
    }
    else
        throw AForm::GradeTooLowException();
}
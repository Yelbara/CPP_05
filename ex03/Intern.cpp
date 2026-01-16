#include "Intern.hpp"

Intern::Intern()
{
    std::cout << "Intern default constructor called" << std::endl;
}
Intern::Intern(const Intern& other)
{
    std::cout << "Intern copy constructor called" << std::endl;
    (void)other; // make this about other to avoid unused parameter warning
}
Intern& Intern::operator=(const Intern& other)
{
    std::cout << "Intern assignment operator called" << std::endl;
    (void)other; 
    return *this;
}
Intern::~Intern()
{
    std::cout << "Intern destructor called" << std::endl;
}

AForm* Intern::createRobotomyRequestForm(const std::string& target)
{
    return new RobotomyRequestForm(target);
}
AForm* Intern::createShrubberyCreationForm(const std::string& target)
{
    return new ShrubberyCreationForm(target);
}
AForm* Intern::createPresidentialPardonForm(const std::string& target)
{
    return new PresidentialPardonForm(target);
}

AForm* Intern::makeForm(const std::string& formName, const std::string& target)
{
    int index = 0;
    std::string arr_forms[3] = {"robotomy request", "shrubbery creation", "presidential pardon"};
    //std::string arr_forms[3]  = {create object robotomy , create object shrubbery, create object presidential}; //  :::> this what i want to do i have index and i want to create object based on index
    /*
        and i have 3 function that create each form and return pointer to it object.
        i need stored him in array to call him with index. but !!!!!
            i can't store function in array in c++ . this is PROBLEM !
    !!! how stored function in array in c++ ? !!!
    :::.> have two solution :
        1- Using Function Pointers (C-style) >>> this is can use him new 
        2- Using std::function and std::vector (Modern C++) >>> this don't is forbidden  new
    ---------------- FUNCTION POINTERS  ----------------------------
    Syntax:
    ________
        return_type (*pointer_name)(parameter_types);
    benfits:
    ________
        Callbacks:::: Imagine you write a function that downloads a file.
            You don't know what the user wants to do when the download finishes (play a sound? show a message?).
            You let the user pass a "Function Pointer" to your downloader.
            When finished, your code calls that pointer.
            Your code doesn't need to know what the function does, only how to call it.
        State Machines:::: In robotics or embedded systems, you might have an array of functions representing "Idle", "Walking", and "Turning".
            Instead of a giant if/else, you just change the pointer to the next "state" function [2].
    

    */
    AForm* (Intern::*forms_ptr[3])(const std::string& target) = {
        // AForm* (Intern::*forms_ptr[3])(const std::string& target) = forms_ptr[3] = array of pointer | Intern:: 0 :> + to member function of Intern class that  AForm* return type and take const string& target as parameter
        &Intern::createRobotomyRequestForm,
        &Intern::createShrubberyCreationForm,
        &Intern::createPresidentialPardonForm
    };
    
    while(index < 3)
    {
        if(formName == arr_forms[index])
        {
            std::cout << "Intern creates " << formName << std::endl;
            return (this->*forms_ptr[index])(target);
        }
        index++;
    }
    std::cout << "Intern couldn't find the form " << formName << std::endl;
    return NULL;
}

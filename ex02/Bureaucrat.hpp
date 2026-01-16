#ifndef BUREAUCRAT_HPP
#define BUREAUCRAT_HPP

#include <iostream>
#include <string>
// #include "Form.hpp"
class AForm;

class Bureaucrat
{
    private:
        const std::string name;
        int  grade;
    public:
        Bureaucrat();
        Bureaucrat(std::string name, int grade);
        Bureaucrat(const Bureaucrat& copy);
        Bureaucrat& operator =(const Bureaucrat& copy);
        ~Bureaucrat();
        std::string getName() const;
        int getGrade() const;
        void incrementGrade();
        void decrementGrade();
        //------------ add ex01--------------
        void  signForm(AForm& ref_form);
        //-------------- add ex02---------------------
        void executeForm(AForm const & form) const;
        class GradeTooHighException : public std::exception
        {
            public:
                const char* what() const throw();
        };

        class GradeTooLowException : public std::exception
        {
            public:
                const char* what() const throw();
        };


};

std::ostream& operator<<(std::ostream& os, Bureaucrat& ref);

#endif
#ifndef FORM_HPP
#define FORM_HPP

#include <iostream>
#include <string>

/*----------------- BIG INFORMATION-------------------------*/
// #include "Bureaucrat.hpp" :> error !!!
class Bureaucrat;
//------------------EXPLANATION--------------------------//
/*
        //THIS IS ERROR ::
Form.hpp includes Bureaucrat.hpp, and Bureaucrat.hpp includes Form.hpp → circular include.
The compiler sees Form.hpp first, includes Bureaucrat.hpp, which includes Form.hpp again, but include guards skip it.
Now compiler reaches void beSigned(const Bureaucrat& bur); in Form.hpp, but Bureaucrat is unknown, so it errors.
-----------------------------------------------
        //SOLUTION :: forward declaration
//--------------------------
// Forward declaration tells the compiler:
    There exists a class named Bureaucrat somewhere.
    I may use it as a type reference or pointer,
    but I do not know its size or members yet.”
// EXAMPLE WITH FORWARD DECLARATION ::
        // ✅ allowed
    Bureaucrat* ptr; // ✅ allowed don't need know size
    Bureaucrat& ref; // ✅ allowed don't need know size
        // ❌ not allowed
    Bureaucrat obj; // ❌ not allowed need know size
    obj.getGrade(); // ❌ not allowed Compiler only knows the class exists, not what functions or variables it has.
    class MyForm : public Bureaucrat {}; // ❌ error: full class needed

//-------------------------------
Forward declaration class Bureaucrat; tells compiler: “Bureaucrat exists as a class.” this is IN HEADER FILE !!!.
Compiler can now accept references/pointers to it.
In the .cpp file, including both headers gives the compiler full class definitions, allowing size, member functions, and full usage.
-----------------------------------------------
        //ERROR TO CIRCULAR INCLUDE ::
If both headers include each other, it creates a circular dependency.
FIXED HIM ::>  with IFNDEF guards, but it's still bad design.
Include guards prevent infinite loops, forward declarations break circular dependencies, and .cpp includes provide full definitions.
*/
/*----------------------------------------------------------*/

class AForm
{
    private:
        const std::string name;
        bool isSigned;
        const int gradeToSign;
        const int gradeToExecute;
    public:
        AForm();
        AForm(const std::string& name, const int gradeToSign, const int gradeToExecute);
        AForm(const AForm& copy);
        AForm& operator=(const AForm& copy);
        virtual ~AForm();
        //  ~AForm(); // error  this i need make this virtual destructor ?
        const std::string& getName() const;
        bool getIsSigned() const;
        int getGradeToSign() const;
        int getGradeToExecute() const;
        void beSigned(const Bureaucrat& bur);
        virtual void execute(Bureaucrat const & bru) const = 0;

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


std::ostream& operator<<(std::ostream& os, const AForm& form);

#endif
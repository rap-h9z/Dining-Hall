#ifndef STUDENT_H_INCLUDED
#define STUDENT_H_INCLUDED
#include <iostream>
#include <string.h>
#include <algorithm>
#include"user.h"
#include "meal.h"
#include "reservation.h"
using namespace std;

class Student:public User
{
    string _student_id;
    string _email;
    string _phone;
    float _balance;
    bool _is_active;
    vector<Reservation> _reserves;
    
    public:
    Student(int userid=000000,string name=" ",string lastname=" ",string hashedpass=" ",string studentid=" ",string email=" ",string phone=" ",float balance=0.00,bool active=false);
    void print()const;
    void reserve_meal(Meal);
    bool cancel_reservation(Reservation);
    bool isactive();
    void activated();
    void deavtivated();
    void getType();

    //setters()
    void setstudentid(string studentid)
    {
        if (studentid.length()==10&& all_of(studentid.begin(),studentid.end(),::isdigit))
            _student_id=studentid;
        else
        {
            throw runtime_error("Student ID must be 10 digits.");
        }
    }
    void setemail(string email)
    {
        if(email.find("@gmail.com")!=string::npos)
           _email=email;
        else 
           throw runtime_error("INVALID !!");

    }
    void setphone(string phone)
    {
        if (phone.length()==11)
            _phone=phone;
        else
            throw runtime_error("INVALID phone number!!");   
    }
    void setbalance(float balance){_balance=(balance>=0)?balance:0;}
    void setactive(bool active){_is_active=active;}
    void setreserves(vector<Reservation> reservations){_reserves=reservations;}

    //getters()
    string getstudentid()const{return _student_id;}
    string getemail()const{return _email;}
    string getphone()const{return _phone;}
    float getbalance()const{return _balance;}
    bool getactive()const{return _is_active;}
    vector<Reservation>& getreserves() { return _reserves; }           
    const vector<Reservation>& getreserves() const { return _reserves;}

};
#endif
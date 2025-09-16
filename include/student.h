#ifndef STUDENT_H_INCLUDED
#define STUDENT_H_INCLUDED
#include <iostream>
#include <string.h>
#include <algorithm>
#include "user.h"
#include "meal.h"
#include "reservation.h"
#include "json.hpp"
using namespace std;
using json = nlohmann::json;

class Student : public User
{
    string _student_id;
    string _email;
    string _phone;
    float _balance;
    bool _is_active;
    vector<Reservation> _reserves;
    UserType _t;

public:
    Student(int userid = 0, string name = " ", string lastname = " ", string hashedpass = " ", string studentid = " ", string email = " ", string phone = " ", float balance = 0.00, bool active = false);
    void print() const;
    void reserve_meal(Meal);
    bool cancel_reservation(Reservation);
    bool isactive();
    void activated();
    void deavtivated();
    void getType();

    // setters()
    void setstudentid(string studentid)
    {
        if (studentid.length() == 10 && all_of(studentid.begin(), studentid.end(), ::isdigit))
            _student_id = studentid;
        else
        {
            throw runtime_error("Student ID must be 10 digits.");
        }
    }
    void setemail(string email)
    {
        if (email.find("@gmail.com") != string::npos)
            _email = email;
        else
            throw runtime_error("INVALID !!");
    }
    void setphone(string phone)
    {
        if (phone.length() == 10)
            _phone = phone;
        else
            throw runtime_error("INVALID phone number!!");
    }
    void setbalance(float balance) { _balance = (balance >= 0) ? balance : 0; }
    void setactive(bool active) { _is_active = active; }
    void setreserves(vector<Reservation> reservations) { _reserves = reservations; }

    // getters()
    string getstudentid() const { return _student_id; }
    string getemail() const { return _email; }
    string getphone() const { return _phone; }
    float getbalance() const { return _balance; }
    bool getactive() const { return _is_active; }
    vector<Reservation> &getreserves() { return _reserves; }
    const vector<Reservation> &getreserves() const { return _reserves; }
};

namespace nlohmann
{
    template <>
    struct adl_serializer<Student>
    {
        static void to_json(json &j, const Student &s)
        {
            j = json{
                {"name",s.getname()},
                {"last_name",s.getlastname()},
                {"user_id",s.getuserid()},
                {"student_id", s.getstudentid()},
                {"email", s.getemail()},
                {"phone", s.getphone()},
                {"hashed_password",s.gethashedpass()},
                {"balance", s.getbalance()},
                {"is_active", s.getactive()}};
        }

        static void from_json(const json &j, Student &s)
        {
            s.setname(j.at("name").get<string>());
            s.setlastname(j.at("last_name").get<string>());
            s.setuserid(j.at("user_id").get<long long>());
            s.setstudentid(j.at("student_id").get<string>());
            s.setemail(j.at("email").get<string>());
            s.setphone(j.at("phone").get<string>());
            s.sethashedpass(j.at("hashed_password").get<string>());
            s.setbalance(j.at("balance").get<float>());
            s.setactive(j.at("is_active").get<bool>());
        }
    };
}
#endif
#ifndef USER_H_INCLUDED
#define USER_H_INCLUDED
#include<iostream>
#include<string.h>
#include "json.hpp"
using namespace std;
enum UserType{student,admin};
class User
{
    int _user_ID;
    string _name;
    string _last_name;
    string _hashedpassword;
    public:
    User(int userid=000000,string name=" ",string lastname=" ",string hashedpass=" ");
    virtual void print()const;
    virtual void getType();

    //setters
    void setuserid(int userid)
    {
       if (userid>=10000000)
          _user_ID=userid;
        else
            throw runtime_error("User ID must be at least 8 digits.");  
       
    }
    void setname(string name){_name=name;}
    void setlastname(string lastname){_last_name=lastname;}
    void sethashedpass(string hashedpass){_hashedpassword=hashedpass;}

    //getters
    int getuserid()const{return _user_ID;}
    string getname()const{return _name;}
    string getlastname()const{return _last_name;}
    string gethashedpass()const{return _hashedpassword;}

    void setPassword(string password);
    bool checkPassword(string password);

};
namespace nlohmann
{
    template<>
    struct adl_serializer<User> 
    {
        static void to_json(json& j, const User& user) {
            j = json{{"user_id", user.getuserid()},
                     {"name", user.getname()},
                     {"last_name", user.getlastname()},
                     {"hashed_password", user.gethashedpass()}};
        }

        static void from_json(const json& j, User& user) {
            user.setuserid(j.at("user_id").get<int>());
            user.setname(j.at("name").get<string>());
            user.setlastname(j.at("last_name").get<string>());
            user.sethashedpass(j.at("hashed_password").get<string>());
        }
    };

}
#endif
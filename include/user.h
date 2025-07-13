#ifndef USER_H_INCLUDED
#define USER_H_INCLUDED
#include<iostream>
#include<string.h>
#include "json.hpp"
using namespace std;
enum UserType{student,admin};
NLOHMANN_JSON_SERIALIZE_ENUM(UserType,{
    {student,"Student"},
    {admin,"Admin"},
})
class User
{
    long long _user_ID;
    string _name;
    string _last_name;
    string _hashedpassword;
    public:
    User(long long userid=10000000,string name=" ",string lastname=" ",string hashedpass=" ");
    virtual void print()const;
    virtual void getType();

    //setters
    void setuserid(long long userid)
    {
       if (userid>=1000000)
          _user_ID=userid;
        else
            throw runtime_error("User ID must be at least 8 digits.");  
       
    }
    void setname(string name){_name=name;}
    void setlastname(string lastname){_last_name=lastname;}
    void sethashedpass(string hashedpass){_hashedpassword=hashedpass;}

    //getters
    long long getuserid()const{return _user_ID;}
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

        static void from_json(const json& j, User& u) {
            u.setname(j.at("name").get<std::string>());
            u.setlastname(j.at("last_name").get<std::string>());
            u.sethashedpass(j.at("hashed_password").get<std::string>());
            u.setuserid(j.at("user_id").get<long long>());
        }    
    };

}
#endif
#ifndef USER_H
#define USER_H
#include <iostream>
#include "user.h"
using namespace std;
class Admin:public User
{
    UserType _t;
    public:
    Admin(User);
    void print()const;
    void getType();
};
namespace nlohmann {
template<>
struct adl_serializer<Admin> {
    static void to_json(json& j, const Admin& admin) {
        j = static_cast<const User&>(admin);
    }
    static void from_json(const json& j, Admin& admin) {
        User user = j.get<User>();
        admin = Admin(user);
    }
};
}

#endif
#include <iostream>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <sstream>
using namespace std;
#include "include/student.h"
#include "include/reservation.h"
#include "include/meal.h"
#include "include/dininghall.h"
#include "include/admin.h"
#include "include/panel.h"
#include "include/storage.h"
#include "include/user.h"
#include "include/shoppingcart.h"
#include "include/transaction.h"
#include "include/session.h"
#include "bcrypt/BCrypt.hpp"
#include "include/json.hpp"
#include "include/adminpanel.h"
#include "include/configpath.h"
using json=nlohmann::json;
namespace fs=std::filesystem;

//user
User::User(int userid,string name,string lastname,string hashedpass)
{
    setuserid(userid);
    setname(name);
    setlastname(lastname);
    sethashedpass(hashedpass);
}
void User::print()const
{
 cout<<"\nUser ID:"<<User::getuserid()<<"\nFull Name:"<<User::getname()<<" "<<getlastname()
 <<"\nHashed password: "<<gethashedpass();
}

void User::getType()
{cout<<"User";}

void User::setPassword(string password)
{
    string hash = BCrypt::generateHash(password);
    sethashedpass(hash);
}
bool User::checkPassword(string password)
{
    return BCrypt::validatePassword(password, gethashedpass());
}

//student
Student:: Student(int userid,string name,string lastname,string hashedpass,string studentid,string email,string phone,float balance,bool active)
:User(userid,name,lastname,hashedpass)
{
   _student_id=studentid;
   _email=email;
   _balance=balance;
   _is_active=active;
   _phone=phone;
}
void Student::print()const
{
    cout<<"\n---Student info---";
    User::print();
    cout<<"\nPhone: "<<getphone()<<"\nEmail: "<<getemail()<<"\nBalance: "<<getbalance()<<"\tStatus: ";
    if(getactive())
       cout<<"Active";
    else
        cout<<"Inactive";   

}

void Student::reserve_meal(Meal food)
{

        Reservation reserve;
        reserve.setmeal(food);
       //reserve.setdininghall();
        reserve.setreserveid(rand() % 1000000);
        reserve.setrstatus(Success);
        reserve.setcareatedat(time(nullptr));

}
bool Student:: cancel_reservation(Reservation reserve)
{
     char ans;
     if(reserve.getrstatus()==Success){
     cout<<"\nAre you sure you want to cancel? Y/N";
     cin>>ans;
     if (ans=='y'||ans=='Y')
     {
        reserve.setrstatus(Cancelled);
        _balance+=reserve.getmeal().getprice();
        return true;
     }
    }
    return false;
     
}
bool Student::isactive()
{
    return _is_active;
}
void Student::activated()
{
    _is_active=true;
}
void Student::deavtivated()
{
    _is_active=false;
}
void Student::getType()
{
    cout<<"User:Student"<<endl;
}

//admin
Admin::Admin(User user):User(user){}

void Admin::print()const
{
    cout<<"\n---Admin Info---";
    User::print();
}
void Admin::getType()
{
    cout<<"User:Admin"<<endl;
}


//reservation

Reservation::Reservation(int reservatinid,RStatus rstatus,time_t createtime,DiningHall *dininghall,Meal *meal)
{
    setreserveid(reservatinid);
    setrstatus(rstatus);
    setcareatedat(createtime);
    setdininghall(*dininghall);
    setmeal(*meal);
}
void Reservation::print()const
{
    _meal->print();
    cout<<"\nTime:"<<getcreatedat();
    cout<<"\nReservation ID: "<<getreserveid()<<"\tReservation status: "<<getrstatus()
    <<"\nDining Hall: ";
    _dHall->print();
}
bool Reservation::cancel()
{
    setrstatus(Cancelled);
    cout<<"Reservation cancelled.";
    return true;
}

//meal

Meal::Meal(string name,MealT mealtype,float price,int mealid,bool isactive,ReserveDay reserveday)
{
    setname(name);
    setmealtype(mealtype);
    setprice(price);
    setmealid(mealid);
    setisactive(isactive);
    setreserveday(reserveday);
}
void Meal::print()const
{
    cout<<"\n▶︎Day: "<<getreserveday()<<"\tMeal type: "<<getmealtype()<<"\tMeal name: "<<getname()<<"\nSide items: ";
    for (const string& item : _side_items) {
        cout << item << ",";
    }
     
    cout<<"\nPrice: "<<getprice()<<"\tMeal ID: "<<getmealid();
}

void Meal::update_price(float new_price)
{
    setprice(new_price);
    cout<<"Price Updated.";
}
void Meal::add_side_item(string item)
{   
    for (const string &sideitems:_side_items)
        if (sideitems==item)
           {cout<<"You already have it!";}
    
    _side_items.push_back(item);
}

//dininghall

DiningHall::DiningHall(string name,string add,int capacity,int hallid)
{
    setname(name);
    setadd(add);
    setcapacity(capacity);
    sethallid(hallid);
}
void DiningHall::print()const
{
    cout<<"Dining Hall name: "<<getname()<<gethallid()<<"\tCapacity: "<<getcapacity()<<"\nAddress: "<<getadd();
}

//panel
Panel::Panel(Student* student, Shoppingcart* cart) {
    _student = student;
    _shoppingcart = cart;
}
void Panel::action(int act)
{
    switch (act)
    {
    case 1:
        showStudentInfo();
        break;
    case 2:
        
        break;
    case 3:
        viewReservations();
        break;
    case 4:
        checkBalance();
        break;
    case 5:
        increaseBalance();
        break;
    case 6:
        
        break;
    case 7:
        exit();    
    default:
        break;
    }
}
void Panel::showmenu()
{
    cout<<"\n---User Panel---"
        <<"\n1.My info"
        <<"\n2.Meal reservation 🍽️"
        <<"\n3.My reservations✅"
        <<"\n4.My balance💶"
        <<"\n5.Add credit💰"
        <<"\n6.Transaction history📁"
        <<"\n7.exit👋🏻";
}
void Panel::showStudentInfo()
{
   _student->print();
}
void Panel::checkBalance()
{
    cout<<"\nYour Balance: "<<_student->getbalance();
}
void Panel::viewReservations()
{
    vector<Reservation> reservations = _student->getreserves();
    cout<<"\n---Reservations---";

    if(_student->getreserves().empty()){
       cout<<"\nNo reservations.";}

    for (unsigned long i = 0; i < reservations.size(); ++i) {
        reservations[i].print();}

}
void Panel::addToShoppingCart()
{
    int mealID;
    cout << "Enter the Meal ID to reserve: ";
    cin >> mealID;

    vector<Meal>::iterator meal = Storage::instance().findMeal(mealID);
    if (meal == Storage::instance().getallmeals().end()) {
        cout << "Meal not found." << endl;
        return;
    }

    Reservation reservation;
    reservation.setmeal(*meal);
    //reservation.setdininghall();
    reservation.setreserveid(rand() % 1000000);
    reservation.setrstatus(Not_Paid);
    reservation.setcareatedat(time(nullptr));

    _shoppingcart->addreservation(reservation);
}
void Panel::confirmShoppingCart()
{
    _shoppingcart->confirm(*_student);
}
void Panel::removeShoppingCartItem()
{
    int ID;
    cout<<"Enter the reservation ID :";
    cin>>ID;
    _shoppingcart->removereservation(ID);
     cout<<"Successfully Removed";
}
void Panel::increaseBalance()
{float amount;
    cout<<"Enter the deposit amount: ";
    cin>>amount;
    _student->setbalance(_student->getbalance()+amount);
    cout<<"your balance increased succesfully"<<"\nBalance:"<<_student->getbalance();
}

void Panel::viewRecentTransactions(){}

void Panel::cancelReservation(int id)
{ 
    vector<Reservation> reserves = _student->getreserves();
    for (unsigned long i = 0; i < reserves.size(); ++i) {
        if (reserves[i].getreserveid() ==id) {
            if (_student->cancel_reservation(reserves[i])) {
                cout << "Reservation cancelled successfully.";
            } else {
                cout << "Failed to cancel reservation.";
            }
            return;
        }
    }
    cout << "Reservation not found.";
}
void Panel::exit(){exit();}

//storage
Storage& Storage::instance()
{
    static Storage _storage;
    return _storage;
}
void Storage::addmeal(Meal meal)
{
    allmeals.push_back(meal);
    
}
void Storage::adddininghall(DiningHall dininghall)
{
    alldininghalls.push_back(dininghall);
}
void Storage::removemeal(int id)
{
    for (unsigned long i = 0; i < allmeals.size(); i++) {
        if (allmeals[i].getmealid() == id) {
            allmeals.erase(allmeals.begin() + i);
            cout << "Meal removed successfully.";
            return;
        }
    }
    cout << "Meal not found.";
}
void Storage::removedininghall(int id)
{
    for (unsigned long i = 0; i < alldininghalls.size(); i++) {
        if (alldininghalls[i].gethallid() == id) {
            alldininghalls.erase(alldininghalls.begin() + i);
            cout << "Dining hall removed successfully.";
            return;
        }
    }
    cout << "Dining hall not found.";
}
void Storage::mealactivation(int id,bool active)
{ 
    for(unsigned long i=0;i<allmeals.size();++i)
    {
        if(allmeals[i].getmealid()==id)
        { 
            allmeals[i].setisactive(active);
            cout<<"Meal is activated successfully.";
            return;
        }           
    }
    cout<<"Meal id: "<<id<<" not found!";
}
vector<Meal>::iterator Storage::findMeal(int mealid)
{
    for(unsigned long i=0 ; i < allmeals.size() ;++i)
    {
        if(allmeals[i].getmealid()==mealid)
            return allmeals.begin()+i;
    }
    return allmeals.end();
}
vector<DiningHall>::iterator Storage::findDiningHall(int hallid)
{
    for (unsigned long i=0 ; i<alldininghalls.size() ; ++i)
    {
        if(alldininghalls[i].gethallid()==hallid)
            return alldininghalls.begin()+i;
    }
    return alldininghalls.end();
}


//shoppintcart
Transaction Shoppingcart::confirm(Student &student)
{
    float totalamount=0.00;
   if(_reservations.empty())
      __throw_runtime_error("Your shopping cart is empty");
    else{  
    student.setreserves(_reservations);
    for( unsigned long i=0; i<_reservations.size() ;++i)
    {
        if(_reservations[i].getrstatus()==Not_Paid)
            totalamount+=_reservations[i].getmeal().getprice();
    }
    if(totalamount<=student.getbalance())
        student.setbalance(student.getbalance()-totalamount);
    else
        __throw_runtime_error("Not enough balance!\nplease add credit to your account first.");
    }
    Transaction t(
        rand() % 1000000,                         
        "TRK" + to_string(rand() % 10000000),
        totalamount,
        TransactionE::TransactionType::Payment,
        TransactionE::TransactionStatus::Completed,
        time(nullptr)
    );

    clear();

    cout << "Shopping cart confirmed.";
    return t;

}
void Shoppingcart::addreservation(Reservation reservation)
{
    _reservations.push_back(reservation);
    reservation.setrstatus(Not_Paid);
    cout<<"Added to Shppingcart";
}
void Shoppingcart::removereservation(int ID)
{
    for (unsigned long i=0; i < _reservations.size(); i++)
        if (_reservations[i].getreserveid()==ID){
            _reservations.erase(_reservations.begin()+i);
            break;
        }
}
void Shoppingcart::viewshoppingcartitems()
{
    cout<<"\n---Shoppingcart 🛒---";
    for (unsigned long i=0; i <_reservations.size(); i++)
    {
        _reservations[i].print();
    }
    
}
void Shoppingcart::clear()
{
    _reservations.clear();
}
//Trnsaction
Transaction::Transaction(int tid,string trackcode,float amount,TransactionE::TransactionType type,TransactionE::TransactionStatus status,time_t careatedat)
{
    settranid(tid);
    settrackcode(trackcode);
    setamout(amount);
    settrantype(type);
    settranstatus(status);
    setcreatedat(careatedat);
}

//Studentsession
StudentSession::SessionManager::SessionManager()
{
    _currentStudent = nullptr;
    _shopping_cart = nullptr;
    _studentID = 0;
}

StudentSession::SessionManager& StudentSession::SessionManager::instance() {
    static SessionManager _studentmanager;
    return _studentmanager;
}
void StudentSession::SessionManager::load_session()
{
    fs::path path= ConfigPaths::instance().j_reservations(nullptr)/(_currentStudent->getstudentid()+".json");
    json j;
    if(!fs::exists(path))
       cout<<"File not exist!";
    ifstream readstu (path);
    if(!readstu.is_open())
       cout<<"\nFailed to open the file";
    _currentStudent=new Student(j.at("student").get<Student>());
    readstu.close();

    fs::path path= ConfigPaths::instance().j_reservations(_currentStudent);
    json j;
    if(!fs::exists(path))
       cout<<"File not exist!";
    ifstream readreserves (path);
    if(!readreserves.is_open())
       cout<<"\nFailed to open the file";
    _currentStudent->setreserves(j.at("reservation").get<vector<Reservation>>());
    readreserves.close();

    fs::path path= ConfigPaths::instance().j_shoppingcart(_currentStudent);
    json j;
    if(!fs::exists(path))
       cout<<"File not exist!";
    ifstream readcart(path);
    if(!readcart.is_open())
       cout<<"\nFailed to open the file";
    _shopping_cart=new Shoppingcart(j.at("shoppingcart").get<Shoppingcart>());
    readcart.close();

    cout<<"\nWelcome "<<_currentStudent->getname()<<"🤩";
}
void StudentSession::SessionManager::save_session()
{
    fs::path session_path = ConfigPaths::instance().j_reservations(nullptr)/(_currentStudent->getstudentid()+".json");
    json j;
    ofstream writestu(session_path);
    if (!writestu.is_open())
        cout<<"\nFailed to open the file";

    j["student"]=*_currentStudent;
    writestu<< j.dump(4);
    writestu.close();

    fs::path session_path = ConfigPaths::instance().j_reservations(_currentStudent);
    json j;
    ofstream writereserves(session_path);
    if (!writereserves.is_open())
        cout<<"\nFailed to open the file";

    j["reservation"]=_currentStudent->getreserves();
    writereserves<< j.dump(4);
    writereserves.close();
    
    fs::path session_path = ConfigPaths::instance().j_shoppingcart(_currentStudent);
    json j;
    ofstream writecart(session_path);
    if (!writecart.is_open())
        cout<<"\nFailed to open the file";
    j["shoppingcart"] = *_shopping_cart;

    writecart << j.dump(4);
    writecart.close();

}
void StudentSession::SessionManager::login(string studentid, string pass)
{
    fs::path loginpath=ConfigPaths::instance().j_reservations(nullptr)/(studentid+".json");

    if (fs::exists(loginpath))
    {
        if(_currentStudent->checkPassword(pass))
        {
            load_session();
            cout<<"\nLogin successful";
            return;
        }
        else
        {
            throw runtime_error("Incorrect password!");
        }
    }
    
    fs::path csvfile=ConfigPaths::instance().getc_student();
    ifstream file(csvfile);
    if (!file.is_open())
        throw runtime_error("Failed to open the CSV file.");

    string line;
    while (getline(file, line)) {
        istringstream ss(line);
        string stuid, name, lastname, hashedpass, email, phone;

        getline(ss, stuid, ',');
        getline(ss, name, ',');
        getline(ss, lastname, ',');
        getline(ss, hashedpass, ',');
        getline(ss, email, ',');
        getline(ss, phone, ',');
        

        if (stuid == studentid) {
            _currentStudent = new Student(stoi(studentid), name, lastname, hashedpass,stuid, email, phone,0.00,true);
            _currentStudent->setPassword(pass);
            _shopping_cart = new Shoppingcart();
            _studentID = stoi(studentid);
            save_session();
            cout << "\nWelcom new friend😃";
            return;
        }
        file.close();
    }
    throw runtime_error("\nStudent ID not found!");
}

void StudentSession::SessionManager::logout()
{
    fs::path logoutpath=ConfigPaths::instance().j_reservations(nullptr)/(_currentStudent->getstudentid()+".json");
    json j;

    if(fs::exists(logoutpath))
        fs::remove(logoutpath);
    ofstream upstu(logoutpath);
    if(!upstu.is_open())
        cout<<"\nUnable to open the file for logging out.";
    j["student"]= *_currentStudent;
    upstu<<j.dump(4);
    upstu.close();

    fs::path logoutpath=ConfigPaths::instance().j_reservations(_currentStudent);
    json j;

    if(fs::exists(logoutpath))
        fs::remove(logoutpath);
    ofstream upreserves(logoutpath);
    if(!upreserves.is_open())
        cout<<"\nUnable to open the file for logging out.";
    j["reservation"]=_currentStudent->getreserves();
    upreserves<<j.dump(4);
    upreserves.close();

    fs::path logoutpath=ConfigPaths::instance().j_shoppingcart(_currentStudent);
    json j;

    if(fs::exists(logoutpath))
        fs::remove(logoutpath);
    ofstream upcart(logoutpath);
    if(!upcart.is_open())
        cout<<"\nUnable to open the file for logging out.";
    j["shoppingcart"]=*_shopping_cart;
    upcart<<j.dump(4);
    upcart.close();

    delete _currentStudent;
    _currentStudent=nullptr;
    delete _shopping_cart;
    _shopping_cart=nullptr;

    cout<<"\nBye👋🏻.comeback soon.";
}
//AdminSession
AdminSession::SessionManager::SessionManager(Admin *currentadmin,int adminid)
{
    _currentAdmin=currentadmin;
    _adminID=adminid;
}
void AdminSession::SessionManager::load_session()
{
    fs::path adminload=ConfigPaths::instance().adminpath(nullptr)/(_adminID+".json");
    ifstream load (adminload);
    if (!load.is_open())
        return;

    json j;
    load>>j;
    load.close();  
    
    _currentAdmin=new Admin(j["Admin"]);
    _createdat = j["created_at"];
    _lasttimeLogin = j["last_login"];
    _status = Authenticated;
}
void AdminSession::SessionManager::save_session()
{
    if(_currentAdmin==nullptr){
        cout<<"No admin to save.";
        return;}
    json j;
    j["Admin"]=*_currentAdmin;
    j["created_at"]=_createdat;
    j["last_login"]=_lasttimeLogin;

    fs::path saveadmin=ConfigPaths::instance().adminpath(nullptr)/(getadminid()+".json");
    ofstream file(saveadmin);
    if (!file.is_open()){
        cout<<"Unable to open file.";
        return;
    }
    file<<j.dump(4);
    file.close();
}
void AdminSession::SessionManager::login(string userid, string pass)
{
    fs::path loginadmin=ConfigPaths::instance().adminpath(nullptr)/(userid+".json");
    if(fs::exists(loginadmin)){
        cout<<"Admin not found!";
        return;}
    ifstream login (loginadmin);
    if(!login.is_open())
    {
        cout<<"Failed to open Admin file";
        return;
    }    

    json j;
    login>>j;
    login.close();

    User temp;
    j["admin"].get_to(temp);

    if(!temp.checkPassword(pass))
        __throw_runtime_error("Incorrect password!");
    
    _adminID=temp.getuserid();
    _currentAdmin=new Admin(temp); 
    _createdat=j["created_at"];
    _lasttimeLogin=time(nullptr);
    _status=Authenticated;
    
    save_session();
    cout<<"Welcome"<<_currentAdmin->getname()<<"(admin 👩🏻‍💻)";

}
void AdminSession::SessionManager::logout()
{
    fs::path outadmin =ConfigPaths::instance().adminpath(nullptr)/(getadminid()+".json");
    if(fs::exists(outadmin))
       fs::remove(outadmin);

    ofstream upadmin(outadmin);
    if(!upadmin.is_open())
       cout<<"Unable to open the file for logout";
    
    json j;   
    j["Admin"]=*_currentAdmin;
    j["created_at"]=_createdat;
    j["las_login"]=_lasttimeLogin;
    
    cout<<"\nBye.Come back soon.👋🏻😃";      
}
bool AdminSession::SessionManager::sign_in()
{
    string name,lastname,pass;
    int id;
    User newuser;

    if (IsThereAanyAadmin()){
        cout<<"Already an Admin exists.";
        return false;
    }
    cout<<"\n Sign in as an Admin:";
    cout<<"name: ";
    cin.ignore();
    getline(cin,name);
    newuser.setname(name);

    cout<<"\nlastname: ";
    cin.ignore();
    getline(cin,lastname);
    newuser.setlastname(lastname);

    cout<<"\nPassword: (enter at least 8character letters and sings included.)";
    cin.ignore();
    getline(cin,pass);
    newuser.setPassword(pass);
    cout<<"Id: ";
    cin>>id;
    cin.ignore();
    newuser.setuserid(id);

   SessionManager::instance()._currentAdmin=new Admin(newuser);
   SessionManager::instance()._adminID=id;
   SessionManager::instance()._lasttimeLogin=time(nullptr);
   SessionManager::instance()._status=Authenticated;

   SessionManager::instance().save_session();
   cout<<"Signed in successfully.";
   return true;
}
bool AdminSession::SessionManager::IsThereAanyAadmin()
{
    fs::path isthere=ConfigPaths::instance().adminpath(nullptr);
    return fs::exists(isthere)&& !fs::is_empty(isthere);
}
AdminSession::SessionManager& AdminSession::SessionManager::instance() {
    static SessionManager _adminmanager;
    return _adminmanager;
}
//adminpanel
void AdminPanel::chooseCsvFile(fs::path path)
{}
void AdminPanel::displayAllMeals(){}
void AdminPanel::displayAllDiningHalls(){}
void AdminPanel::addNewMealIntractive(){}
void AdminPanel::addNewDiningHallIntractive(){}
void AdminPanel::removeMeal(int){}
void AdminPanel::mealAcitvation(int, bool){}
void AdminPanel::removeDiningHall(int){}
void AdminPanel::showMenu(){}
void AdminPanel::action(int){}

//ConfigPaths
ConfigPaths::ConfigPaths()
{
    Config="Configpath";
    Json=Config/"Json";
    Txt=Config/"Txt";
    Csv=Config/"studentsCsvFile.csv";
    j_student=Json/"students";
    j_meals=Json/"meals.json";
    j_dininghalls=Json/"dininghalls.json";
    j_admin=Json/"admin";
    t_log=Txt/"log";
    log_students=t_log/"students_log.txt";
    log_admin=t_log/"admin_logs.txt";
    

}
ConfigPaths &ConfigPaths::instance()
{
    static ConfigPaths instance;
    return instance;
}
fs::path ConfigPaths::j_reservations(Student *stu )
{
    if (stu == nullptr)
        return j_student/stu->getstudentid();
    return j_student /(stu->getstudentid()+"/reservations.json");
}
fs::path ConfigPaths::j_transactions(Student *stu )
{
    if (stu == nullptr)
        return j_student/stu->getstudentid();
    return j_student /(stu->getstudentid()+"/transactions.json");
}
fs::path ConfigPaths::j_shoppingcart(Student *stu )
{
    if (stu == nullptr)
        return j_student/stu->getstudentid();
    return j_student /(stu->getstudentid()+"/shoppingcart.json");
}
fs::path ConfigPaths::adminpath(Admin *admin)
{
    if(admin==nullptr)
       return j_admin;
    return j_admin/(admin->getuserid()+".json");   
}


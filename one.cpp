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
    fs::path path= ConfigPaths::instance().j_reservations(_currentStudent);
    json j;
    if(!fs::exists(path))
       cout<<"File not exist!";
    
    ifstream read (path);
    if(!read.is_open())
       cout<<"\nFailed to open the file";
     
    _currentStudent=new Student(j.at("student").get<Student>());
    _currentStudent->setreserves(j.at("reservation").get<Reservation>());
    _shopping_cart=new Shoppingcart(j.at("shoppingcart").get<Shoppingcart>());
    
    read.close();
    cout<<"\nWelcome "<<_currentStudent->getname()<<"🤩";
}
void StudentSession::SessionManager::save_session()
{
    fs::path session_path = ConfigPaths::instance().j_reservations(_currentStudent);
    json j;
    ofstream file(session_path);
    if (!file.is_open())
        cout<<"\nFailed to open the file";

    j["student"]=*_currentStudent;
    j["reservation"]=_currentStudent->getreserves();
    j["shoppingcart"] = *_shopping_cart;

    file << j.dump(4);
    file.close();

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
    throw runtime_error("Student ID not found!");
}

void StudentSession::SessionManager::logout(){}
//AdminSession
AdminSession::SessionManager::SessionManager()
{
    _currentAdmin=nullptr;
    _adminID=0;
}
void AdminSession::SessionManager::load_session(){}
void AdminSession::SessionManager::save_session(){}
void AdminSession::SessionManager::login(string, string){}
void AdminSession::SessionManager::logout(){}
bool AdminSession::SessionManager::sign_in(){}
bool AdminSession::SessionManager::IsThereAanyAadmin(){}
AdminSession::SessionManager& AdminSession::SessionManager::instance() {
    static SessionManager _adminmanager;
    return _adminmanager;
}
//adminpanel
void AdminPanel::chooseCsvFile(fs::path path){}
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
    base_path="Files";

    d_config=base_path/"config";
    d_sessions=base_path/"sessions";
    d_logs=base_path/"logs";
    d_foodservice=base_path/"foodservices";
    d_student_sessions=d_sessions/"students";
    d_admin_sessions=d_sessions/"admins";

    j_ConfigPaths=d_config/"configpathes.json";
    j_meals=d_foodservice/"meals.json";
    j_dininghalls=d_foodservice/"dininghall_id.json";
    j_foodservice_ids=d_foodservice/"reservations_id.json";
    j_admin_config=d_config/"admin.json";
    
    c_students=d_config/"initialstudentfile/studentsCsvFile.csv";
    t_student_transactions=d_student_sessions/"studenttransactions.txt";
    
    l_admins_log_file=d_logs/"adminLog.log";
    l_students_log_file=d_logs/"studentsLog.log";
    
}
ConfigPaths &ConfigPaths::instance()
{
    static ConfigPaths instance;
    return instance;
}
fs::path ConfigPaths::j_reservations(Student *stu )
{
    if (stu == nullptr)
        return d_student_sessions;
    return d_student_sessions / (stu->getstudentid() + "/reservations.json");
}


#include <iostream>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <sstream>
#include <stdlib.h>
#include <unistd.h>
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
using namespace std;
using json = nlohmann::json;
namespace fs = std::filesystem;

// user
User::User(long long userid, string name, string lastname, string hashedpass)
{
    setuserid(userid);
    setname(name);
    setlastname(lastname);
    sethashedpass(hashedpass);
}
void User::print() const
{
    cout << "\nUser ID:" << User::getuserid() << "\nFull Name:" << User::getname() << " " << getlastname()
         << "\nHashed password: " << gethashedpass();
}

void User::getType()
{
    cout << "User";
}

void User::setPassword(string password)
{
    string hash = BCrypt::generateHash(password);
    sethashedpass(hash);
}
bool User::checkPassword(string password)
{
    return BCrypt::validatePassword(password, gethashedpass());
}

// student
Student::Student(int userid, string name, string lastname, string hashedpass, string studentid, string email, string phone, float balance, bool active)
    : User(userid, name, lastname, hashedpass)
{
    _student_id = studentid;
    _email = email;
    _balance = balance;
    _is_active = active;
    _phone = phone;
}
void Student::print() const
{
    cout << "\n---Student info---";
    User::print();
    cout << "\nPhone: " << getphone() << "\nEmail: " << getemail() << "\nBalance: " << getbalance() << "\tStatus: ";
    if (getactive())
        cout << "Active";
    else
        cout << "Inactive";
}
void Student::reserve_meal(Meal food)
{

    Reservation reserve;
    reserve.setmeal(&food);
    // reserve.setdininghall();
    reserve.setreserveid(rand() % 1000000);
    reserve.setrstatus(Success);
    reserve.setcareatedat(time(nullptr));
}
bool Student::cancel_reservation(Reservation reserve)
{
    char ans;
    if (reserve.getrstatus() == Success)
    {
        cout << "\nAre you sure you want to cancel? Y/N";
        cin >> ans;
        if (ans == 'y' || ans == 'Y')
        {
            reserve.setrstatus(Cancelled);
            _balance += reserve.getmeal().getprice();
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
    _is_active = true;
}
void Student::deavtivated()
{
    _is_active = false;
}
void Student::getType()
{
    _t = student;
}

// admin
Admin::Admin(User user) : User(user) {}

void Admin::print() const
{
    cout << "\n---Admin Info---";
    User::print();
}
void Admin::getType()
{
    _t = admin;
}
// reservation
Reservation::Reservation(int reservatinid, RStatus rstatus, time_t createtime, DiningHall *dininghall, Meal *meal)
{
    setreserveid(reservatinid);
    setrstatus(rstatus);
    setcareatedat(createtime);
    if (dininghall)
        setdininghall(dininghall);
    else
        _dHall = nullptr;
    if (meal)
        setmeal(meal);
    else
        _meal = nullptr;
}
void Reservation::print() const
{
    _meal->print();
    cout << "\nTime:" << getcreatedat();
    cout << "\nReservation ID: " << getreserveid() << "\tReservation status: " << getrstatus()
         << "\nDining Hall: ";
    _dHall->print();
}
bool Reservation::cancel()
{
    setrstatus(Cancelled);
    cout << "Reservation cancelled.";
    return true;
}

// meal
Meal::Meal(string name, MealT mealtype, float price, int mealid, bool isactive, ReserveDay reserveday)
{
    setname(name);
    setmealtype(mealtype);
    setprice(price);
    setmealid(mealid);
    setisactive(isactive);
    setreserveday(reserveday);
}
void Meal::print() const
{
    cout << "\n▶︎ Day: " << getreserveday() << "\tMeal type: " << getmealtype() << "\tMeal name: " << getname() << "\nSide items: ";
    for (const string &item : _side_items)
    {
        cout << item << ",";
    }

    cout << "\nPrice: " << getprice() << "\tMeal ID: " << getmealid();
}

void Meal::update_price(float new_price)
{
    setprice(new_price);
    cout << "Price Updated.";
}
void Meal::add_side_item(string item)
{
    for (const string &sideitems : _side_items)
        if (sideitems == item)
        {
            cout << "You already have it!";
        }

    _side_items.push_back(item);
}

// dininghall

DiningHall::DiningHall(string name, string add, int capacity, int hallid)
{
    setname(name);
    setadd(add);
    setcapacity(capacity);
    sethallid(hallid);
}
void DiningHall::print() const
{
    cout << "\n▶ Dining Hall name: " << getname() << "\tHall_ID: " << gethallid() << "\nCapacity: " << getcapacity() << "\nAddress: " << getadd();
}

// panel
Panel::Panel(Student *student, Shoppingcart *cart)
{
    _student = student;
    _shoppingcart = cart;
}
void Panel::action(int act)
{
    switch (act)
    {
    case 1:
        system("clear");
        showStudentInfo();
        sleep(2);
        cout << "\n\nReturn to menu";
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cin.get();
        showmenu();
        break;
    case 2:
        system("clear");
        addToShoppingCart();
        sleep(2);
        cout << "\n\nReturn to menu";
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cin.get();
        showmenu();
        break;
    case 3:
        int x;
        system("clear");
        _shoppingcart->viewshoppingcartitems(_student);
        sleep(2);
        cout << "\n\n1.Return to menu" << "\t\t\t2.Confirm and pay";
        cin >> x;
        if (x == 2)
        {
            confirmShoppingCart();
            showmenu();
        }
        else
            showmenu();

        break;
    case 4:
        system("clear");
        viewReservations();
        sleep(2);
        cout << "\n\nReturn to menu";
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cin.get();
        showmenu();
        break;
    case 5:
        system("clear");
        checkBalance();
        sleep(1);
        showmenu();
        break;
    case 6:
        system("clear");
        increaseBalance();
        sleep(2);
        cout << "\n\nReturn to menu";
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cin.get();
        showmenu();
        break;
    case 7:
        system("clear");
        viewRecentTransactions();
        sleep(2);
        cout << "\n\nReturn to menu";
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cin.get();
        showmenu();
        break;
    case 8:
        system("clear");
        exit();
        break;
    default:
        system("clear");
        showmenu();
        break;
    }
}
void Panel::showmenu()
{
    system("clear");
    cout << "\n---student Panel 👩🏻‍💼---"
         << "\n1.My info"
         << "\n2.Meal reservation 🍽️"
         << "\n3.shoppingcart🛒"
         << "\n4.My reservations✅"
         << "\n5.My balance"
         << "\n6.Add credit ₊$"
         << "\n7.Transaction history📁"
         << "\n8.exit👋🏻";

    int ans;
    cin >> ans;
    action(ans);
}
void Panel::showStudentInfo()
{
    _student->print();
}
void Panel::checkBalance()
{
    cout << "\nYour Balance: " << _student->getbalance();
}
void Panel::viewReservations()
{
    vector<Reservation> reservations = _student->getreserves();
    cout << "\n---Reservations---";

    if (_student->getreserves().empty())
    {
        cout << "\nNo reservations.";
    }

    for (unsigned long i = 0; i < reservations.size(); ++i)
    {
        reservations[i].print();
    }
}
void Panel::addToShoppingCart()
{
    AdminPanel ad;
    int mealID, hallID;

    cout << "* * * * * menu * * * * *" << endl;
    ad.displayAllMeals();

    cout << "\nAdding to your shopping cart (enter meal id): ";
    cin >> mealID;
    cout << "meal ID = " << mealID << endl;

    system("clear");
    cout << "* * * * *Dinning Hall * * * * *";
    ad.displayAllDiningHalls();
    cout << "Which Hall (ID): ";
    cin >> hallID;

    auto &storage = Storage::instance();
    auto shoppmeal = storage.findMeal(mealID);
    auto shopphall = storage.findDiningHall(hallID);

    DiningHall &halltemp = *shopphall;
    Meal &mealtemp = *shoppmeal;
    Reservation reservation;
    reservation.setmeal(&mealtemp);
    reservation.setdininghall(&halltemp);
    reservation.setreserveid(rand() % 1000000);
    reservation.setrstatus(Not_Paid);
    reservation.setcareatedat(time(nullptr));

    fs::path addcart = ConfigPaths::instance().j_shoppingcart(_student);
    fs::create_directories(addcart.parent_path());
    if (!fs::exists(addcart))
    {
        ofstream tempfile(addcart);
        tempfile << "[]";
        tempfile.close();
    }
    vector<Reservation> temp;
    json jcart;
    if (fs::file_size(addcart) != 0)
    {
        ifstream readcart(addcart);
        readcart >> jcart;
        for (int i = 0; i < jcart.size(); ++i)
            temp.push_back(jcart[i].get<Reservation>());
        readcart.close();
    }
    temp.push_back(reservation);

    ofstream writecart(addcart);
    if (!writecart.is_open())
        cout << "Unable to open the file to write the ShoppingCart items.";
    for (int c = 0; c < temp.size(); ++c)
        jcart.push_back(temp[c]);

    writecart << jcart.dump(4);
    writecart.close();
    cout << "✅ Added to shopping cart successfully!" << endl;
}
void Panel::confirmShoppingCart()
{
    fs::path cartpath = ConfigPaths::instance().j_shoppingcart(_student);
    if (!fs::exists(cartpath))
        cout << "shoppingcart doesn't exists.";
    ifstream readcart(cartpath);
    json j;
    readcart >> j;
    vector<Reservation> tempres;
    float total = 0.00;

    for (int i = 0; i < j.size(); ++i)
        tempres.push_back(j[i].get<Reservation>());

    for (int c = 0; c < tempres.size(); ++c)
        if (tempres[c].getrstatus() == Not_Paid)
            total += tempres[c].getmeal().getprice();

    _shoppingcart->confirm(total, *_student);
    _shoppingcart->addreservation(tempres, *_student);
}
void Panel::removeShoppingCartItem()
{
    bool found;
    fs::path cartpath = ConfigPaths::instance().j_shoppingcart(_student);
    if (!fs::exists(cartpath))
        cout << "shoppingcart doesn't exists.";
    ifstream readcart(cartpath);
    json j;
    readcart >> j;
    vector<Reservation> res;
    int x;
    for (int i = 0; i < j.size(); ++i)
        res.push_back(j[i].get<Reservation>());

    _shoppingcart->viewshoppingcartitems(_student);
    cout << "\nEnter Id to remove: ";
    cin >> x;
    for (int s = 0; s < res.size(); ++s)
        if (res[s].getreserveid() == x)
        {
            res.erase(res.begin() + s);
            found = true;
            break;
        }

    if (!found)
    {
        cout << "Item not found.\n";
        return;
    }
    json jcart = json::array();
    for (int i = 0; i < res.size(); ++i)
    {
        res.push_back(res[i]);
    }

    ofstream write(cartpath);
    if (!write.is_open())
    {
        cout << "Failed to open shoppingcart file for rewriting.\n";
        return;
    }

    write << jcart.dump(4);
    write.close();

    cout << "Item removed successfully.\n";
}
void Panel::increaseBalance()
{
    float amount;
    cout << "Enter the deposit amount: ";
    cin >> amount;
    _student->setbalance(_student->getbalance() + amount);
    cout << "your balance increased succesfully" << "\nBalance:" << _student->getbalance();

    Transaction t{rand() % 1000000,
                  "TRK" + to_string(rand() % 10000000),
                  amount,
                  TransactionE::TransactionType::Transfer,
                  TransactionE::TransactionStatus::Completed,
                  time(nullptr)};

    fs::path transactionpath = ConfigPaths::instance().j_transactions(_student);
    fs::create_directories(transactionpath.parent_path());
    json all_transactions = json::array();
    if (fs::exists(transactionpath))
    {
        ifstream read(transactionpath);
        try
        {
            read >> all_transactions;
        }
        catch (...)
        {
            all_transactions = json::array();
        }
        read.close();
    }
    all_transactions.push_back(t);

    ofstream writetransaction(transactionpath);
    if (!writetransaction.is_open())
        cout << "Unable to open the file for save transaction history.";
    else
        writetransaction << all_transactions.dump(4);
    writetransaction.close();
}

void Panel::viewRecentTransactions()
{
    fs::path viewtran = ConfigPaths::instance().j_transactions(_student);
    fs::create_directories(viewtran.parent_path());
    if (!fs::exists(viewtran))
    {
        cout << "Nothing to show.";
        return;
    }
    ifstream read(viewtran);
    if (!read.is_open())
    {
        cout << "Unable to open file to read transactions.";
        return;
    }
    json all_transactions;
    read>>all_transactions;
    
    cout << "\nTransaction History:\n";
    for (int i = 0; i < all_transactions.size(); ++i)
    {
        Transaction t = all_transactions[i].get<Transaction>();
        cout << "ID: " << t.gettranid() << "\n";
        cout << "TrackـCode: " << t.gettarckcode() << "\n";
        cout << "Amount: " << t.getamount() << "\n";
        cout << "Type: " << static_cast<int>(t.gettype()) << "\n";
        cout << "Status: " << static_cast<int>(t.getstatus()) << "\n";
        time_t created = t.getcreatedat();
        cout << "Created At: " << ctime(&created);

        cout << "--------------------\n";
    }
}

void Panel::cancelReservation(int id)
{
    vector<Reservation> reserves = _student->getreserves();
    for (unsigned long i = 0; i < reserves.size(); ++i)
    {
        if (reserves[i].getreserveid() == id)
        {
            if (_student->cancel_reservation(reserves[i]))
            {
                cout << "Reservation cancelled successfully.";
            }
            else
            {
                cout << "Failed to cancel reservation.";
            }
            return;
        }
    }
    cout << "Reservation not found.";
}
void Panel::exit()
{
    StudentSession::SessionManager::instance().logout();
}

// storage
Storage::Storage() : _mealIDcounter(0), _dininghallIDcounter(0) {}

Storage &Storage::instance()
{
    static Storage s;
    return s;
}

void Storage::addmeal(Meal *meal)
{

    fs::path addmeal = ConfigPaths::instance().getmeal();

    allmeals.clear();
    if (fs::exists(addmeal))
    {
        ifstream readimgmood(addmeal);
        if (!readimgmood.is_open())
        {
            cout << "Unable to open the file for reading previous meals";
            return;
        }
        json pmeals = json::array();
        readimgmood >> pmeals;
        readimgmood.close();

        for (int j = 0; j < pmeals.size(); ++j)
        {
            Meal temp;
            pmeals[j].get_to(temp);
            allmeals.push_back(temp);
        }
    }
    allmeals.push_back(*meal);
    fs::create_directories(addmeal.parent_path());

    json jmeal = json::array();
    for (int i = 0; i < allmeals.size(); ++i)
    {
        jmeal.push_back(allmeals[i]);
    }

    ofstream writemeal(addmeal);
    if (!writemeal.is_open())
    {
        cout << "Unable to open file to add new meal!" << endl;
    }
    else
    {
        writemeal << jmeal.dump(4);
        writemeal.close();
        cout << "Meal added successfully" << endl;
    }
}
void Storage::adddininghall(DiningHall *dininghall)
{
    fs::path addhall = ConfigPaths::instance().gethall();

    alldininghalls.clear();
    if (fs::exists(addhall))
    {
        ifstream readinghall(addhall);
        if (!readinghall.is_open())
            cout << "Unable to open the file for reading Hall info";
        json rjhall = json::array();

        readinghall >> rjhall;
        readinghall.close();

        for (int j = 0; j < rjhall.size(); ++j)
        {
            DiningHall temp;
            rjhall[j].get_to(temp);
            alldininghalls.push_back(temp);
        }
    }
    alldininghalls.push_back(*dininghall);
    fs::create_directories(addhall.parent_path());

    json jhall = json::array();
    for (int i = 0; i < alldininghalls.size(); ++i)
    {
        jhall.push_back(alldininghalls[i]);
    }

    ofstream writehall(addhall);
    if (!writehall.is_open())
    {
        cout << "Unable to open file to add new hall! ";
    }
    else
    {

        writehall << jhall.dump(4);
        writehall.close();
        cout << "DiningHall added successfully ✨";
    }
}
void Storage::removemeal(int id)
{
    fs::path mealpath = ConfigPaths::instance().getmeal();

    json rjmeal = json::array();
    ifstream reading(mealpath);
    reading >> rjmeal;
    reading.close();

    for (int j = 0; j < rjmeal.size(); ++j)
    {
        Meal temp;
        rjmeal[j].get_to(temp);
        allmeals.push_back(temp);
    }

    bool found = false;
    for (unsigned long i = 0; i < allmeals.size(); i++)
    {
        if (allmeals[i].getmealid() == id)
        {
            allmeals.erase(allmeals.begin() + i);
            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "Meal not found.\n";
        return;
    }
    json jmeals = json::array();
    for (int i = 0; i < allmeals.size(); ++i)
    {
        jmeals.push_back(allmeals[i]);
    }

    ofstream write(mealpath);
    if (!write.is_open())
    {
        cout << "Failed to open meal file for rewriting.\n";
        return;
    }

    write << jmeals.dump(4);
    write.close();

    cout << "Meal removed successfully.\n";
}
void Storage::removedininghall(int id)
{
    fs::path hallpath = ConfigPaths::instance().gethall();

    json rjhall = json::array();
    ifstream reading(hallpath);
    reading >> rjhall;
    reading.close();

    for (int j = 0; j < rjhall.size(); ++j)
    {
        DiningHall temp;
        rjhall[j].get_to(temp);
        alldininghalls.push_back(temp);
    }

    bool found = false;
    for (unsigned long i = 0; i < alldininghalls.size(); i++)
    {
        if (alldininghalls[i].gethallid() == id)
        {
            alldininghalls.erase(alldininghalls.begin() + i);
            found = true;
            break;
        }
    }

    if (!found)
    {
        cout << "Dining hall not found.\n";
        return;
    }

    json jhalls = json::array();
    for (int i = 0; i < alldininghalls.size(); ++i)
    {
        jhalls.push_back(alldininghalls[i]);
    }

    ofstream write(hallpath);
    if (!write.is_open())
    {
        cout << "Failed to open dining hall file for rewriting.\n";
        return;
    }

    write << jhalls.dump(4);
    write.close();

    cout << "Dining hall removed successfully.\n";
}
void Storage::mealactivation(int id, bool active)
{
    for (unsigned long i = 0; i < allmeals.size(); ++i)
    {
        if (allmeals[i].getmealid() == id)
        {
            allmeals[i].setisactive(active);
            cout << "Meal is activated successfully.";
            return;
        }
    }
    cout << "Meal id: " << id << " not found!";
}
std::vector<Meal>::iterator Storage::findMeal(int mealid)
{
    fs::path mealpath = ConfigPaths::instance().getmeal();
    ifstream readmeals(mealpath);
    if (!readmeals.is_open())
        cout << "cant open the file for reading meals !";

    json j;
    readmeals >> j;
    allmeals.clear();
    for (int i = 0; i < j.size(); ++i)
    {
        allmeals.push_back(j[i]);
    }

    for (int m = 0; m < allmeals.size(); ++m)
    {
        if (mealid == allmeals[m].getmealid())
            return (allmeals.begin() + m);
    }
    return allmeals.end();
}
vector<DiningHall>::iterator Storage::findDiningHall(int hallid)
{
    fs::path dhallpath = ConfigPaths::instance().gethall();
    ifstream readhalls(dhallpath);
    if (!readhalls.is_open())
        cout << "cant open the file for reading halls !";

    json j;
    readhalls >> j;
    alldininghalls.clear();
    for (int i = 0; i < j.size(); ++i)
    {
        alldininghalls.push_back(j[i]);
    }
    for (unsigned long h = 0; h < alldininghalls.size(); ++h)
    {
        if (alldininghalls[h].gethallid() == hallid)
        {
            alldininghalls[h].setcapacity(alldininghalls[h].getcapacity() - 1);
            return alldininghalls.begin() + h;
        }
    }
    return alldininghalls.end();
}

// shoppintcart
Transaction Shoppingcart::confirm(float total, Student &student)
{
    if (total <= student.getbalance())
        student.setbalance(student.getbalance() - total);
    else
        __throw_runtime_error("Not enough balance!\nplease add credit to your account first.");
    Transaction t(
        rand() % 1000000,
        "TRK" + to_string(rand() % 10000000),
        total,
        TransactionE::TransactionType::Payment,
        TransactionE::TransactionStatus::Completed,
        time(nullptr));
    fs::path transactionpath = ConfigPaths::instance().j_transactions(&student);
    fs::create_directories(transactionpath.parent_path());
    json jtransaction = json::array();
    if (fs::exists(transactionpath))
    {
        ifstream read(transactionpath);
        try
        {
            read >> jtransaction;
        }
        catch (...)
        {
            jtransaction = json::array();
        }
        read.close();
    }
    jtransaction.push_back(t);

    ofstream writetransaction(transactionpath);
    if (!writetransaction.is_open())
        cout << "Unable to open the file for save transaction history.";
    else
        writetransaction << jtransaction.dump(4);
    writetransaction.close();
    clear();
    fs::path cartpath = ConfigPaths::instance().j_shoppingcart(&student);
    fs::create_directories(cartpath.parent_path());
    if (fs::exists(cartpath))
        fs::remove(cartpath);

    return t;
}
void Shoppingcart::addreservation(vector<Reservation> reservation, Student &student)
{
    fs::path addreserves = ConfigPaths::instance().j_reservations(&student);
    if(fs::exists(addreserves))
    {
        ifstream readreserves (addreserves);
        if (!readreserves.is_open())
            cout << "Unable to open the file to read past reservations.";

        json j;
        Reservation rs;
        readreserves>>j;
        for(int d=0;d<j.size();++d){
            rs=j[d].get<Reservation>();
            _reservations.push_back(rs);
        }  
    }

    for (int r = 0; r < reservation.size(); ++r)
    {
        reservation[r].setrstatus(Success);
        _reservations.push_back(reservation[r]);
    }
    fs::create_directories(addreserves.parent_path());
    ofstream writecart(addreserves);
    if (!writecart.is_open())
        cout << "Unable to open the file to write the ShoppingCart items.";

    json jreserves = json::array();
    for (int i = 0; i < _reservations.size(); ++i)
        jreserves.push_back(_reservations[i]);

    writecart << jreserves.dump(4);
    writecart.close();
    cout << "Shoppingcart confirmed.✅";
}
void Shoppingcart::removereservation(int ID, Student &student)
{
    for (unsigned long i = 0; i < _reservations.size(); i++)
        if (_reservations[i].getreserveid() == ID)
        {
            _reservations.erase(_reservations.begin() + i);
            break;
        }
    fs::path removecart = ConfigPaths::instance().j_shoppingcart(&student);
    fs::create_directories(removecart.parent_path());
    ofstream writecart(removecart);
    if (!writecart.is_open())
        cout << "Unable to open the file to write the ShoppingCart items.";

    json jcart = json::array();
    for (int i = 0; i < _reservations.size(); ++i)
        jcart.push_back(_reservations[i]);

    writecart << jcart.dump(4);
    writecart.close();
}
void Shoppingcart::viewshoppingcartitems(Student *stu)
{
    fs::path cartpath = ConfigPaths::instance().j_shoppingcart(stu);
    if (!fs::exists(cartpath))
    {
        cout << "Shoppingcart doesn't exists.";
        return;
    }
    ifstream readcart(cartpath);
    json j;
    readcart >> j;
    vector<Reservation> tempres;

    for (int c = 0; c < j.size(); ++c)
        tempres.push_back(j[c].get<Reservation>());

    cout << "\n---Shoppingcart 🛒---";
    for (unsigned long i = 0; i < tempres.size(); i++)
    {
        tempres[i].print();
    }
}
void Shoppingcart::clear()
{
    _reservations.clear();
}
// Trnsaction
Transaction::Transaction(int tid, string trackcode, float amount, TransactionE::TransactionType type, TransactionE::TransactionStatus status, time_t careatedat)
{
    settranid(tid);
    settrackcode(trackcode);
    setamout(amount);
    settrantype(type);
    settranstatus(status);
    setcreatedat(careatedat);
}

// Studentsession
StudentSession::SessionManager::SessionManager()
{
    _currentStudent = nullptr;
    _shopping_cart = nullptr;
    _studentID = 0;
}

StudentSession::SessionManager &StudentSession::SessionManager::instance()
{
    static SessionManager _studentmanager;
    return _studentmanager;
}
void StudentSession::SessionManager::load_session()
{
    fs::path load_student = ConfigPaths::instance().j_reservations(nullptr) / to_string(_studentID) / (to_string(_studentID) + ".json");
    json j;
    if (!fs::exists(load_student))
        cout << "File not exist!";
    ifstream readstu(load_student);
    if (!readstu.is_open())
        cout << "\nFailed to open the file";

    readstu >> j;
    _currentStudent = new Student(j.at("student").get<Student>());
    readstu.close();

    fs::path load_reservations = ConfigPaths::instance().j_reservations(_currentStudent);
    json ja;
    if (fs::exists(load_reservations))
    {
        ifstream readreserves(load_reservations);
        if (!readreserves.is_open())
            cout << "\nFailed to open the file";

        readreserves >> ja;
        _currentStudent->setreserves(ja.get<vector<Reservation>>());
        cout << "after first reservation" << endl;
        readreserves.close();
    }

    fs::path load_cart = ConfigPaths::instance().j_shoppingcart(_currentStudent);
    fs::create_directories(load_cart.parent_path());
    json jb;
    if (!fs::exists(load_cart))
    {
        _shopping_cart = new Shoppingcart();
        return;
    }

    ifstream readcart(load_cart);
    if (!readcart.is_open())
    {
        cout << "\nFailed to open the file";
        _shopping_cart = new Shoppingcart();
        return;
    }

    if (readcart.peek() == ifstream::traits_type::eof())
    {
        jb = json::object();
    }
    else
    {
        jb = json::parse(readcart, nullptr, false);
    }
    readcart.close();
    if (jb.is_null() || jb.find("shoppingcart") == jb.end() || jb["shoppingcart"].is_null())
    {
        _shopping_cart = new Shoppingcart();
    }
    else
    {
        _shopping_cart = new Shoppingcart(jb["shoppingcart"].get<Shoppingcart>());
    }

    cout << "\n✅Welcome " << _currentStudent->getname() << "🤩";
}
void StudentSession::SessionManager::save_session()
{
    fs::path write_student = ConfigPaths::instance().j_reservations(nullptr) / to_string(_studentID) / (to_string(_studentID) + ".json");
    fs::create_directories(write_student.parent_path());
    json j;
    ofstream writestu(write_student);
    if (!writestu.is_open())
        cout << "\nFailed to open the file";

    j["student"] = *_currentStudent;
    writestu << j.dump(4);
    writestu.close();

    fs::path write_reservations = ConfigPaths::instance().j_reservations(_currentStudent);
    fs::create_directories(write_reservations.parent_path());
    json ja;
    ofstream writereserves(write_reservations);
    if (!writereserves.is_open())
        cout << "\nFailed to open the file";

    ja["reservation"] = _currentStudent->getreserves();
    writereserves << ja.dump(4);
    writereserves.close();

    fs::path write_cart = ConfigPaths::instance().j_shoppingcart(_currentStudent);
    fs::create_directories(write_cart.parent_path());
    json jb;
    ofstream writecart(write_cart);
    if (!writecart.is_open())
        cout << "\nFailed to open the file";

    if (_shopping_cart != nullptr)
    {
        jb["shoppingcart"] = *_shopping_cart;
    }
    else
    {
        jb["shoppingcart"] = json::array();
    }
    writecart << jb.dump(4);

    writecart.close();
}
void StudentSession::SessionManager::login(string studentid, string pass)
{
    fs::path loginpath = ConfigPaths::instance().j_reservations(nullptr) / studentid / (studentid + ".json");
    _studentID = stoll(studentid);

    if (fs::exists(loginpath))
    {
        load_session();
        if (_currentStudent->checkPassword(pass))
            return;
        else
        {
            throw runtime_error("Incorrect password!");
        }
    }
    fs::create_directories(loginpath.parent_path());
    fs::path csvfile = ConfigPaths::instance().getc_student();
    ifstream file(csvfile);
    if (!file.is_open())
        throw runtime_error("Failed to open the CSV file.");

    string line;
    while (getline(file, line))
    {
        istringstream ss(line);
        string stuid, name, lastname, hashedpass, email, phone, userid;

        getline(ss, userid, ',');
        getline(ss, stuid, ',');
        getline(ss, name, ',');
        getline(ss, lastname, ',');
        getline(ss, hashedpass, ',');
        getline(ss, email, ',');
        getline(ss, phone, ',');

        if (stuid == studentid)
        {
            _currentStudent = new Student(stoll(userid), name, lastname, hashedpass, stuid, email, phone, 0.00, true);
            _currentStudent->setPassword(pass);
            _shopping_cart = new Shoppingcart();
            _studentID = stoll(studentid);
            save_session();
            cout << "\n✅Welcome " << _currentStudent->getname() << "🤩";
            return;
        }
    }
    throw runtime_error("Student ID not found!");
}
void StudentSession::SessionManager::logout()
{
    fs::path logout_student = ConfigPaths::instance().j_reservations(nullptr) / to_string(_studentID) / (to_string(_studentID) + ".json");
    json j;

    if (fs::exists(logout_student))
        fs::remove(logout_student);
    ofstream upstu(logout_student);
    if (!upstu.is_open())
        cout << "\nUnable to open the file for logging out.";
    j["student"] = *_currentStudent;
    upstu << j.dump(4);
    upstu.close();

    cout << "\nBye.Come back soon.👋🏻😃";
    exit(0);
}
// AdminSession
AdminSession::SessionManager::SessionManager(Admin *currentadmin, int adminid)
{
    _currentAdmin = currentadmin;
    _adminID = adminid;
}
void AdminSession::SessionManager::load_session()
{
    fs::path adminload = ConfigPaths::instance().adminpath(_currentAdmin);
    fs::create_directories(adminload.parent_path());

    ifstream load(adminload);
    if (!load.is_open())
        return;

    json j;
    load >> j;
    load.close();

    _currentAdmin = new Admin(j["admin"]);
    _adminID = j["admin_ID"];
    _createdat = j["created_at"];
    _lasttimeLogin = j["last_login"];
    _status = j["status"];

    cout << "Welcome" << _currentAdmin->getname() << "(admin 👩🏻‍💻)";
}
void AdminSession::SessionManager::save_session()
{
    if (_currentAdmin == nullptr)
    {
        cout << "No admin to save.";
        return;
    }
    json j;
    j["admin"] = *getcurrentAdmin();
    j["admin_ID"] = getadminid();
    j["created_at"] = getcraetedat();
    j["last_login"] = getlasttimelogin();
    j["satats"] = getstatus();

    fs::path saveadmin = ConfigPaths::instance().adminpath(_currentAdmin);
    fs::create_directories(saveadmin.parent_path());

    ofstream file(saveadmin);
    if (!file.is_open())
    {
        cout << "Unable to open file.";
        return;
    }
    file << j.dump(4);
    file.close();
}
void AdminSession::SessionManager::login(string userid, string pass)
{
    fs::path loginadmin = ConfigPaths::instance().adminpath(nullptr) / (userid + ".json");

    ifstream login(loginadmin);
    if (!login.is_open())
    {
        cout << "Failed to open Admin file\n";
        return;
    }

    if (login.peek() == ifstream::traits_type::eof())
    {
        cout << "Admin file is empty!\n";
        login.close();
        return;
    }

    json j;
    login >> j;
    login.close();

    User temp;
    j["admin"].get_to(temp);

    if (!temp.checkPassword(pass))
    {
        throw runtime_error("Incorrect password!");
    }

    _adminID = temp.getuserid();
    _currentAdmin = new Admin(temp);
    _createdat = j.value("created_at", time(0));
    _lasttimeLogin = time(0);
    _status = Authenticated;

    save_session();
    cout << "✅ Welcome " << _currentAdmin->getname() << " (admin 👩🏻‍💻)" << endl;
}
void AdminSession::SessionManager::logout()
{
    if (_currentAdmin == nullptr)
    {
        cout << "Error: Admin is null, cannot logout." << endl;
        return;
    }
    fs::path outadmin = ConfigPaths::instance().adminpath(_currentAdmin);
    if (!fs::exists(outadmin))
    {
        cout << "Admin file doesn't exist.\n";
        return;
    }

    json j;
    j["admin"] = *getcurrentAdmin();
    j["admin_ID"] = getadminid();
    j["las_login"] = getlasttimelogin();
    j["created_at"] = getcraetedat();
    j["status"] = _status;

    ofstream upadmin(outadmin);
    if (!upadmin.is_open())
    {
        cout << "Unable to open the file for logout\n";
        return;
    }

    upadmin << j;
    upadmin.close();

    cout << "\nBye.👋 Come back soon.";
}
bool AdminSession::SessionManager::sign_in()
{
    string name, lastname, pass;
    long long id;
    User newuser;

    if (IsThereAanyAadmin())
    {
        cout << "Already an Admin exists.";
        return false;
    }
    cin.ignore();
    cout << "\n.... Sign in as an Admin .....";
    cout << "\nname: ";
    getline(cin, name);
    newuser.setname(name);

    cout << "lastname: ";
    getline(cin, lastname);
    newuser.setlastname(lastname);

    cout << "Password: (enter at least 8character letters and sings included.)";
    getline(cin, pass);
    newuser.setPassword(pass);

    cout << "Id: ";
    cin >> id;
    cout << "id. " << id;
    newuser.setuserid(id);

    AdminSession::SessionManager::instance()._currentAdmin = new Admin(newuser);
    AdminSession::SessionManager::instance()._adminID = id;
    AdminSession::SessionManager::instance()._lasttimeLogin = time(0);
    AdminSession::SessionManager::instance()._createdat = time(0);
    AdminSession::SessionManager::instance()._status = Authenticated;

    AdminSession::SessionManager::instance().save_session();
    cout << "\nSigned in successfully.";
    return true;
}
bool AdminSession::SessionManager::IsThereAanyAadmin()
{
    fs::path isthere = ConfigPaths::instance().adminpath(nullptr);
    return (fs::exists(isthere) && !fs::is_empty(isthere));
}
AdminSession::SessionManager &AdminSession::SessionManager::instance()
{
    static SessionManager _adminmanager;
    return _adminmanager;
}
// adminpanel
void AdminPanel::chooseCsvFile()
{
   cout<<"\nCsv file is there: "
   <<ConfigPaths::instance().getc_student();
}
void AdminPanel::displayAllMeals()
{
    vector<Meal> dismeal;
    json jmeal = json::array();
    fs::path dmeal = ConfigPaths::instance().getmeal();
    fs::create_directories(dmeal.parent_path());

    ifstream readmeal(dmeal);
    if (!readmeal.is_open())
        cout << "\nUnable to open file to dispaly meals!";
    else
        readmeal >> jmeal;
    readmeal.close();
    for (int i = 0; i < jmeal.size(); ++i)
        dismeal.push_back(jmeal[i]);

    for (int i = 0; i < dismeal.size(); ++i)
    {
        dismeal[i].print();
        cout << "\n-----------------------------\n";
    }
}
void AdminPanel::displayAllDiningHalls()
{
    vector<DiningHall> dishall;
    fs::path dhall = ConfigPaths::instance().gethall();
    fs::create_directories(dhall.parent_path());

    json jhall = json::array();
    ifstream readhall(dhall);
    if (!readhall.is_open())
        cout << "Unable to open the file to display Dininghalls!";
    else
        readhall >> jhall;
    readhall.close();
    for (int i = 0; i < jhall.size(); ++i)
        dishall.push_back(jhall[i]);
    for (int i = 0; i < dishall.size(); ++i)
    {
        dishall[i].print();
        cout << "\n--------------------------------\n";
    }
}
void AdminPanel::addNewMealIntractive()
{
    string name;
    int id;
    float price;
    vector<string> sitem;
    int ans;
    char ch;
    string tempans, *vec;
    Meal *meal = new Meal();

    cout << "\nEnter the day of the week: ";
    cin.ignore();
    getline(cin, tempans);
    if (tempans == "Saturday" || tempans == "saturday")
        meal->setreserveday(Saturday);
    if (tempans == "Sunday" || tempans == "sunday")
        meal->setreserveday(Sunday);
    if (tempans == "Monday" || tempans == "monday")
        meal->setreserveday(Monday);
    if (tempans == "Tuesday" || tempans == "tuesday")
        meal->setreserveday(Tuesday);
    if (tempans == "Wednesday" || tempans == "wednesday")
        meal->setreserveday(Wednesday);

    cout << "\nMeal type: ";
    getline(cin, tempans);
    if (tempans == "Breakfast" || tempans == "breakfast")
        meal->setmealtype(Breakfast);
    if (tempans == "Lunch" || tempans == "lunch")
        meal->setmealtype(Lunch);
    if (tempans == "Dinner" || tempans == "dinner")
        meal->setmealtype(Dinner);
    cout << "\nEnter name: ";
    getline(cin, name);
    meal->setname(name);
    cout << "\nside items: ";
    string side_item;
    getline(cin, side_item);
    sitem.push_back(side_item);
    meal->setsideitems(sitem);
    cout << "\nPrice: ";
    cin >> price;
    meal->setprice(price);
    cout << "\nEnter meal ID:";
    cin >> id;
    meal->setmealid(id);
    cout << "\nIs active? y/n ";
    cin >> ch;
    if (ch == 'y' || ch == 'Y')
    {
        meal->setisactive(true);
    }
    else if (ch == 'n' || ch == 'N')
    {
        meal->setisactive(false);
    }

    Storage::instance().addmeal(meal);
}
void AdminPanel::addNewDiningHallIntractive()
{
    string name, add;
    int id, capacity;
    DiningHall *dhall = new DiningHall();

    cout << "\nEnter name: ";
    cin.ignore();
    getline(cin, name);
    dhall->setname(name);
    cout << "\nAddress: ";
    getline(cin, add);
    dhall->setadd(add);
    cout << "\nEnter hall ID: ";
    cin >> id;
    dhall->sethallid(id);
    cout << "\nCapacity: ";
    cin >> capacity;
    dhall->setcapacity(capacity);

    Storage::instance().adddininghall(dhall);
}
void AdminPanel::removeMeal(int id)
{
    Storage::instance().removemeal(id);
}
void AdminPanel::mealAcitvation(int id, bool status)
{
    Meal temp;
    json jmeal;
    fs::path fmeal = ConfigPaths::instance().getmeal();
    fs::create_directories(fmeal.parent_path());

    ifstream readmeaal(fmeal);
    if (!readmeaal.is_open())
        cout << "\nUnable to open file to read meals info!";
    else
        readmeaal >> jmeal;
    readmeaal.close();
    for (int i = 0; i < jmeal.size(); ++i)
    {
        temp = jmeal[i].get<Meal>();
        if (temp.getmealid() == id)
        {
            temp.setisactive(status);
            jmeal[i] = temp;
            break;
        }
    }
    ofstream writemeal(fmeal);
    if (!writemeal.is_open())
        cout << "\nUnable to open file to write meal info!";
    else
        writemeal << jmeal.dump(4);
    writemeal.close();
    cout << "\nMeal status is changed.";
}
void AdminPanel::removeDiningHall(int id)
{
    Storage::instance().removedininghall(id);
}
void AdminPanel::showMenu()
{
    system("clear");
    cout << "\n---Admin panel 👩🏻‍💻---\n"
         << "\n1.Csv file 📄"
         << "\n2.Meal list"
         << "\n3.Dininghall list"
         << "\n4.Add meal"
         << "\n5.Add hall"
         << "\n6.remove meal"
         << "\n7.remove hall"
         << "\n8.exit" << endl;
}
void AdminPanel::action(int ans)
{
    fs::path temp;
    switch (ans)
    {
    case 1:
        system("clear");
        chooseCsvFile();
        sleep(2);
        cout << "\n\nReturn to menu";
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cin.get();
        showMenu();
        break;
    case 2:
        system("clear");
        displayAllMeals();
        sleep(2);
        cout << "\n\nReturn to menu";
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cin.get();
        showMenu();
        break;
    case 3:
        system("clear");
        displayAllDiningHalls();
        sleep(2);
        cout << "\n\nReturn to menu";
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cin.get();
        showMenu();
        break;
    case 4:
        system("clear");
        addNewMealIntractive();
        sleep(2);
        cout << "\n\nReturn to menu";
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cin.get();
        showMenu();
        break;
    case 5:
        system("clear");
        addNewDiningHallIntractive();
        sleep(2);
        cout << "\n\nReturn to menu";
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cin.get();
        showMenu();
        break;
    case 6:
        system("clear");
        int idm;
        cout << "\nEnter meal ID: ";
        cin >> idm;
        removeMeal(idm);
        sleep(2);
        cout << "\n\nReturn to menu";
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cin.get();
        showMenu();
        break;
    case 7:
        system("clear");
        int idh;
        cout << "\nEnter hall ID: ";
        cin >> idh;
        removeDiningHall(idh);
        sleep(2);
        cout << "\n\nReturn to menu";
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        cin.get();
        showMenu();
        break;
    case 8:
        system("clear");
        cout << "\nBye.Come back soon.👋🏻😃";
        exit(0);
        break;
    default:
        system("clear");
        break;
    }
}

// ConfigPaths
ConfigPaths::ConfigPaths()
{
    Config = "Configpath";
    Json = Config / "Json";
    Txt = Config / "Txt";
    Csv = Config / "Csv" / "studentsCsvFile-1.csv";
    j_student = Json / "students";
    j_meals = Json / "meals.json";
    j_dininghalls = Json / "dininghalls.json";
    j_admin = Json / "admin";
    t_log = Txt / "log";
    log_students = t_log / "students_log.txt";
    log_admin = t_log / "admin_logs.txt";
}
ConfigPaths &ConfigPaths::instance()
{
    static ConfigPaths instance;
    return instance;
}
fs::path ConfigPaths::j_reservations(Student *stu)
{
    if (stu == nullptr)
        return j_student;
    return j_student / (stu->getstudentid() + "/reservations.json");
}
fs::path ConfigPaths::j_transactions(Student *stu)
{
    if (stu == nullptr)
        return j_student;
    return j_student / (stu->getstudentid() + "/transactions.json");
}
fs::path ConfigPaths::j_shoppingcart(Student *stu)
{
    if (stu == nullptr)
        return j_student;
    return j_student / (stu->getstudentid() + "/shoppingcart.json");
}
fs::path ConfigPaths::adminpath(Admin *admin)
{
    if (admin == nullptr)
        return j_admin;
    return j_admin / (to_string(admin->getuserid()) + ".json");
}

int main()
{
    int mode;
    string id, pass;
    int ans;
    cout << ".... Entrance .... " << "\n1.Student   2.Admin\n";
    cin >> mode;
    system("clear");

    while (true)
    {
        switch (mode)
        {
        case 1:
        {
            int choice;
            cin.ignore();

            cout << "Student ID: ";
            getline(cin, id);
            cout << "Password: ";
            getline(cin, pass);
            StudentSession::SessionManager::instance().login(id, pass);
            Panel pslogin(StudentSession::SessionManager::instance().getcurrentstudent(), StudentSession::SessionManager::instance().getshoppingcart());
            pslogin.showmenu();
            break;
        }

        case 2:
        {
            cout << "\n1.Login   2.Sign in\n";
            int choice;
            cin >> choice;
            system("clear");
            cin.ignore();
            if (choice == 2)
            {
                if (!AdminSession::SessionManager::instance().IsThereAanyAadmin())
                {
                    AdminSession::SessionManager::instance().sign_in();
                    while (true)
                    {
                        system("clear");
                        AdminPanel pad;
                        pad.showMenu();
                        cin >> ans;
                        pad.action(ans);
                        system("clear");
                    }
                }
                else
                    cout << "\nAn admin already exist ! ";
                sleep(1);
                system("clear");
            }
            else if (choice == 1)
            {
                if (AdminSession::SessionManager::instance().IsThereAanyAadmin())
                {
                    cout << "Admin ID: ";
                    getline(cin, id);
                    cout << "Password: ";
                    getline(cin, pass);
                }

                AdminSession::SessionManager::instance().login(id, pass);
                sleep(2);
                system("clear");
                while (true)
                {
                    system("clear");
                    AdminPanel pad;
                    pad.showMenu();
                    cin >> ans;
                    pad.action(ans);
                    system("clear");
                }
            }

            break;
        }

        default:
            cout << "\nWrong choice! try again...";
            sleep(2);
            system("clear");
            break;
        }
    }
}

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <stdexcept>
#include <limits>
#include <filesystem>
#include "json.hpp"
using json = nlohmann::json;
// ----------------------------- Date ---------------------------------

struct Date
{
    int year{};
    int month{};
    int day{};

    Date() = default;
    Date(int y, int m, int d) : year(y), month(m), day(d) {}

    static Date fromString(const std::string &s)
    {
        // Format: YYYY-MM-DD
        if (s.size() != 10 || s[4] != '-' || s[7] != '-')
        {
            throw std::runtime_error("Invalid date format (use YYYY-MM-DD).");
        }
        int y = std::stoi(s.substr(0, 4));
        int m = std::stoi(s.substr(5, 2));
        int d = std::stoi(s.substr(8, 2));
        return Date(y, m, d);
    }

    std::string toString() const
    {
        std::ostringstream oss;
        oss << std::setw(4) << std::setfill('0') << year << "-"
            << std::setw(2) << std::setfill('0') << month << "-"
            << std::setw(2) << std::setfill('0') << day;
        return oss.str();
    }

    bool operator==(const Date &other) const
    {
        return year == other.year && month == other.month && day == other.day;
    }

    bool operator<(const Date &other) const
    {
        if (year != other.year)
            return year < other.year;
        if (month != other.month)
            return month < other.month;
        return day < other.day;
    }

    bool operator>(const Date &other) const
    {
        return other < *this;
    }

    bool operator<=(const Date &other) const
    {
        return !(*this > other);
    }

    bool operator>=(const Date &other) const
    {
        return !(*this < other);
    }

    long toJulianDay() const
    {
        // Convert Gregorian date to Julian day number
        int a = (14 - month) / 12;
        int y = year + 4800 - a;
        int m = month + 12 * a - 3;
        long jdn = day + (153 * m + 2) / 5 + 365L * y + y / 4 - y / 100 + y / 400 - 32045;
        return jdn;
    }

    static long daysBetween(const Date &start, const Date &end)
    {
        return end.toJulianDay() - start.toJulianDay();
    }
};

// JSON conversion for Date: store as simple string "YYYY-MM-DD"
inline void to_json(json &j, const Date &d)
{
    j = d.toString();
}

inline void from_json(const json &j, Date &d)
{
    d = Date::fromString(j.get<std::string>());
}

// ------------------------- ReservationStatus ------------------------

enum class ReservationStatus
{
    Active,
    Cancelled,
    Completed
};

inline std::string toString(ReservationStatus status)
{
    switch (status)
    {
    case ReservationStatus::Active:
        return "Active";
    case ReservationStatus::Cancelled:
        return "Cancelled";
    case ReservationStatus::Completed:
        return "Completed";
    default:
        return "Active";
    }
}

inline ReservationStatus reservationStatusFromString(const std::string &s)
{
    if (s == "Active")
        return ReservationStatus::Active;
    if (s == "Cancelled")
        return ReservationStatus::Cancelled;
    if (s == "Completed")
        return ReservationStatus::Completed;
    return ReservationStatus::Active;
}

// ----------------------------- Customer -----------------------------

class Customer
{
private:
    std::string id;
    std::string name;
    std::string email;
    std::string phone;
    std::string address;

public:
    Customer() = default;

    Customer(std::string id,
             std::string name,
             std::string email,
             std::string phone,
             std::string address)
        : id(std::move(id)),
          name(std::move(name)),
          email(std::move(email)),
          phone(std::move(phone)),
          address(std::move(address))
    {
    }

    const std::string &getId() const { return id; }
    const std::string &getName() const { return name; }
    const std::string &getEmail() const { return email; }
    const std::string &getPhone() const { return phone; }
    const std::string &getAddress() const { return address; }

    void setName(const std::string &n) { name = n; }
    void setEmail(const std::string &e) { email = e; }
    void setPhone(const std::string &p) { phone = p; }
    void setAddress(const std::string &a) { address = a; }

    void display() const
    {
        std::cout << "Customer ID: " << id << "\n"
                  << "Name      : " << name << "\n"
                  << "Email     : " << email << "\n"
                  << "Phone     : " << phone << "\n"
                  << "Address   : " << address << "\n";
    }

    friend void to_json(json &j, const Customer &c);
    friend void from_json(const json &j, Customer &c);
};

inline void to_json(json &j, const Customer &c)
{
    j = json{
        {"id", c.id},
        {"name", c.name},
        {"email", c.email},
        {"phone", c.phone},
        {"address", c.address}};
}

inline void from_json(const json &j, Customer &c)
{
    j.at("id").get_to(c.id);
    j.at("name").get_to(c.name);
    j.at("email").get_to(c.email);
    j.at("phone").get_to(c.phone);
    j.at("address").get_to(c.address);
}

// ------------------------------- Room -------------------------------

class Room
{
private:
    int id{};
    std::string type;
    double pricePerNight{};

public:
    Room() = default;

    Room(int id, std::string type, double pricePerNight)
        : id(id),
          type(std::move(type)),
          pricePerNight(pricePerNight)
    {
    }

    int getId() const { return id; }
    const std::string &getType() const { return type; }
    double getPricePerNight() const { return pricePerNight; }

    void setType(const std::string &t) { type = t; }
    void setPricePerNight(double p) { pricePerNight = p; }

    void display() const
    {
        std::cout << "Room #" << id
                  << " | Type: " << type
                  << " | Price/night: " << pricePerNight << "\n";
    }

    friend void to_json(json &j, const Room &r);
    friend void from_json(const json &j, Room &r);
};

inline void to_json(json &j, const Room &r)
{
    j = json{
        {"id", r.id},
        {"type", r.type},
        {"pricePerNight", r.pricePerNight}};
}

inline void from_json(const json &j, Room &r)
{
    j.at("id").get_to(r.id);
    j.at("type").get_to(r.type);
    j.at("pricePerNight").get_to(r.pricePerNight);
}

// ----------------------------- Reservation --------------------------

class Reservation
{
private:
    std::string id;
    std::string customerId;
    int roomId{}; // 0 means "not assigned yet"
    Date checkIn;
    Date checkOut;
    double pricePerNight{};
    ReservationStatus status{ReservationStatus::Active};

public:
    Reservation() = default;

    Reservation(std::string id,
                std::string customerId,
                const Date &checkIn,
                const Date &checkOut,
                double pricePerNight)
        : id(std::move(id)),
          customerId(std::move(customerId)),
          roomId(0),
          checkIn(checkIn),
          checkOut(checkOut),
          pricePerNight(pricePerNight),
          status(ReservationStatus::Active)
    {
    }

    const std::string &getId() const { return id; }
    const std::string &getCustomerId() const { return customerId; }
    int getRoomId() const { return roomId; }
    const Date &getCheckIn() const { return checkIn; }
    const Date &getCheckOut() const { return checkOut; }
    ReservationStatus getStatus() const { return status; }
    double getPricePerNight() const { return pricePerNight; }

    void setStatus(ReservationStatus s) { status = s; }
    void setRoomId(int r) { roomId = r; }
    void setPricePerNight(double p) { pricePerNight = p; }

    long getNights() const
    {
        return Date::daysBetween(checkIn, checkOut);
    }

    double computeTotalPrice() const
    {
        return getNights() * pricePerNight;
    }

    void display() const
    {
        std::cout << "Reservation ID: " << id << "\n"
                  << "Customer ID   : " << customerId << "\n"
                  << "Room ID       : ";
        if (roomId == 0)
            std::cout << "Not assigned yet\n";
        else
            std::cout << roomId << "\n";

        std::cout << "Check-in      : " << checkIn.toString() << "\n"
                  << "Check-out     : " << checkOut.toString() << "\n"
                  << "Status        : " << toString(status) << "\n"
                  << "Price/night   : " << pricePerNight << "\n"
                  << "Total         : " << computeTotalPrice() << "\n";
    }

    friend void to_json(json &j, const Reservation &r);
    friend void from_json(const json &j, Reservation &r);
};

inline void to_json(json &j, const Reservation &r)
{
    j = json{
        {"id", r.id},
        {"customerId", r.customerId},
        {"roomId", r.roomId},
        {"checkIn", r.checkIn},
        {"checkOut", r.checkOut},
        {"pricePerNight", r.pricePerNight},
        {"status", toString(r.status)}};
}

inline void from_json(const json &j, Reservation &r)
{
    j.at("id").get_to(r.id);
    j.at("customerId").get_to(r.customerId);
    j.at("roomId").get_to(r.roomId);
    j.at("checkIn").get_to(r.checkIn);
    j.at("checkOut").get_to(r.checkOut);
    j.at("pricePerNight").get_to(r.pricePerNight);
    std::string st;
    j.at("status").get_to(st);
    r.status = reservationStatusFromString(st);
}

// --------------------------- HotelDatabase --------------------------

class HotelDatabase
{
private:
    std::map<std::string, Customer> customers;
    std::map<int, Room> rooms;
    std::map<std::string, Reservation> reservations;

    std::string customersFile = "customers.json";
    std::string roomsFile = "rooms.json";
    std::string reservationsFile = "reservations.json";

public:
    HotelDatabase()
    {
        loadAll();
    }

    ~HotelDatabase()
    {
        saveAll();
    }

    void loadAll()
    {
        loadCustomers();
        loadRooms();
        loadReservations();
    }

    void saveAll()
    {
        saveCustomers();
        saveRooms();
        saveReservations();
    }

    // ---- customers ----
    void loadCustomers()
    {
        std::ifstream in(customersFile);
        if (!in)
            return;
        json j;
        in >> j;
        customers.clear();
        if (j.contains("customers") && j["customers"].is_array())
        {
            for (const auto &item : j["customers"])
            {
                Customer c = item.get<Customer>();
                customers[c.getId()] = c;
            }
        }
    }

    void saveCustomers()
    {
        json j;
        j["customers"] = json::array();

        for (const auto &kv : customers)
        {
            // const std::string& id = kv.first;   // if you ever need the key
            const Customer &c = kv.second;
            j["customers"].push_back(c);
        }

        std::ofstream out(customersFile);
        out << std::setw(4) << j;
    }

    // ---- rooms ----
    void loadRooms()
    {
        std::ifstream in(roomsFile);
        if (!in)
            return;
        json j;
        in >> j;
        rooms.clear();
        if (j.contains("rooms") && j["rooms"].is_array())
        {
            for (const auto &item : j["rooms"])
            {
                Room r = item.get<Room>();
                rooms[r.getId()] = r;
            }
        }
    }

    void saveRooms()
    {
        json j;
        j["rooms"] = json::array();

        for (const auto &kv : rooms)
        {
            const Room &r = kv.second; // kv.first is the room id if you need it
            j["rooms"].push_back(r);
        }

        std::ofstream out(roomsFile);
        out << std::setw(4) << j;
    }

    // ---- reservations ----
    void loadReservations()
    {
        std::ifstream in(reservationsFile);
        if (!in)
            return;
        json j;
        in >> j;
        reservations.clear();
        if (j.contains("reservations") && j["reservations"].is_array())
        {
            for (const auto &item : j["reservations"])
            {
                Reservation r = item.get<Reservation>();
                reservations[r.getId()] = r;
            }
        }
    }

    void saveReservations()
    {
        json j;
        j["reservations"] = json::array();

        for (const auto &kv : reservations)
        {
            const Reservation &r = kv.second; // kv.first is the id if you need it
            j["reservations"].push_back(r);
        }

        std::ofstream out(reservationsFile);
        out << std::setw(4) << j;
    }

    // ---- accessors / mutators ----
    std::map<std::string, Customer> &getCustomers() { return customers; }
    std::map<int, Room> &getRooms() { return rooms; }
    std::map<std::string, Reservation> &getReservations() { return reservations; }

    const std::map<std::string, Customer> &getCustomers() const { return customers; }
    const std::map<int, Room> &getRooms() const { return rooms; }
    const std::map<std::string, Reservation> &getReservations() const { return reservations; }

    Customer *findCustomer(const std::string &id)
    {
        auto it = customers.find(id);
        if (it == customers.end())
            return nullptr;
        return &it->second;
    }

    Reservation *findReservation(const std::string &id)
    {
        auto it = reservations.find(id);
        if (it == reservations.end())
            return nullptr;
        return &it->second;
    }

    bool removeCustomer(const std::string &id)
    {
        return customers.erase(id) > 0;
    }

    bool removeReservation(const std::string &id)
    {
        return reservations.erase(id) > 0;
    }
};

// ----------------------------- Scheduler ----------------------------
// Left Edge Algorithm: assigns rooms so that no two overlapping
// reservations share the same room, and uses a minimum number of rooms.

class Scheduler
{
public:
    static void allocateRooms(HotelDatabase &db)
    {
        auto &rooms = db.getRooms();
        auto &reservations = db.getReservations();

        // Gather active reservations
        std::vector<std::reference_wrapper<Reservation>> resList;
        for (auto &kv : reservations)
        {
            Reservation &r = kv.second;
            if (r.getStatus() == ReservationStatus::Active)
            {
                resList.push_back(r);
            }
        }

        // Sort by left edge (check-in), then by check-out
        std::sort(resList.begin(), resList.end(),
                  [](const Reservation &a, const Reservation &b)
                  {
                      if (a.getCheckIn() == b.getCheckIn())
                      {
                          return a.getCheckOut() < b.getCheckOut();
                      }
                      return a.getCheckIn() < b.getCheckIn();
                  });

        // We'll rebuild rooms from scratch (logical room IDs: 1..N)
        rooms.clear();
        std::vector<Date> roomEndDates; // end time of last reservation in each room
        int nextRoomId = 1;

        for (auto &ref : resList)
        {
            Reservation &r = ref.get();
            bool placed = false;

            // Try to place reservation in first non-overlapping room
            for (size_t i = 0; i < roomEndDates.size(); ++i)
            {
                // No overlap if r.checkIn >= roomEndDates[i]
                if (!(r.getCheckIn() < roomEndDates[i]))
                {
                    int roomId = static_cast<int>(i + 1);
                    r.setRoomId(roomId);
                    roomEndDates[i] = r.getCheckOut();
                    placed = true;
                    break;
                }
            }

            if (!placed)
            {
                // Need a new room
                int roomId = nextRoomId++;
                Room newRoom(roomId, "Standard", 100.0); // Default type & price
                rooms[roomId] = newRoom;
                roomEndDates.push_back(r.getCheckOut());
                r.setRoomId(roomId);
            }
        }

        std::cout << "Scheduler assigned " << rooms.size()
                  << " room(s) using Left Edge Algorithm.\n";
    }
};

// ---------------------------- HotelSystem ---------------------------

class HotelSystem
{
private:
    HotelDatabase db;
    bool loggedIn{false};

    static void clearInputBuffer()
    {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    std::string generateCustomerId() const
    {
        int maxNum = 0;

        const auto &customers = db.getCustomers(); // const ref to the map
        for (const auto &kv : customers)
        {
            const std::string &id = kv.first; // key of the map

            if (id.size() > 1 && id[0] == 'C')
            {
                try
                {
                    int num = std::stoi(id.substr(1));
                    if (num > maxNum)
                        maxNum = num;
                }
                catch (...)
                {
                    // ignore invalid IDs
                }
            }
        }
        return "C" + std::to_string(maxNum + 1);
    }

    std::string generateReservationId() const
    {
        int maxNum = 0;

        const auto &resMap = db.getReservations(); // const ref to the map
        for (const auto &kv : resMap)
        {
            const std::string &id = kv.first; // key

            if (id.size() > 1 && id[0] == 'R')
            {
                try
                {
                    int num = std::stoi(id.substr(1));
                    if (num > maxNum)
                        maxNum = num;
                }
                catch (...)
                {
                    // ignore invalid IDs
                }
            }
        }
        return "R" + std::to_string(maxNum + 1);
    }

    // ---------------- Admin Login ----------------
    bool login()
    {
        const std::string USER = "admin";
        const std::string PASS = "admin123";

        int attempts = 0;
        while (attempts < 3)
        {
            std::string u, p;

            std::cout << "=== Admin Login ===\n";
            std::cout << "Username: ";
            std::getline(std::cin, u);
            std::cout << "Password: ";
            std::getline(std::cin, p);

            if (u == USER && p == PASS)
            {
                std::cout << "Login successful.\n\n";
                loggedIn = true;
                return true;
            }
            else
            {
                std::cout << "Invalid credentials. Try again.\n";
                ++attempts;
            }
        }
        return false;
    }

    // ---------------- Menus ----------------
    void showMainMenu()
    {
        std::cout << "\n==== Smart Hotel Reservation System ====\n"
                  << "1. Manage Customers\n"
                  << "2. Manage Reservations\n"
                  << "3. Show Room Schedules\n"
                  << "4. Generate Invoice\n"
                  << "5. Run Left Edge Scheduler\n"
                  << "6. View Occupancy Report\n"
                  << "7. Manage Backups\n"
                  << "8. Save & Exit\n"
                  << "Select option: ";
    }

    void showCustomerMenu()
    {
        std::cout << "\n---- Customer Management ----\n"
                  << "1. Add Customer\n"
                  << "2. View All Customers\n"
                  << "3. Edit Customer\n"
                  << "4. Delete Customer\n"
                  << "5. Back\n"
                  << "Select option: ";
    }

    void showReservationMenu()
    {
        std::cout << "\n---- Reservation Management ----\n"
                  << "1. Create Reservation\n"
                  << "2. View All Reservations\n"
                  << "3. Cancel Reservation\n"
                  << "4. Back\n"
                  << "Select option: ";
    }

    // ---------------- Customer Operations ----------------
    void addCustomer()
    {
        std::string name, email, phone, address;
        std::cout << "Enter name    : ";
        std::getline(std::cin, name);
        std::cout << "Enter email   : ";
        std::getline(std::cin, email);
        std::cout << "Enter phone   : ";
        std::getline(std::cin, phone);
        std::cout << "Enter address : ";
        std::getline(std::cin, address);

        std::string id = generateCustomerId();
        db.getCustomers()[id] = Customer(id, name, email, phone, address);
        std::cout << "Customer added with ID: " << id << "\n";
    }

    void viewAllCustomers()
    {
        const auto &customers = db.getCustomers();
        if (customers.empty())
        {
            std::cout << "No customers found.\n";
            return;
        }
        std::cout << "\n--- Customers ---\n";
        for (const auto &kv : customers)
        {
            const Customer &c = kv.second; // kv.first is the id if you need it
            c.display();
            std::cout << "---------------------\n";
        }
    }

    void editCustomer()
    {
        std::string id;
        std::cout << "Enter customer ID to edit: ";
        std::getline(std::cin, id);

        Customer *c = db.findCustomer(id);
        if (!c)
        {
            std::cout << "Customer not found.\n";
            return;
        }

        std::cout << "Editing customer:\n";
        c->display();

        std::string name, email, phone, address;
        std::cout << "New name (leave blank to keep current): ";
        std::getline(std::cin, name);
        if (!name.empty())
            c->setName(name);

        std::cout << "New email (leave blank to keep current): ";
        std::getline(std::cin, email);
        if (!email.empty())
            c->setEmail(email);

        std::cout << "New phone (leave blank to keep current): ";
        std::getline(std::cin, phone);
        if (!phone.empty())
            c->setPhone(phone);

        std::cout << "New address (leave blank to keep current): ";
        std::getline(std::cin, address);
        if (!address.empty())
            c->setAddress(address);

        std::cout << "Customer updated.\n";
    }

    void deleteCustomer()
    {
        std::string id;
        std::cout << "Enter customer ID to delete: ";
        std::getline(std::cin, id);

        for (const auto &kv : db.getReservations())
        {
            const Reservation &r = kv.second; // kv.first = resId if you need it

            if (r.getCustomerId() == id &&
                r.getStatus() == ReservationStatus::Active)
            {
                std::cout << "Customer has active reservations. "
                             "Cancel them first.\n";
                return;
            }
        }

        if (db.removeCustomer(id))
        {
            std::cout << "Customer removed.\n";
        }
        else
        {
            std::cout << "Customer not found.\n";
        }
    }

    void handleCustomersMenu()
    {
        int choice = 0;
        do
        {
            showCustomerMenu();
            std::cin >> choice;
            clearInputBuffer();
            switch (choice)
            {
            case 1:
                addCustomer();
                break;
            case 2:
                viewAllCustomers();
                break;
            case 3:
                editCustomer();
                break;
            case 4:
                deleteCustomer();
                break;
            case 5:
                break;
            default:
                std::cout << "Invalid option.\n";
                break;
            }
        } while (choice != 5);
    }

    // ---------------- Reservation Operations ----------------
    void createReservation()
    {
        std::string customerId;
        std::cout << "Enter customer ID: ";
        std::getline(std::cin, customerId);

        Customer *c = db.findCustomer(customerId);
        if (!c)
        {
            std::cout << "Customer not found. Create the customer first.\n";
            return;
        }

        std::string checkInStr, checkOutStr;
        std::cout << "Enter check-in date (YYYY-MM-DD): ";
        std::getline(std::cin, checkInStr);
        std::cout << "Enter check-out date (YYYY-MM-DD): ";
        std::getline(std::cin, checkOutStr);

        Date checkIn, checkOut;
        try
        {
            checkIn = Date::fromString(checkInStr);
            checkOut = Date::fromString(checkOutStr);
        }
        catch (const std::exception &ex)
        {
            std::cout << "Error parsing dates: " << ex.what() << "\n";
            return;
        }

        if (!(checkOut > checkIn))
        {
            std::cout << "Check-out must be after check-in.\n";
            return;
        }

        double pricePerNight;
        std::cout << "Enter price per night: ";
        std::cin >> pricePerNight;
        clearInputBuffer();

        std::string id = generateReservationId();
        db.getReservations()[id] = Reservation(id, customerId, checkIn, checkOut, pricePerNight);

        // Automatically run scheduler
        Scheduler::allocateRooms(db);

        std::cout << "Reservation created with ID: " << id << "\n";
    }

    void viewAllReservations()
    {
        const auto &reservations = db.getReservations();
        if (reservations.empty())
        {
            std::cout << "No reservations found.\n";
            return;
        }

        std::cout << "\n--- Reservations ---\n";
        for (const auto &kv : reservations)
        {
            const Reservation &r = kv.second; // kv.first is id if you need it
            r.display();
            std::cout << "---------------------\n";
        }
    }

    void cancelReservation()
    {
        std::string id;
        std::cout << "Enter reservation ID to cancel: ";
        std::getline(std::cin, id);

        Reservation *r = db.findReservation(id);
        if (!r)
        {
            std::cout << "Reservation not found.\n";
            return;
        }

        if (r->getStatus() == ReservationStatus::Cancelled)
        {
            std::cout << "Reservation is already cancelled.\n";
            return;
        }

        r->setStatus(ReservationStatus::Cancelled);
        r->setRoomId(0);

        // Re-run scheduler to free room if needed
        Scheduler::allocateRooms(db);

        std::cout << "Reservation cancelled.\n";
    }

    void handleReservationsMenu()
    {
        int choice = 0;
        do
        {
            showReservationMenu();
            std::cin >> choice;
            clearInputBuffer();
            switch (choice)
            {
            case 1:
                createReservation();
                break;
            case 2:
                viewAllReservations();
                break;
            case 3:
                cancelReservation();
                break;
            case 4:
                break;
            default:
                std::cout << "Invalid option.\n";
                break;
            }
        } while (choice != 4);
    }

    // ---------------- Room Schedules ----------------
    void showRoomSchedules()
    {
        const auto &rooms = db.getRooms();
        const auto &reservations = db.getReservations();

        if (rooms.empty())
        {
            std::cout << "No rooms defined yet. Run scheduler first.\n";
            return;
        }

        std::cout << "\n==== Room Schedules ====\n";
        for (const auto &kvRoom : rooms)
        {
            int roomId = kvRoom.first;
            const Room &room = kvRoom.second;

            room.display();
            std::cout << "Reservations:\n";
            bool any = false;

            // Collect reservations for this room sorted by check-in
            std::vector<const Reservation *> resList;

            for (const auto &kvRes : reservations)
            {
                const Reservation &res = kvRes.second; // kvRes.first is resId if you need it

                if (res.getRoomId() == roomId &&
                    res.getStatus() == ReservationStatus::Active)
                {
                    resList.push_back(&res);
                }
            }

            std::sort(resList.begin(), resList.end(),
                      [](const Reservation *a, const Reservation *b)
                      {
                          return a->getCheckIn() < b->getCheckIn();
                      });

            for (const Reservation *r : resList)
            {
                any = true;
                std::cout << "  - " << r->getId()
                          << " (" << r->getCheckIn().toString()
                          << " -> " << r->getCheckOut().toString() << ")\n";
            }

            if (!any)
                std::cout << "  (no active reservations)\n";

            std::cout << "---------------------\n";
        }
    }

    // ---------------- Invoice Generation ----------------
    void generateInvoice()
    {
        std::string id;
        std::cout << "Enter reservation ID for invoice: ";
        std::getline(std::cin, id);

        Reservation *r = db.findReservation(id);
        if (!r)
        {
            std::cout << "Reservation not found.\n";
            return;
        }

        Customer *c = db.findCustomer(r->getCustomerId());
        if (!c)
        {
            std::cout << "Customer not found for this reservation.\n";
            return;
        }

        long nights = r->getNights();
        double subtotal = r->computeTotalPrice();
        double taxRate = 0.10; // 10% example tax
        double tax = subtotal * taxRate;
        double total = subtotal + tax;

        std::cout << "\n==== Invoice ====\n";
        std::cout << "Invoice for Reservation: " << r->getId() << "\n";
        std::cout << "Customer: " << c->getName() << " (ID: " << c->getId() << ")\n";
        std::cout << "Room ID: " << r->getRoomId() << "\n";
        std::cout << "Check-in : " << r->getCheckIn().toString() << "\n";
        std::cout << "Check-out: " << r->getCheckOut().toString() << "\n";
        std::cout << "Nights   : " << nights << "\n";
        std::cout << "Rate/night: " << r->getPricePerNight() << "\n";
        std::cout << "Subtotal : " << subtotal << "\n";
        std::cout << "Tax (10%): " << tax << "\n";
        std::cout << "TOTAL    : " << total << "\n";

        // Mark reservation as completed (optional)
        r->setStatus(ReservationStatus::Completed);
        std::cout << "Reservation marked as Completed.\n";
    }

    // ---------------- Left Edge Scheduler ----------------
    void runScheduler()
    {
        Scheduler::allocateRooms(db);
    }

    // ---------------- Occupancy Report ----------------
    void viewOccupancyReport()
    {
        const auto &rooms = db.getRooms();
        const auto &reservations = db.getReservations();

        if (rooms.empty())
        {
            std::cout << "No rooms defined. Run scheduler first.\n";
            return;
        }

        std::string startStr, endStr;
        std::cout << "Enter report start date (YYYY-MM-DD): ";
        std::getline(std::cin, startStr);
        std::cout << "Enter report end date (YYYY-MM-DD): ";
        std::getline(std::cin, endStr);

        Date start, end;
        try
        {
            start = Date::fromString(startStr);
            end = Date::fromString(endStr);
        }
        catch (const std::exception &ex)
        {
            std::cout << "Error parsing dates: " << ex.what() << "\n";
            return;
        }

        if (!(end > start))
        {
            std::cout << "End date must be after start date.\n";
            return;
        }

        long totalDays = Date::daysBetween(start, end);
        long roomCount = static_cast<long>(rooms.size());
        long totalRoomNights = totalDays * roomCount;
        long occupiedNights = 0;

        for (const auto &kv : reservations)
        {
            const Reservation &r = kv.second; // kv.first is resId if you need it

            if (r.getStatus() == ReservationStatus::Cancelled)
                continue;

            Date rs = r.getCheckIn();
            Date re = r.getCheckOut();

            // Calculate overlap between [start, end) and [rs, re)
            Date overlapStart = (start > rs) ? start : rs;
            Date overlapEnd = (end < re) ? end : re;

            if (overlapEnd > overlapStart)
            {
                occupiedNights += Date::daysBetween(overlapStart, overlapEnd);
            }
        }

        double occupancyRate = 0.0;
        if (totalRoomNights > 0)
        {
            occupancyRate = 100.0 * occupiedNights / totalRoomNights;
        }

        std::cout << "\n==== Occupancy Report ====\n";
        std::cout << "Period          : " << start.toString()
                  << " to " << end.toString() << "\n";
        std::cout << "Rooms           : " << roomCount << "\n";
        std::cout << "Total room-nights : " << totalRoomNights << "\n";
        std::cout << "Occupied nights : " << occupiedNights << "\n";
        std::cout << "Occupancy rate  : " << std::fixed << std::setprecision(2)
                  << occupancyRate << "%\n";
    }

    // ---------------- Backups ----------------
    void copyFile(const std::string &src, const std::string &dst)
    {
        std::ifstream in(src, std::ios::binary);
        if (!in)
            return; // if source doesn't exist, just skip

        std::ofstream out(dst, std::ios::binary);
        if (!out)
            return;

        out << in.rdbuf();
    }
    void manageBackups()
    {
        std::cout << "\n---- Backup Management ----\n"
                  << "1. Create backup\n"
                  << "2. Back\n"
                  << "Select option: ";
        int choice;
        std::cin >> choice;
        clearInputBuffer();

        if (choice == 1)
        {
            std::string suffix;
            std::cout << "Enter backup name/suffix (e.g., '2025_01_01'): ";
            std::getline(std::cin, suffix);
            if (suffix.empty())
            {
                std::cout << "Backup name cannot be empty.\n";
                return;
            }

            copyFile("customers.json", "customers_" + suffix + ".json");
            copyFile("rooms.json", "rooms_" + suffix + ".json");
            copyFile("reservations.json", "reservations_" + suffix + ".json");

            std::cout << "Backup created (for files that existed).\n";
        }
    }

public:
    void run()
    {
        if (!login())
        {
            std::cout << "Too many failed attempts. Exiting.\n";
            return;
        }

        int choice = 0;
        do
        {
            showMainMenu();
            std::cin >> choice;
            clearInputBuffer();

            switch (choice)
            {
            case 1:
                handleCustomersMenu();
                break;
            case 2:
                handleReservationsMenu();
                break;
            case 3:
                showRoomSchedules();
                break;
            case 4:
                generateInvoice();
                break;
            case 5:
                runScheduler();
                break;
            case 6:
                viewOccupancyReport();
                break;
            case 7:
                manageBackups();
                break;
            case 8:
                std::cout << "Saving data and exiting...\n";
                db.saveAll();
                break;
            default:
                std::cout << "Invalid choice.\n";
                break;
            }
        } while (choice != 8);
    }
};

// ------------------------------- main -------------------------------

int main()
{
    try
    {
        HotelSystem system;
        system.run();
    }
    catch (const std::exception &ex)
    {
        std::cerr << "Fatal error: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}

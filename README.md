# Smart Hotel Reservation System

## What is This Program?

The **Smart Hotel Reservation System** is a console-based application designed to help hotel administrators manage their business operations efficiently. It provides a complete solution for:

- **Managing customer information** (adding, viewing, editing, and deleting customer records)
- **Handling hotel reservations** (creating, viewing, and cancelling bookings)
- **Automatically assigning rooms** to reservations using an intelligent scheduling algorithm
- **Generating invoices** with automatic tax calculations
- **Tracking occupancy rates** and generating reports
- **Creating backups** of all your data

All data is automatically saved to JSON files, so your information persists between sessions. The system uses the **Left Edge Algorithm** to intelligently assign rooms, ensuring no double-bookings while using the minimum number of rooms needed.

---

## Quick Start

1. **Double-click `compile_and_run.bat`** to compile and start the program
2. **Login** with the credentials:
   - Username: `admin`
   - Password: `admin123`
3. **Start using the system!** (See detailed guide below)

---

## How to Use the Program

### Step 1: Login

When you run the program, you'll see:

```
=== Admin Login ===
Username:
```

Enter:

- **Username**: `admin`
- **Password**: `admin123` (you won't see the password as you type)

You have 3 attempts to login. After successful login, you'll see the main menu.

---

### Step 2: Main Menu

After logging in, you'll see the main menu:

```
==== Smart Hotel Reservation System ====
1. Manage Customers
2. Manage Reservations
3. Show Room Schedules
4. Generate Invoice
5. Run Left Edge Scheduler
6. View Occupancy Report
7. Manage Backups
8. Save & Exit
Select option:
```

Simply type the number (1-8) and press Enter to select an option.

---

## Detailed Feature Guide

### 1. Manage Customers

**Select option `1` from the main menu**

You'll see the Customer Management menu:

```
---- Customer Management ----
1. Add Customer
2. View All Customers
3. Edit Customer
4. Delete Customer
5. Back
Select option:
```

#### Adding a Customer (Option 1)

1. Select `1` (Add Customer)
2. Enter the following information when prompted:
   - **Name**: Customer's full name (e.g., "John Smith")
   - **Email**: Email address (e.g., "john@email.com")
   - **Phone**: Phone number (e.g., "555-1234")
   - **Address**: Full address (e.g., "123 Main St, City, State")
3. The system automatically generates a Customer ID (C1, C2, C3, etc.)
4. You'll see: `Customer added with ID: C1`

#### Viewing All Customers (Option 2)

- Select `2` (View All Customers)
- You'll see a list of all registered customers with their complete information
- Each customer shows: ID, Name, Email, Phone, and Address

#### Editing a Customer (Option 3)

1. Select `3` (Edit Customer)
2. Enter the Customer ID you want to edit (e.g., "C1")
3. The system shows the current customer information
4. For each field (name, email, phone, address):
   - Enter new information to change it
   - Press Enter without typing to keep the current value
5. You'll see: `Customer updated.`

#### Deleting a Customer (Option 4)

1. Select `4` (Delete Customer)
2. Enter the Customer ID to delete (e.g., "C1")
3. **Important**: You cannot delete a customer who has active reservations
   - If the customer has active reservations, you'll need to cancel them first
4. If successful, you'll see: `Customer removed.`

**Press `5` to return to the main menu**

---

### 2. Manage Reservations

**Select option `2` from the main menu**

You'll see the Reservation Management menu:

```
---- Reservation Management ----
1. Create Reservation
2. View All Reservations
3. Cancel Reservation
4. Back
Select option:
```

#### Creating a Reservation (Option 1)

1. Select `1` (Create Reservation)
2. Enter the **Customer ID** (must exist in the system, e.g., "C1")
   - If the customer doesn't exist, you'll need to add them first
3. Enter **Check-in date** in format: `YYYY-MM-DD` (e.g., "2025-03-15")
4. Enter **Check-out date** in format: `YYYY-MM-DD` (e.g., "2025-03-20")
   - Check-out must be after check-in date
5. Enter **Price per night** (e.g., "100.00")
6. The system will:
   - Automatically assign a room using the scheduler
   - Generate a Reservation ID (R1, R2, R3, etc.)
   - Display: `Reservation created with ID: R1`

**Note**: The room assignment happens automatically - you don't need to manually assign rooms!

#### Viewing All Reservations (Option 2)

- Select `2` (View All Reservations)
- You'll see a detailed list showing:
  - Reservation ID
  - Customer ID
  - Room ID (or "Not assigned yet")
  - Check-in and Check-out dates
  - Status (Active, Cancelled, or Completed)
  - Price per night
  - Total price

#### Cancelling a Reservation (Option 3)

1. Select `3` (Cancel Reservation)
2. Enter the Reservation ID (e.g., "R1")
3. The system will:
   - Mark the reservation as "Cancelled"
   - Free up the room for other reservations
   - Automatically reassign rooms
4. You'll see: `Reservation cancelled.`

**Press `4` to return to the main menu**

---

### 3. Show Room Schedules

**Select option `3` from the main menu**

This feature shows you a complete view of all rooms and their reservations:

- Each room is displayed with its ID, type, and price per night
- Under each room, you'll see all active reservations with:
  - Reservation ID
  - Check-in date → Check-out date
- Rooms with no active reservations show: `(no active reservations)`

**Example output:**

```
==== Room Schedules ====
Room #1 | Type: Standard | Price/night: 100
Reservations:
  - R1 (2025-03-15 -> 2025-03-20)
  - R3 (2025-03-25 -> 2025-03-30)
---------------------
```

This helps you see at a glance which rooms are booked and when.

---

### 4. Generate Invoice

**Select option `4` from the main menu**

1. Enter the **Reservation ID** (e.g., "R1")
2. The system generates a detailed invoice showing:
   - Reservation details
   - Customer information
   - Room ID
   - Check-in and Check-out dates
   - Number of nights
   - Price per night
   - Subtotal
   - Tax (10%)
   - **Total amount due**
3. The reservation is automatically marked as "Completed" after generating the invoice

**Example invoice:**

```
==== Invoice ====
Invoice for Reservation: R1
Customer: John Smith (ID: C1)
Room ID: 1
Check-in : 2025-03-15
Check-out: 2025-03-20
Nights   : 5
Rate/night: 100
Subtotal : 500
Tax (10%): 50
TOTAL    : 550
```

---

### 5. Run Left Edge Scheduler

**Select option `5` from the main menu**

This manually runs the room assignment algorithm. The scheduler:

- Looks at all active reservations
- Sorts them by check-in date
- Assigns each reservation to the first available room
- Minimizes the total number of rooms needed
- Prevents overlapping reservations in the same room

**Note**: The scheduler runs automatically when you create a reservation, so you usually don't need to run this manually. However, it's useful if you want to reassign all rooms after making changes.

You'll see: `Scheduler assigned X room(s) using Left Edge Algorithm.`

---

### 6. View Occupancy Report

**Select option `6` from the main menu**

Generate a report showing how many rooms were occupied during a specific time period:

1. Enter **Start date** in format: `YYYY-MM-DD` (e.g., "2025-03-01")
2. Enter **End date** in format: `YYYY-MM-DD` (e.g., "2025-03-31")
3. The system calculates and displays:
   - Total number of rooms
   - Total room-nights available
   - Number of occupied nights
   - **Occupancy rate** (as a percentage)

**Example report:**

```
==== Occupancy Report ====
Period          : 2025-03-01 to 2025-03-31
Rooms           : 5
Total room-nights : 155
Occupied nights : 45
Occupancy rate  : 29.03%
```

This helps you understand your hotel's performance during any period.

---

### 7. Manage Backups

**Select option `7` from the main menu**

Create backup copies of all your data files:

1. Select `1` (Create backup)
2. Enter a backup name/suffix (e.g., "2025_01_15" or "before_update")
3. The system creates backup files:
   - `customers_[your_suffix].json`
   - `rooms_[your_suffix].json`
   - `reservations_[your_suffix].json`

**Use this feature regularly** to protect your data! You can restore from backups by manually copying the backup files back to the original names.

---

### 8. Save & Exit

**Select option `8` from the main menu**

- All your data is automatically saved to JSON files
- The program exits safely
- Your data will be loaded automatically the next time you run the program

**Important**: Always use option 8 to exit! This ensures your data is saved properly.

---

## Important Information

### Date Format

**Always use this format**: `YYYY-MM-DD`

- ✅ Correct: `2025-03-15`, `2025-12-31`
- ❌ Wrong: `03/15/2025`, `15-03-2025`, `March 15, 2025`

### ID Formats

- **Customer IDs**: C1, C2, C3, ... (auto-generated)
- **Reservation IDs**: R1, R2, R3, ... (auto-generated)
- **Room IDs**: 1, 2, 3, ... (auto-generated by scheduler)

### Reservation Statuses

- **Active**: Reservation is confirmed and active
- **Cancelled**: Reservation has been cancelled
- **Completed**: Reservation has been completed (after invoice generation)

### Data Files

The program automatically creates and manages these files:

- `customers.json` - All customer data
- `rooms.json` - All room data
- `reservations.json` - All reservation data

**Don't delete these files!** They contain all your data. The program loads them when it starts and saves them when you exit.

---

## Common Tasks - Step by Step

### Complete Workflow: Booking a Room for a New Customer

1. **Start the program** (double-click `compile_and_run.bat`)
2. **Login** (admin / admin123)
3. **Add the customer**:
   - Main menu → `1` (Manage Customers)
   - Customer menu → `1` (Add Customer)
   - Enter customer details
   - Note the Customer ID (e.g., C1)
   - Press `5` to go back
4. **Create the reservation**:
   - Main menu → `2` (Manage Reservations)
   - Reservation menu → `1` (Create Reservation)
   - Enter Customer ID (C1)
   - Enter check-in date (e.g., 2025-03-15)
   - Enter check-out date (e.g., 2025-03-20)
   - Enter price per night (e.g., 100)
   - Note the Reservation ID (e.g., R1)
   - Press `4` to go back
5. **View the room assignment**:
   - Main menu → `3` (Show Room Schedules)
   - See which room was assigned
6. **Generate invoice when customer checks out**:
   - Main menu → `4` (Generate Invoice)
   - Enter Reservation ID (R1)
   - View the invoice
7. **Exit and save**:
   - Main menu → `8` (Save & Exit)

---

## Tips for Users

1. **Always use option 8 to exit** - This ensures your data is saved
2. **Create backups regularly** - Use option 7 to backup your data before making major changes
3. **Check room schedules** - Use option 3 to see which rooms are available
4. **Date format matters** - Always use YYYY-MM-DD format
5. **Customer must exist first** - You need to add a customer before creating a reservation for them
6. **Cannot delete customers with active reservations** - Cancel their reservations first
7. **Room assignment is automatic** - The system handles room assignments, you don't need to do it manually

---

## Troubleshooting

### "Customer not found" when creating reservation

- Make sure you entered the correct Customer ID (e.g., C1, C2)
- The customer must be added first using "Manage Customers"

### "Invalid date format" error

- Always use YYYY-MM-DD format (e.g., 2025-03-15)
- Make sure check-out date is after check-in date

### "Check-out must be after check-in" error

- Your check-out date must be later than check-in date
- Example: Check-in 2025-03-15, Check-out 2025-03-20 ✅

### Cannot delete a customer

- The customer has active reservations
- Cancel all their active reservations first, then try deleting again

### Program exits after login

- Make sure you entered the correct credentials:
  - Username: `admin`
  - Password: `admin123`
- You have 3 attempts to login

---

## What Happens to Your Data?

- **When you start the program**: All data from JSON files is automatically loaded
- **While using the program**: Changes are stored in memory
- **When you exit (option 8)**: All data is automatically saved to JSON files
- **Next time you run**: Your data is automatically loaded again

Your data persists between sessions, so you can close and reopen the program without losing information!

---

**Enjoy managing your hotel reservations!**

# C++ Breakfast Ordering System

A restaurant point-of-sale (POS) system demonstrating user-defined data types (structs) and menu-driven programming.

## Overview

This interactive breakfast ordering system reads menu items from a file, allows customers to place orders with quantities and customizations, and generates itemized bills with tax calculations.

## Features

- **Dynamic Menu Loading:** Reads menu items and prices from external CSV file
- **Custom Data Types:** Uses `struct` for menu items and order lines
- **Order Customization:** Supports egg cooking styles (fried/scrambled)
- **Real-time Order Entry:** Accepts multiple items per input line
- **Tax Calculation:** Automatic 6% sales tax computation
- **Itemized Receipts:** Professional bill formatting

## Technical Skills Demonstrated

- **Language:** C++
- **Data Structures:**
  - `struct MenuItemType` - Menu item properties
  - `struct OrderLine` - Individual order entries
  - Arrays for menu and order storage
- **File I/O:** CSV parsing with custom delimiter handling
- **String Manipulation:** Tokenization, case conversion, trimming
- **Input Validation:** Robust error handling for user input

## Menu Structure

| Code | Item | Price |
|------|------|-------|
| E | Eggs | $1.00 |
| B | Bacon | $0.75 |
| P | Potatoes | $1.25 |
| T | Toast | $0.50 |
| C | Coffee | $1.50 |

## Code Architecture

```cpp
// User-defined data types
struct MenuItemType {
    string code;
    string menuItem;
    double menuPrice;
    bool isOrdered;
};

struct OrderLine {
    string description;
    double lineTotal;
};

// Core functions
int getData(MenuItemType menuList[], const string& filename);
void showMenu(const MenuItemType menuList[], int count);
double printCheck(const OrderLine orderLines[], int orderCount);
```

## How to Use

```
Enter items like: 2 e f 3 b 1 c
  - 2 e f = 2 eggs, fried
  - 3 b = 3 bacon
  - 1 c = 1 coffee

Enter 'T' to total and print bill
```

## Sample Output

```
----- BREAKFAST MENU -----
[E] Eggs             $  1.00
[B] Bacon            $  0.75
[P] Potatoes         $  1.25

----- BILL -----
2 eggs, fried                  $  2.00
3 pieces of bacon              $  2.25
1 Coffee                       $  1.50

Sub total:                     $  5.75
Tax (6%):                      $  0.35
Total:                         $  6.10
```

## How to Compile and Run

```bash
g++ -o breakfast Lab6_BreakfastOrder.cpp
./breakfast
```

**Note:** Ensure `menu.txt` is in the same directory.

## Files Included

- `Lab6_BreakfastOrder.cpp` - Main program source code
- `menu.txt` - Menu items configuration file

## Author

**Jay F. Caraballo**

## Course

CSIS 111 - Introduction to Programming (C++)

// lab6_breakfast.cpp -- Calculate a breakfast order using user-defined data types
// CSIS 111-B01 -- Fall 2023
// By: Jay F. Caraballo -- Lab 6
// Sources: Course instructions

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
using namespace std;

// ------------------ User-defined data types ------------------
struct MenuItemType {
    string code;       // single letter like "E"
    string menuItem;   // "Eggs"
    double menuPrice;  // 1.00
    bool   isOrdered;  // not required for math, but kept for spec
};

struct OrderLine {
    string description; // e.g., "2 eggs, scrambled"
    double lineTotal;   // e.g., 2 * 1.00
};

// ------------------ Constants ------------------
const int MAX_ITEMS = 20;    // enough for the small menu
const double TAX_RATE = 0.06;

// ------------------ Prototypes ------------------
int  getData(MenuItemType menuList[], const string& filename);
void showMenu(const MenuItemType menuList[], int count);
const MenuItemType* findByCode(const MenuItemType menuList[], int count, char code);
bool parseAndAdd(const string& line, const MenuItemType menuList[], int count,
    OrderLine orderLines[], int& orderCount, string& errorMsg);
double printCheck(const OrderLine orderLines[], int orderCount);

// ------------------ Helpers ------------------
string trim(const string& s);
char toLowerChar(char c);
string toLowerStr(string s);

// ------------------ Main ------------------
int main() {
    cout << "Jay F. Caraballo -- Lab 6\n\n";

    MenuItemType menuList[MAX_ITEMS];
    int menuCount = getData(menuList, "menu.txt");
    if (menuCount <= 0) {
        cerr << "ERROR: Could not open or read menu.txt\n";
#ifdef _WIN32
        system("pause");
#endif
        return 1;
    }

    showMenu(menuList, menuCount);

    cout << "Instructions:\n"
        << " - Enter items like:  2 e f   3 b   1 p   1 t   1 c\n"
        << "   (qty, code, optional eggs style: f=fried, s=scrambled)\n"
        << " - Enter ONLY 'T' when the table is finished to total the bill.\n\n";

    OrderLine orderLines[100]; // enough for several entries
    int orderCount = 0;

    while (true) {
        cout << "Enter item(s) or 'T' to total: ";
        string line;
        getline(cin, line);

        string lower = toLowerStr(trim(line));
        if (lower == "t") break;
        if (lower.empty()) continue;

        string errorMsg;
        if (!parseAndAdd(line, menuList, menuCount, orderLines, orderCount, errorMsg)) {
            cerr << "Input error: " << errorMsg << "\nPlease re-enter.\n";
        }
    }

    cout << "\n----- BILL -----\n";
    printCheck(orderLines, orderCount);

    cout << "\nThank you!\n";
#ifdef _WIN32
    system("pause");
#endif
    return 0;
}

// ------------------ Function defs ------------------

int getData(MenuItemType menuList[], const string& filename) {
    ifstream in(filename.c_str());
    if (!in) return 0;

    string line;
    int idx = 0;

    while (getline(in, line) && idx < MAX_ITEMS) {
        if (line.empty()) continue;

        // Split CODE,Name,Price without advanced libs
        size_t c1 = line.find(',');
        size_t c2 = (c1 == string::npos) ? string::npos : line.find(',', c1 + 1);
        if (c1 == string::npos || c2 == string::npos) continue;

        string code = trim(line.substr(0, c1));
        string name = trim(line.substr(c1 + 1, c2 - (c1 + 1)));
        string priceStr = trim(line.substr(c2 + 1));

        // Handle possible UTF-8 BOM on first token
        if (!code.empty() &&
            (unsigned char)code[0] == 0xEF &&
            code.size() >= 3 &&
            (unsigned char)code[1] == 0xBB &&
            (unsigned char)code[2] == 0xBF) {
            code.erase(0, 3);
        }

        menuList[idx].code = code;       // e.g., "E"
        menuList[idx].menuItem = name;   // "Eggs"
        menuList[idx].menuPrice = atof(priceStr.c_str());
        menuList[idx].isOrdered = false;
        idx++;
    }
    return idx;
}

void showMenu(const MenuItemType menuList[], int count) {
    cout << fixed << setprecision(2);
    cout << "----- BREAKFAST MENU -----\n";
    for (int i = 0; i < count; i++) {
        cout << "[" << menuList[i].code << "] "
            << left << setw(16) << menuList[i].menuItem
            << " $" << right << setw(6) << menuList[i].menuPrice << "\n";
    }
    cout << "Egg styles: f=fried, s=scrambled\n\n";
}

const MenuItemType* findByCode(const MenuItemType menuList[], int count, char code) {
    char target = toLowerChar(code);
    for (int i = 0; i < count; i++) {
        if (!menuList[i].code.empty() && toLowerChar(menuList[i].code[0]) == target)
            return &menuList[i];
    }
    return NULL;
}

bool parseAndAdd(const string& line, const MenuItemType menuList[], int count,
    OrderLine orderLines[], int& orderCount, string& errorMsg) {
    // Tokenize by spaces
    stringstream ss(line);
    string tok;

    // We read triples like: qty code [style]
    while (ss >> tok) {
        string tqty = tok;

        if (toLowerStr(tqty) == "t") continue; // ignore stray T

        // quantity
        int qty = 0;
        for (size_t i = 0; i < tqty.size(); i++) {
            if (!isdigit((unsigned char)tqty[i]) && !(i == 0 && tqty[i] == '-')) {
                errorMsg = "Expected a number for quantity.";
                return false;
            }
        }
        qty = atoi(tqty.c_str());
        if (qty < 0) { errorMsg = "Quantity must be >= 0."; return false; }

        // item code
        string tcode;
        if (!(ss >> tcode)) { errorMsg = "Missing item code after quantity."; return false; }
        char code = toLowerChar(tcode[0]);
        const MenuItemType* mi = findByCode(menuList, count, code);
        if (mi == NULL) { errorMsg = "Unknown item code."; return false; }

        // Build description + total for this part
        string desc;
        double lineTotal = 0.0;

        if (code == 'e') {
            // optional style
            string style = "fried";
            streampos posBefore = ss.tellg();
            string maybeStyle;
            if (ss >> maybeStyle) {
                char s = toLowerChar(maybeStyle[0]);
                if (s == 'f' || s == 's') {
                    style = (s == 'f') ? "fried" : "scrambled";
                }
                else {
                    // not a style → put token back
                    ss.seekg(posBefore);
                }
            }
            desc = to_string(qty) + " eggs, " + style;
            lineTotal = qty * mi->menuPrice;
        }
        else if (code == 'b') {
            desc = to_string(qty) + (qty == 1 ? " piece of bacon" : " pieces of bacon");
            lineTotal = qty * mi->menuPrice;
        }
        else if (code == 'p') {
            desc = to_string(qty) + (qty == 1 ? " order of potatoes" : " orders of potatoes");
            lineTotal = qty * mi->menuPrice;
        }
        else if (code == 't') {
            desc = to_string(qty) + (qty == 1 ? " order of toast" : " orders of toast");
            lineTotal = qty * mi->menuPrice;
        }
        else if (code == 'c' || code == 'o' || code == 'a' || code == 'm') {
            desc = to_string(qty) + " " + mi->menuItem;
            lineTotal = qty * mi->menuPrice;
        }
        else {
            errorMsg = "Unhandled item code.";
            return false;
        }

        if (orderCount < 100) {
            orderLines[orderCount].description = desc;
            orderLines[orderCount].lineTotal = lineTotal;
            orderCount++;
        }
    }
    return true;
}

double printCheck(const OrderLine orderLines[], int orderCount) {
    cout << fixed << setprecision(2);
    double sub = 0.0;
    for (int i = 0; i < orderCount; i++) {
        cout << left << setw(30) << orderLines[i].description
            << " $" << right << setw(6) << orderLines[i].lineTotal << "\n";
        sub += orderLines[i].lineTotal;
    }
    double tax = sub * TAX_RATE;
    double total = sub + tax;

    cout << "\n" << left << setw(30) << "Sub total:" << " $" << right << setw(6) << sub << "\n";
    cout << left << setw(30) << "Tax (6%):" << " $" << right << setw(6) << tax << "\n";
    cout << left << setw(30) << "Total:" << " $" << right << setw(6) << total << "\n";
    return total;
}

// ------------------ Small helpers ------------------
string trim(const string& s) {
    size_t a = 0, b = s.size();
    while (a < b && isspace((unsigned char)s[a])) a++;
    while (b > a && isspace((unsigned char)s[b - 1])) b--;
    return s.substr(a, b - a);
}

char toLowerChar(char c) {
    return (char)tolower((unsigned char)c);
}

string toLowerStr(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = toLowerChar(s[i]);
    return s;
}


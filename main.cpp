#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <limits>

// =============================================
// Utility App – Vending Machine (Simplified)
// Author: Ozlem Yaylagul (student)
// Course: Code Lab I (Canary Wharf)
// Note on academic integrity:
//   If any sections are adapted from online resources or generative AI,
//   cite them here and in your development document per the brief.
// =============================================

struct Item {
    std::string code;   // e.g. A1, B2
    std::string name;   // e.g. "Coffee"
    int price_pence;    // store price in pence to avoid floating point issues
    int stock;          // remaining stock
};

// Format pennies as £x.xx
std::string fmtGBP(int pence) {
    std::ostringstream oss;
    oss << "£" << (pence / 100) << "." << std::setfill('0') << std::setw(2) << std::abs(pence % 100);
    return oss.str();
}

void showMenu(const std::vector<Item>& items) {
    std::cout << "\n================ VENDING MACHINE ================\n";
    std::cout << std::left << std::setw(6) << "Code" << std::setw(20) << "Item"
              << std::setw(10) << "Price" << "Stock" << "\n";
    std::cout << "------------------------------------------------\n";
    for (const auto& it : items) {
        std::cout << std::left << std::setw(6) << it.code
                  << std::setw(20) << it.name
                  << std::setw(10) << fmtGBP(it.price_pence)
                  << (it.stock > 0 ? std::to_string(it.stock) : std::string("OUT"))
                  << "\n";
    }
    std::cout << "------------------------------------------------\n";
    std::cout << "Enter item code to buy, or 'DONE' to finish.\n";
}

int readInt(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::cout << prompt;
        int v; 
        if (std::cin >> v) {
            if (v >= minVal && v <= maxVal) return v;
            std::cout << "Please enter a value between " << minVal << " and " << maxVal << ".\n";
        } else {
            std::cout << "Invalid input. Numbers only.\n";
            std::cin.clear();
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Allow the user to insert money as whole pounds and coins; returns total in pence
int insertMoney() {
    std::cout << "\nInsert money (enter counts for each denomination).\n";
    const int denoms[] = {200, 100, 50, 20, 10};
    const char* labels[] = {"£2 coins", "£1 coins", "50p", "20p", "10p"};
    int total = 0;
    for (int i = 0; i < 5; ++i) {
        int count = readInt(std::string("How many ") + labels[i] + "? ", 0, 1000);
        total += count * denoms[i];
    }
    std::cout << "Total inserted: " << fmtGBP(total) << "\n";
    return total;
}

// Attempt to purchase an item by code
bool purchase(std::vector<Item>& items, const std::string& code, int& balance_pence) {
    for (auto& it : items) {
        if (it.code == code) {
            if (it.stock <= 0) {
                std::cout << "Sorry, " << it.name << " is OUT OF STOCK.\n";
                return false;
            }
            if (balance_pence < it.price_pence) {
                int shortfall = it.price_pence - balance_pence;
                std::cout << "Insufficient funds. You need " << fmtGBP(shortfall) << " more.\n";
                return false;
            }
            // Dispense
            it.stock--;
            balance_pence -= it.price_pence;
            std::cout << "Dispensing: " << it.name << " (" << fmtGBP(it.price_pence) << ")\n";
            std::cout << "Remaining balance: " << fmtGBP(balance_pence) << "\n";

            // Simple suggestion engine
            if (it.name == "Coffee") {
                std::cout << "Suggestion: Fancy some Biscuits (code B2)?\n";
            } else if (it.name == "Water") {
                std::cout << "Suggestion: Try Crisps (code C1) for a snack!\n";
            }
            return true;
        }
    }
    std::cout << "Invalid code. Please select a valid item code from the menu.\n";
    return false;
}

// Return change using standard UK denominations
void returnChange(int& balance_pence) {
    if (balance_pence <= 0) {
        std::cout << "No change to return.\n";
        return;
    }
    std::cout << "\nReturning change: " << fmtGBP(balance_pence) << "\n";
    const int denoms[] = {200, 100, 50, 20, 10};
    const char* labels[] = {"£2", "£1", "50p", "20p", "10p"};
    for (int i = 0; i < 5; ++i) {
        int cnt = balance_pence / denoms[i];
        if (cnt > 0) {
            std::cout << labels[i] << " x " << cnt << "\n";
            balance_pence -= cnt * denoms[i];
        }
    }
}

int main() {
    // Initial catalogue (feel free to expand)
    std::vector<Item> items = {
        {"A1", "Coffee", 150, 5},
        {"A2", "Tea",    120, 5},
        {"B1", "Water",  100, 5},
        {"B2", "Biscuits", 90, 5},
        {"C1", "Crisps",  110, 5},
        {"C2", "Chocolate", 130, 5}
    };

    std::cout << std::fixed << std::setprecision(2);

    std::cout << "Welcome! This is a simple Vending Machine.\n";
    int balance = insertMoney();

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear endline

    while (true) {
        showMenu(items);
        std::cout << "Current balance: " << fmtGBP(balance) << "\n";
        std::cout << "> ";
        std::string choice;
        std::getline(std::cin, choice);

        // convert to upper for robustness
        for (auto& ch : choice) ch = std::toupper(static_cast<unsigned char>(ch));

        if (choice == "DONE") {
            break;
        } else if (choice == "ADD") {
            std::cout << "Adding more money...\n";
            balance += insertMoney();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        } else if (!choice.empty()) {
            purchase(items, choice, balance);
        }

        // Allow user to add funds if needed
        if (balance < 10) {
            std::cout << "\nBalance is low. Type 'ADD' to insert more coins or continue selecting.\n";
        }
    }

    returnChange(balance);
    std::cout << "\nThank you for your purchase! Goodbye.\n";
    return 0;
}

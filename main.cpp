#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <unordered_map>
#include <limits>
struct Expense{
    std::string category;
    double amount;
};
class ExpenseTracker {
private:
    std::vector<Expense> expenses;
    std::string filename;

    void saveToFile() const {
        std::ofstream save(filename);
        if(!save){
            std::cerr<<"could not save";
            return;
        }
        for(const auto& s:expenses){
            save<<s.category<<"  "<<s.amount<<"\n";
        }
    }

    void loadFromFile() {
        std::ifstream in(filename);
        if(!in){
            return;
        }
        Expense e;
        while (in >> e.category >> e.amount){
             expenses.push_back(e);
        }
    }

public:
    // Constructor: runs automatically when you create ExpenseTracker
    ExpenseTracker(const std::string& file) {
        filename = file;
        loadFromFile();
    }

    void addExpense(const std::string& category, double amount) {
        Expense e;
        e.category=category;
        e.amount=amount;
        expenses.push_back(e);
        saveToFile();
    }

    void viewExpenses() const {
        if(expenses.size()==0){
            std::cout<<"you do not have any expenses"<<"\n";
            return ;
        }
        int num=1;
        for(const auto& s:expenses){
           std::cout << num++ << ". " << s.category << "  " << s.amount << '\n';
        }
    }
    void viewCategoryTotals() const{
        std::unordered_map<std::string, double> m;
        for (const auto& expense : expenses) {
            m[expense.category] += expense.amount;
        }
        if(m.empty()){
            std::cout<<"no expenses to fetch from .";
            return;
        }
        std::cout<<"total expense per category"<<'\n';
        for (const auto& expense : m) {
            std::cout<<expense.first<<" : "<<expense.second<<"\n";
        }
    }
    void deleteExpense() {
    if (expenses.empty()) {
        std::cout << "No data to delete.\n";
        return;
    }

    viewExpenses();
    std::cout << "Enter the number you want to delete: ";

    int del;
    if (!(std::cin >> del)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a valid number.\n";
        return;
    }

    if (del < 1 || static_cast<size_t>(del) > expenses.size()) {
        std::cout << "Invalid expense number.\n";
        return;
    }

    expenses.erase(expenses.begin() + (del - 1));
    saveToFile();
    std::cout << "Expense deleted.\n";
}
};
ExpenseTracker tracker("expenses.txt");
int main(){
while (true) {
    int choice;
    std::cout << "\n == Expense Tracker == \n";
    std::cout << "1. Add expense\n";
    std::cout << "2. View all expenses\n";
    std::cout << "3. View category wise\n";
    std::cout << "4. Delete an expense\n";
    std::cout << "5. Quit\n";

    if (!(std::cin >> choice)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a valid number.\n";
        continue;
    }

    if (choice == 1) {
        std::string category;
        double amount;
        std::cout << "Enter category and amount: ";
        if (!(std::cin >> category >> amount)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a category and a valid number.\n";
            continue;
        }
        tracker.addExpense(category, amount);
    }
    else if (choice == 2) {
        tracker.viewExpenses();
    }
    else if (choice == 3) {
        tracker.viewCategoryTotals();
    }
    else if (choice == 4) {
        tracker.deleteExpense();
    }
    else if (choice == 5) {
        return 0;
    }
    else {
        std::cout << "Invalid choice, please enter again.\n";
    }
}
}
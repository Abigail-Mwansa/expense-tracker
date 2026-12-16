#include<iostream>
#include<vector>
#include<string>
#include<fstream>
using namespace std;

//Structure for storing expense information
struct Expense{
    
    int id;
    string description;
    double amount ;
    string category;
    string date;
};

//Function to add an expense
void addExpense(vector<Expense>&expenses){
    Expense e;
    cout<<"Enter expense ID:";
    cin>>e.id;
    cin.ignore();
    cout<<"Enter Description:";
    getline(cin, e.description);
    cout<<"Enter amount: ";
    cin>>e.amount;

    cin.ignore();
    cout<<"Enter category (Food, Transport, Education, other): ";
    getline(cin, e.category);
    cout<<" Enter date: ";
    getline(cin, e.date);

    expenses.push_back(e);
    
    cout<<"Expense added successfully!"<<endl;
}

//Function to display expenses

void viewExpenses(vector<Expense>&expenses){
    if(expenses.size() == 0){
        cout<<"No expenses recorded."<<endl;
    }
    else{
        for(int i = 0; i < expenses.size(); i++){
            cout<<"\nExpenses ID: "<<expenses[i].id<<endl;
            cout<<"Description: "<<expenses[i].description<<endl;
            cout<<"Amount: K"<<expenses[i].amount<<endl;
            cout<<"Category: "<<expenses[i].category<<endl;
            cout<<"Date: "<<expenses[i].date<<endl;
        }
    }
}

//Function to calculate total expenses
void calculateTotal(vector<Expense>&expenses){
    double total = 0;
    for (int i = 0; i <expenses.size();i++){
        total = total + expenses[i].amount;
    }
    cout<<"Total expenses: K"<<total<<endl;
}

//Functions to edit an expense
void editExpense(vector<Expense>&expenses){
    int searchID;
    int found = 0;
    cout<<"Enter the ID of the expense to edit: ";
    cin>> searchID;

    for(int i = 0;i<=expenses.size(); i++){
        if(expenses[i].id == searchID){
            cout<<"Enter new description: ";
            cin.ignore();
            getline(cin,expenses[i].description);
            cout<<"Enter new amount: ";
            cin>>expenses[i].amount;

            cin.ignore();
            cout<<"Enter new category: ";
            getline(cin, expenses[i].category);
            cout<<"Enter new date: ";
            getline(cin,expenses[i].date);

            cout<<"Expense updated successfully!"<<endl;

            found = 1;
            break;
        }
    }
    if(found == 0) {
        cout<<"Expense ID not found!"<<endl;
    }
}

//Function to delete an expense

void deleteExpense(vector<Expense>&expenses){
    int searchID;
    int found = 0;

    cout<<"Enter the ID of the expense to delete: ";
    cin>>searchID;

    for(int i = 0; i< expenses.size();i++){
        if(expenses[i].id == searchID){
            for(int j = i;j<expenses.size() - 1; j++){
                expenses[j] = expenses[j + 1];

            }

            expenses.pop_back();
            cout<<"Expense deleted successfully!" <<endl;

            found = 1;
            break;
        }
    }
   if (found == 0){
    cout<<"Expense ID not found!"<<endl;
   } 
}

//NEW FEATURE : Expense category summary

void categorySummary(vector<Expense>&expenses){
    double foodTotal = 0;
    double transportTotal = 0;
    double educationTotal = 0;
    double otherTotal = 0;
    double overallTotal = 0;

    if(expenses.size() == 0 ){
        cout<<"\n No Expenses available for the report."<<endl;
    }
    else {
        for(int i = 0;i<expenses.size();i++){
            if(expenses[i].category == "Food"){
                foodTotal = foodTotal + expenses[i].amount;
            }
            else if(expenses[i].category == "Transport"){
                transportTotal =  transportTotal + expenses[i].amount ;
            }  else if(expenses[i].category == "Education"){
                educationTotal = educationTotal + expenses[i].amount;

            }
            else{
                otherTotal = otherTotal + expenses[i].amount;
            }
            overallTotal = overallTotal + expenses[i].amount;
        }

        cout<<" \n=========EXPENSE REPORT=============="<<endl;

        cout<<"\nFood expenses: K"<<foodTotal <<endl;
        cout<<"\nTransport expenses: K"<<transportTotal <<endl;
        cout<<"\nEducation expenses: K"<<educationTotal <<endl;
        cout<<"\nOther expenses: K"<<otherTotal <<endl;

        cout<<"-----------------------------------------------"<<endl;
        cout<<"====================================================="<<endl;
    }
}

//FUNCTION THAT SAVES EXPENSES
void saveExpenses(vector<Expense>&expenses){
    ofstream file("expenses.txt");
    for(int i = 0;i<expenses.size();i++){
        file<<expenses[i].id<<endl;
        file<<expenses[i].description<<endl;
        file<<expenses[i].amount<<endl;
        file<<expenses[i].category<<endl;
        file<<expenses[i].date<<endl;
    }
    file.close();
    cout<<"Expenses saved successfully!"<<endl;
}

//FUNCTIONS TO LOAD EXPENSES
void loadExpenses(vector<Expense>&expenses){
    ifstream file("expenses.txt");
    Expense e;
    while(file >>e.id){
        file.ignore();
        getline(file, e.description);
        file >> e.amount;
        file.ignore();
        getline(file, e.category);
        getline(file, e.date);
        expenses.push_back(e);
    }
    file.close();
}
//function for searching expense by id
void searchExpense(vector<Expense>&expenses){
    int searchID;
    int found = 0;

    cout<<"Enter expense to search: ";
    cin>>searchID;

    for(int i = 0;i< expenses.size(); i++){
        if(expenses[i].id == searchID){
            cout<<"\n Expense Found!"<<endl;
            cout<<"ID: "<<expenses[i].id<<endl;
            cout<<"Description: "<<expenses[i].description<<endl;
            cout<<"Amount: "<<expenses[i].amount<<endl;
            cout<<"Category: "<<expenses[i].category<<endl;
            cout<<"Date: "<<expenses[i].date<<endl;

            found = 1;
            break;
        }
    }
    if(found == 0){
        cout<<"\n Expense not found."<<endl;
    }
}
//function for finding an expense by category
void searchByCategory(vector<Expense>&expenses){
    string searchCategory;
    int found = 0;

    cin.ignore();
    cout<<"\nEnter Category: ";
    cin>>searchCategory;

    for(int i = 0;i< expenses.size();i++){
        if(expenses[i].category == searchCategory){
            cout<<"\nDescription: "<<expenses[i].description<<endl;
            cout<<"Amount: "<<expenses[i].amount<<endl;
            cout<<"Date: "<<expenses[i].date<<endl;

            found = 1;
        }
    }
    if(found == 0){
        cout<<"\nNo expenses found in this category!"<<endl;
    }

}
//function for searching by date
void searchByDate(vector<Expense>&expenses){
    string searchDate;
    int found = 0;
    cout<<"\nEnter the date: ";
    cin>>searchDate;
    for(int i = 0;i<expenses.size();i++){
        if(expenses[i].date == searchDate){
            cout<<"\nDescription: "<<expenses[i].description<<endl;
            cout<<"Amount: "<<expenses[i].amount<<endl;
            cout<<"Category: "<<expenses[i].category<<endl;

            found = 1;
        }
    }
    if(found == 0){
        cout<<"No expense found for this date!"<<endl;
    }
}


//FUNCTION FOR SORTING EXPENSES
void sortExpenses(vector<Expense>expenses){
    int choice;
    cout<<"\n====SORT EXPENSES===="<<endl;
    cout<<"1.Sort Amount(Ascending)"<<endl;
    cout<<"1.Sort Amount(Descending)"<<endl;
    cout<<"1.Sort Amount by Date"<<endl;
    cout<<"Enter your choice: ";
    cin>>choice;

    for(int i=0;i<expenses.size()-1;i++){
        for(int j=0;j<expenses.size()-i-1;j++){
            if(choice ==1 && expenses[j].amount > expenses[j + 1].amount){
                Expense temp = expenses[j];
                expenses[j] = expenses[j + 1];
                expenses[j + 1] = temp;
            }
            else if(choice == 2 && expenses[j].amount < expenses[j + 1].amount){
                Expense temp = expenses[j];
                expenses[j] = expenses[j + 1];
                expenses[j + 1] = temp;

            }
            else if(choice == 3 && expenses[j].date >expenses[j + 1].date){
                Expense temp = expenses[j];
                expenses[j] = expenses[j + 1];
                expenses[j + 1] = temp;
            }
        } 

    }
    if(choice >= 1 && choice <= 3){
        cout<<"\nExpenses sorted successfully!"<<endl;

        viewExpenses(expenses);
    }
    else {
        cout<<"\nInvalid Choice.Try Again!"<<endl;
    }
}

void expenseReport(vector<Expense>&expenses){
    if(expenses.size() == 0){
        cout<<"\nNo expenses available for reporting!"<<endl;
    }
    double total = 0;
    double highest = expenses[0].amount;
    double lowest = expenses[0].amount;

    for(int i = 0;i<expenses.size();i++){
        total = total + expenses[i].amount;
        if(expenses[i].amount > highest){
            highest = expenses[i].amount;
        }
        if(expenses[i].amount < lowest){
            lowest = expenses[i].amount;
        }
    }
    double average = total/expenses.size();

    cout<<"\n---------EXPENSE REPORT------------"<<endl;
    cout<<"Total Expenses: "<<total<<endl;
    cout<<"Average Expenses: "<<average<<endl;
    cout<<"Highest Expenses: "<<highest<<endl;
    cout<<"Lowest Expenses: "<<lowest<<endl;
}

double budget = 0;
void setBudget(double &budget){
    cout<<"Enter your spending budget: ";
    cin>>budget;

    if(budget <= 0){
        cout<<"Invalid valid! Enter amount greater than zero."<<endl;
        budget = 0;
    }else{
        cout<<"Budget set successfully!"<<endl;
    }
}
//function to check spending
void checkBudget(vector<Expense>expenses, double budget){
    if(budget <=0){
        cout<<"\nPlease set your budget first!"<<endl;
    }
    double total = 0;
    for(int i = 0;i<expenses.size();i++){
        total = total + expenses[i].amount;

    }
    cout<<"\n---------THE BUDGET REPORT-------"<<endl;
    cout<<"Your Budget: "<<budget<<endl;
    cout<<"Total Spending: "<<total<<endl;
    if(total > budget){
        cout<<"WARNING: You have exceeded your budget!"<<endl;
        cout<<"Amount exceeded: "<<total - budget<<endl;
    } else
    {
        cout<<"Remaining Budget: "<<budget - total<<endl;
    }
}
//function to save the budget to a file
void saveBudget(double budget){
    ofstream file("budget.txt");

    if(file.is_open()){
       file<<budget;
       file.close();

       cout<<"\nBudget Saved Successfully!"<<endl;
    }
    else{
        cout<<"\nUnable to save budget!"<<endl;
    }
}
//Function for retrieving the saved budget
void loadBudget(double& budget){
    ifstream file("budget.txt");
    if(file.is_open()){
        file>>budget;
        file.close();

        cout<<"\nBudget Loaded Successfully!"<<endl;
    }
    else{
        budget = 0;
    }
}
void monthlyExpenseReport(vector<Expense>&expenses){
    string searchMonth;
    double total = 0;
    int count = 0;

    cout<<"\nEnter month(YYYY-MM): ";
    cin>>searchMonth;

    for(int i = 0; i<expenses.size();i++){
        if(expenses[i].date.substr(0, 7) == searchMonth){
            total += expenses[i].amount;
            count++;

            cout<<"\nDescription: "<<expenses[i].description;
            cout<<"\nAmount: "<<expenses[i].amount;
            cout<<"\nCategory: "<<expenses[i].category;
            cout<<"\nDate: "<<expenses[i].date;
        }
    }
    if(count == 0){
        cout<<"\nNo expenses found for this month."<<endl;
    }
    else
    {
        cout<<"\n--------MONTHLY EXPENSE REPORT-----";
        cout<<"\nMonth: "<<searchMonth;
        cout<<"\nNumber of expenses: "<<count;
        cout<<"\nTotal Monthly spending: "<<total<<endl;
    }
}

//MAIN FUNCTION
int main(){
   // vector<Expense> expenses;
    cout<<"=====EXPENSE TRACKER===== "<<endl;
    vector<Expense> expenses;
    loadExpenses(expenses);
    loadBudget(budget);
    int choice;
     do{
        cout<<"\n====EXPENSE TRACKER===="<<endl;
        cout<<"1. Add Expense"<<endl;
        cout<<"2. View Expense"<<endl;
        cout<<"3. Calculate Total"<<endl;
        cout<<"4. Edit Expense"<<endl;
        cout<<"5. Delete Expense"<<endl;
        cout<<"6. Expense Reports"<<endl;
        cout<<"7. Load Expenses"<<endl; 
        cout<<"8. Search Expense By ID"<<endl;
        cout<<"9. Search Expense By Category"<<endl;
        cout<<"10. Search Expense By Date"<<endl;
        cout<<"11. Sort Expenses"<<endl; 
        cout<<"12. Expense Statistics and Report"<<endl;
        cout<<"13. Set Budget"<<endl; 
        cout<<"14. Check Budget"<<endl;
        cout<<"15. Monthly Expense Report"<<endl;
        cout<<"16. Exit"<<endl;
        cout<<"Enter Your Choice: "<<endl;
        cin>>choice;

        switch(choice){
            case 1: addExpense(expenses);
            break;
            case 2: viewExpenses(expenses);
            break;   
            case 3: calculateTotal(expenses);
            break;
            case 4: editExpense(expenses);
            break;
            case 5: deleteExpense(expenses);
            break;
            case 6: categorySummary(expenses);
            break;
            case 7: searchExpense(expenses);
            break;
            case 8: searchByCategory(expenses);
            break;
            case 9: searchByDate(expenses);
            break;
            case 10: sortExpenses(expenses);
            break;
            case 11: expenseReport(expenses);
            break;
            case 12: setBudget(budget);
                    /* saveBudget(budget);
            break;*/
            case 13: saveBudget(budget);
            break;
            case 14: checkBudget(expenses, budget);
            break;
            case 15: monthlyExpenseReport(expenses);
            break;
            case 16: saveExpenses(expenses);
                     saveBudget(budget);
            case 17: cout<<"Exiting Expense Tracker..."<<endl;
            break;
            default:cout<<"Invalid choice!"<<endl; 
            

        }
     }while(choice !=17);
    
    return 0;
}

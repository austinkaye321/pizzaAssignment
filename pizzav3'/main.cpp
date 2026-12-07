/* PizzaV3 made by Austin Craven on 11/18/26
* no ai was used
*/

#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

static void printBanner();
static int calcSlicesNeeded(int guests, int slicesPerGuest);
static int calcPizzasNeeded(int slicesNeeded);
static double calcSubTotal(int pizzas, double pricePerPizza);
static double calcGST(double subTotal);
static double calcCostPerGuest(double total, int guests);
static void printMoneyLine(const string& label, double amount);
static int findCheapest(const double quotes[]);
static double calcAverageQuote(const double quotes[]);
static void printQuotes(string shops[], double quotes[]);
static double applyCoupon(const double& subtotal, double couponPercent);
static bool isWithinBudget(double total, double budget);

constexpr int SHOPS = 3;

int main () {
    string partyName;
    int numGuests;
    int slicesPerGuest;
    double coupon;
    double budget;

    string shopNames[3] = {"Craven Deez Slices", "pizza note", "Trattoria Trussardi"};
    double quotes[SHOPS] = {};

    cout << fixed << setprecision(2);
    cout << "Name your party: " << endl;
    getline(cin, partyName);
    cout << "How many people are in your party?" << endl;
    cin >> numGuests;
    cout << "How many slices is each person eating?" << endl;
    cin >> slicesPerGuest;

    cout << "How much does pizza cost at " << shopNames[0] << "?" << endl;
    cin >> quotes[0];
    cout << "How much does pizza cost at " << shopNames[1] << "?" << endl;
    cin >> quotes[1];
    cout << "How much does pizza cost at " << shopNames[2] << "?" << endl;
    cin >> quotes[2];
    cout << "Coupon (% off, 0 if none): " << endl;
    cin >> coupon;
    cout << "What is your budget? " << endl;
    cin >> budget;

    const double averageQuote = calcAverageQuote(quotes);
    const int cheapest = findCheapest(quotes);
    const int slicesNeeded = calcSlicesNeeded(numGuests, slicesPerGuest);
    const int pizzasNeeded = calcPizzasNeeded(slicesNeeded);
    const double subtotal = calcSubTotal(pizzasNeeded, quotes[cheapest]);

    printBanner();
    cout << "Party: " << partyName << endl;
    cout << "Guests: " << numGuests << endl;
    cout << "Slices needed: " << slicesNeeded << endl;
    cout << "Pizzas to order: " << pizzasNeeded << endl;
    cout << "==============================" << endl;
    printQuotes(shopNames, quotes);
    cout << "Average: $" << averageQuote << endl;
    cout << "Cheapest: " << shopNames[cheapest] << endl;
    cout << "==============================" << endl;
    printMoneyLine("Subtotal", subtotal);
    if (coupon != 0) {
        const double newTotal = applyCoupon(subtotal, coupon);
        cout << "After coupon: $" << newTotal << endl;
        const double gst = calcGST(newTotal);
        const double GSTtotal = newTotal + gst;
        printMoneyLine("Total", GSTtotal);
        printMoneyLine("GST", gst);
        const double pricePerGuest = calcCostPerGuest(GSTtotal, numGuests);
        printMoneyLine("Per Guest", pricePerGuest);

    } else {
        const double gst = calcGST(subtotal);
        const double total = subtotal + gst;
        printMoneyLine("Total", total);
        const double GSTtotal = total + gst;
        printMoneyLine("Total", GSTtotal);
        printMoneyLine("GST", gst);
        const double pricePerGuest = calcCostPerGuest(GSTtotal, numGuests);
        printMoneyLine("Per Guest", pricePerGuest);
    }
    cout << "==============================" << endl;
    cout << "Budget: $" << budget << endl;
    if (isWithinBudget(subtotal, budget) == true) {
        cout << "you can pay for this employed queen" << endl;
    } else {
        cout << "GET A J*B!!!!!!!!!" << endl;
    }
    cout << "==============================" << endl;
}

/* printBanner prints the header for the receipt
 * no inputs and no outputs
*/
void printBanner() {
    cout << "==============================" << endl;
    cout << "     PIZZA PARTY PLANNER" << endl;
    cout << "==============================" << endl;
}

/* calcSlicesNeeded calculates the total number of slices required
 * takes in the number of guests and the slices eaten per guest
 * outputs total slices
*/
int calcSlicesNeeded(const int guests, const int slicesPerGuest) {
    const int totalSlices = slicesPerGuest * guests;
    return totalSlices;
}

/* calcPizzasNeeded calculates the total number of pizzas needed
 * takes in the number of slices
 * outputs total pizzas
*/
int calcPizzasNeeded(const int slicesNeeded) {
    constexpr double SLICES = 8.0;
    const double totalPizza = ceil(slicesNeeded / SLICES);
    return static_cast<int>(totalPizza);
}

/* calcSubTotal calculates the subtotal(before tax) of the pizzas
 * takes in the number of pizzas and the price per pizza
 * outputs the subtotal
*/
double calcSubTotal(const int pizzas, const double pricePerPizza) {
    const double subtotal = (pizzas * pricePerPizza);
    return subtotal;
}

/* calcGST calculates the tax
 * takes in the total
 * outputs the dollar amount of tax
*/
double calcGST(const double subTotal) {
    constexpr double TAX = 0.05;
    double GST = subTotal * TAX;
    return GST;
}

/* calcCostPerGuest calculates the cost per each person there
 * it takes in the total and the number of guests
 * outputs the cost per person
*/
double calcCostPerGuest(const double total, const int guests) {
    const double costPerPerson = total / guests;
    return costPerPerson;
}

/* printMoneyLine prints the cost lines of the receipt
 * no inputs and no outputs
*/
void printMoneyLine(const string& label, const double amount) {
    cout << label << ": $" << amount << endl;
}

/* findCheapest finds the cheapest out of all of the pizza shops
 * inputs the quotes from the shops
 * outputs the cheapest
*/
int findCheapest(const double quotes[]) {
    if (quotes[0] < quotes[1]) {
        if (quotes[0] < quotes[2]) {
            return 0;
        }
        return 2;
    }

    if (quotes[1] < quotes[2]) {
        if (quotes[1] < quotes[0]) {
            return 1;
        }
        return 0;
    }

    if (quotes[2] < quotes[0]) {
        if (quotes[2] < quotes[1]) {
            return 2;
        }
        return 1;
    }
    else return 3;
}

/* calcAverageQuote calcs the average quote
 * short for calculate just using slang
 * inputs the quotes
 * outputs the average
*/
static double calcAverageQuote(const double quotes[]) {
    const double total = quotes[0] + quotes[1] + quotes [2];
    const double average = total / 3;
    return average;
}

/* printQuotes prints the quotes from the pizza shops
 * inputs the shops and their quotes
 * outputs NOTHING
*/
void printQuotes(string shops[], double quotes[]) {
    cout << shops[0] << ": $" << quotes[0] << endl;
    cout << shops[1] << ": $" << quotes[1] << endl;
    cout << shops[2] << ": $" << quotes[2] << endl;
}

/* applyCoupon applies the coupon to the total
 * inputs the subtotal and the value of the coupon
 * outputs the new total
*/
static double applyCoupon(const double &subtotal, const double couponPercent) {
    if (couponPercent != 0) {
        double percent = couponPercent / 100;
        const double coupon = percent * subtotal;
        const double total = subtotal - coupon;
        return total;
    } else return 0;
}

/* isWithinBudget calculates whether or not the set budget is enough for the pizza
 * inputs the total and the budget
 * outputs the true/false value
*/
bool isWithinBudget(const double total, const double budget) {
    if (total < budget) {
        return true;
    } else {
        return false;
    }
}
// All Amin operations 
#include <iostream>
#include <string>
#include <mysql.h>
#include <limits>
#include <cstring>
#include <iomanip>
#include <cstdlib>

using namespace std;

// =====================================================
// INPUT FUNCTIONS
// =====================================================

string getLineInput(string message)
{
    string value;
    cout << message;
    getline(cin, value);
    return value;
}

int getIntInput(string message)
{
    string input;
    int value;

    while (true)
    {
        input = getLineInput(message);

        try
        {
            size_t pos;
            value = stoi(input, &pos);

            if (pos == input.length())
                return value;
        }
        catch (...)
        {
        }

        cout << "Please enter a valid number!" << endl;
    }
}

double getDoubleInput(string message)
{
    string input;
    double value;

    while (true)
    {
        input = getLineInput(message);

        try
        {
            size_t pos;
            value = stod(input, &pos);

            if (pos == input.length() && value > 0)
                return value;
        }
        catch (...)
        {
        }

        cout << "Please enter a valid positive amount!" << endl;
    }
}


// =====================================================
// ADMIN SIGNUP
// =====================================================

bool signupAdmin(MYSQL* conn)
{
    string username, password;

    cout << "\nEnter Username: ";
    getline(cin, username);

    cout << "Enter Password: ";
    getline(cin, password);

    const char* query =
        "INSERT INTO shop_owner (username, password) VALUES (?, ?)";

    MYSQL_STMT* stmt = mysql_stmt_init(conn);

    if (stmt == NULL)
    {
        cout << "Statement initialization failed!" << endl;
        return false;
    }

    if (mysql_stmt_prepare(stmt, query, strlen(query)) != 0)
    {
        cout << "Query Error: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return false;
    }

    MYSQL_BIND params[2] = {};

    unsigned long usernameLength = username.length();
    unsigned long passwordLength = password.length();

    params[0].buffer_type = MYSQL_TYPE_STRING;
    params[0].buffer = (void*)username.c_str();
    params[0].buffer_length = usernameLength;
    params[0].length = &usernameLength;

    params[1].buffer_type = MYSQL_TYPE_STRING;
    params[1].buffer = (void*)password.c_str();
    params[1].buffer_length = passwordLength;
    params[1].length = &passwordLength;

    if (mysql_stmt_bind_param(stmt, params) != 0)
    {
        cout << "Binding Error: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return false;
    }

    if (mysql_stmt_execute(stmt) != 0)
    {
        if (mysql_stmt_errno(stmt) == 1062)
            cout << "This username already exists!" << endl;
        else
            cout << "Signup Error: " << mysql_stmt_error(stmt) << endl;

        mysql_stmt_close(stmt);
        return false;
    }

    cout << "\nAdmin Signup Successfully!" << endl;

    mysql_stmt_close(stmt);
    return true;
}


// =====================================================
// ADMIN LOGIN
// =====================================================

bool loginAdmin(MYSQL* conn)
{
    string username, password;

    cout << "\nEnter Username: ";
    getline(cin, username);

    cout << "Enter Password: ";
    getline(cin, password);

    const char* query =
        "SELECT owner_id FROM shop_owner WHERE username = ? AND password = ?";

    MYSQL_STMT* stmt = mysql_stmt_init(conn);

    if (stmt == NULL)
    {
        cout << "Statement initialization failed!" << endl;
        return false;
    }

    if (mysql_stmt_prepare(stmt, query, strlen(query)) != 0)
    {
        cout << "Query Error: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return false;
    }

    MYSQL_BIND params[2] = {};

    unsigned long usernameLength = username.length();
    unsigned long passwordLength = password.length();

    params[0].buffer_type = MYSQL_TYPE_STRING;
    params[0].buffer = (void*)username.c_str();
    params[0].buffer_length = usernameLength;
    params[0].length = &usernameLength;

    params[1].buffer_type = MYSQL_TYPE_STRING;
    params[1].buffer = (void*)password.c_str();
    params[1].buffer_length = passwordLength;
    params[1].length = &passwordLength;

    if (mysql_stmt_bind_param(stmt, params) != 0)
    {
        cout << "Binding Error: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return false;
    }

    if (mysql_stmt_execute(stmt) != 0)
    {
        cout << "Login Error: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return false;
    }

    mysql_stmt_store_result(stmt);

    if (mysql_stmt_num_rows(stmt) == 1)
    {
        cout << "\nLogin Successfully!" << endl;
        cout << "Welcome Admin!" << endl;

        mysql_stmt_close(stmt);
        return true;
    }

    cout << "\nIncorrect Username or Password. Try Again!" << endl;

    mysql_stmt_close(stmt);
    return false;
}


// =====================================================
// COMMON FUNCTION TO DISPLAY MYSQL QUERY RESULTS
// =====================================================

void displayQueryResults(MYSQL* conn, const char* query)
{
    if (mysql_query(conn, query) != 0)
    {
        cout << "Query Error: " << mysql_error(conn) << endl;
        return;
    }

    MYSQL_RES* result = mysql_store_result(conn);

    if (result == NULL)
    {
        cout << "Unable to retrieve records: "
             << mysql_error(conn) << endl;
        return;
    }

    int columns = mysql_num_fields(result);

    MYSQL_FIELD* fields = mysql_fetch_fields(result);

    cout << "\n";

    for (int i = 0; i < columns; i++)
    {
        cout << left << setw(20) << fields[i].name;
    }

    cout << "\n";

    cout << string(columns * 20, '-') << "\n";

    MYSQL_ROW row;

    while ((row = mysql_fetch_row(result)))
    {
        for (int i = 0; i < columns; i++)
        {
            cout << left << setw(20)
                 << (row[i] ? row[i] : "NULL");
        }

        cout << "\n";
    }

    if (mysql_num_rows(result) == 0)
    {
        cout << "No records found!" << endl;
    }

    mysql_free_result(result);
}


// =====================================================
// 1. ADD CAKE
// =====================================================

 
void addCake(MYSQL* conn)
{
    string cakeName, flavor, description;

    double price;
    int availability;

    cout << "\n========== ADD NEW CAKE ==========" << endl;

    cakeName = getLineInput("Enter Cake Name: ");
    flavor = getLineInput("Enter Cake Flavor: ");
    description = getLineInput("Enter Cake Description: ");
    price = getDoubleInput("Enter Price Per Kg: ");
    availability = getIntInput("Enter Available Quantity: ");

    if (availability < 0)
    {
        cout << "\nAvailability cannot be negative!" << endl;
        return;
    }

    const char* query =
        "INSERT INTO cake "
        "(cake_name, flavor, cake_desc, price_per_kg, availability) "
        "VALUES (?, ?, ?, ?, ?)";

    MYSQL_STMT* stmt = mysql_stmt_init(conn);

    if (stmt == NULL)
    {
        cout << "Statement initialization failed!" << endl;
        return;
    }

    if (mysql_stmt_prepare(stmt, query, strlen(query)) != 0)
    {
        cout << "Query Error: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    MYSQL_BIND params[5] = {};

    unsigned long nameLength = cakeName.length();
    unsigned long flavorLength = flavor.length();
    unsigned long descLength = description.length();

    params[0].buffer_type = MYSQL_TYPE_STRING;
    params[0].buffer = (void*)cakeName.c_str();
    params[0].buffer_length = nameLength;
    params[0].length = &nameLength;

    params[1].buffer_type = MYSQL_TYPE_STRING;
    params[1].buffer = (void*)flavor.c_str();
    params[1].buffer_length = flavorLength;
    params[1].length = &flavorLength;

    params[2].buffer_type = MYSQL_TYPE_STRING;
    params[2].buffer = (void*)description.c_str();
    params[2].buffer_length = descLength;
    params[2].length = &descLength;

    params[3].buffer_type = MYSQL_TYPE_DOUBLE;
    params[3].buffer = &price;

    params[4].buffer_type = MYSQL_TYPE_LONG;
    params[4].buffer = &availability;

    if (mysql_stmt_bind_param(stmt, params) != 0)
    {
        cout << "Binding Error: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_execute(stmt) == 0)
    {
        cout << "\nCake Added Successfully!" << endl;
    }
    else
    {
        cout << "Error Adding Cake: "
             << mysql_stmt_error(stmt) << endl;
    }

    mysql_stmt_close(stmt);
}


// =====================================================
// 2. VIEW ALL CAKES
// =====================================================

void viewCakes(MYSQL* conn)
{
    cout << "\n========== AVAILABLE CAKES ==========" << endl;

    const char* query =
        "SELECT cake_id, cake_name, flavor, cake_desc, "
        "price_per_kg, availability "
        "FROM cake ORDER BY cake_id";

    displayQueryResults(conn, query);
}


// =====================================================
// 3. UPDATE CAKE
// =====================================================

 
void updateCake(MYSQL* conn)
{
    int cakeId;
    int availability;

    string cakeName, flavor, description;

    double price;

    cout << "\n========== UPDATE CAKE DETAILS ==========" << endl;

    cakeId = getIntInput("Enter Cake ID to Update: ");

    cakeName = getLineInput("Enter New Cake Name: ");
    flavor = getLineInput("Enter New Flavor: ");
    description = getLineInput("Enter New Description: ");
    price = getDoubleInput("Enter New Price Per Kg: ");

    availability = getIntInput("Enter Available Quantity: ");

    if (availability < 0)
    {
        cout << "Invalid Availability! Quantity cannot be negative." << endl;
        return;
    }

    const char* query =
        "UPDATE cake SET cake_name=?, flavor=?, cake_desc=?, "
        "price_per_kg=?, availability=? WHERE cake_id=?";

    MYSQL_STMT* stmt = mysql_stmt_init(conn);

    if (stmt == NULL)
    {
        cout << "Statement initialization failed!" << endl;
        return;
    }

    if (mysql_stmt_prepare(stmt, query, strlen(query)) != 0)
    {
        cout << "Query Error: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    MYSQL_BIND params[6] = {};

    unsigned long nameLength = cakeName.length();
    unsigned long flavorLength = flavor.length();
    unsigned long descLength = description.length();

    params[0].buffer_type = MYSQL_TYPE_STRING;
    params[0].buffer = (void*)cakeName.c_str();
    params[0].buffer_length = nameLength;
    params[0].length = &nameLength;

    params[1].buffer_type = MYSQL_TYPE_STRING;
    params[1].buffer = (void*)flavor.c_str();
    params[1].buffer_length = flavorLength;
    params[1].length = &flavorLength;

    params[2].buffer_type = MYSQL_TYPE_STRING;
    params[2].buffer = (void*)description.c_str();
    params[2].buffer_length = descLength;
    params[2].length = &descLength;

    params[3].buffer_type = MYSQL_TYPE_DOUBLE;
    params[3].buffer = &price;

    params[4].buffer_type = MYSQL_TYPE_LONG;
    params[4].buffer = &availability;

    params[5].buffer_type = MYSQL_TYPE_LONG;
    params[5].buffer = &cakeId;

    if (mysql_stmt_bind_param(stmt, params) != 0)
    {
        cout << "Binding Error: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_execute(stmt) == 0)
    {
        if (mysql_stmt_affected_rows(stmt) > 0)
            cout << "\nCake Updated Successfully!" << endl;
        else
            cout << "\nCake Not Found or No Changes Made!" << endl;
    }
    else
    {
        cout << "Update Error: " << mysql_stmt_error(stmt) << endl;
    }

    mysql_stmt_close(stmt);
}

// =====================================================
// 4. DELETE CAKE
// =====================================================

void deleteCake(MYSQL* conn)
{
    int cakeId;

    cout << "\n========== DELETE CAKE ==========" << endl;

    cakeId = getIntInput("Enter Cake ID to Delete: ");

    const char* query =
        "DELETE FROM cake WHERE cake_id=?";

    MYSQL_STMT* stmt = mysql_stmt_init(conn);

    if (stmt == NULL)
    {
        cout << "Statement initialization failed!" << endl;
        return;
    }

    if (mysql_stmt_prepare(stmt, query, strlen(query)) != 0)
    {
        cout << "Query Error: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    MYSQL_BIND params[1] = {};

    params[0].buffer_type = MYSQL_TYPE_LONG;
    params[0].buffer = &cakeId;

    if (mysql_stmt_bind_param(stmt, params) != 0)
    {
        cout << "Binding Error: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_execute(stmt) == 0)
    {
        if (mysql_stmt_affected_rows(stmt) > 0)
            cout << "\nCake Deleted Successfully!" << endl;
        else
            cout << "\nCake ID Not Found!" << endl;
    }
    else
    {
        if (mysql_stmt_errno(stmt) == 1451)
        {
            cout << "\nThis cake is already used in customer orders."
                 << "\nIt cannot be deleted because of the database relationship."
                 << "\nUpdate its availability to 0 instead." << endl;
        }
        else
        {
            cout << "Delete Error: " << mysql_stmt_error(stmt) << endl;
        }
    }

    mysql_stmt_close(stmt);
}


// =====================================================
// MANAGE CAKES MENU
// =====================================================

void manageCakes(MYSQL* conn)
{
    int choice;

    while (true)
    {
        cout << "\n========== MANAGE CAKES ==========" << endl;

        cout << "1. Add Cake" << endl;
        cout << "2. View All Cakes" << endl;
        cout << "3. Update Cake" << endl;
        cout << "4. Delete Cake" << endl;
        cout << "0. Back to Admin Menu" << endl;

        choice = getIntInput("\nEnter Choice: ");

        switch (choice)
        {
            case 1:
                addCake(conn);
                break;

            case 2:
                viewCakes(conn);
                break;

            case 3:
                updateCake(conn);
                break;

            case 4:
                deleteCake(conn);
                break;

            case 0:
                return;

            default:
                cout << "\nInvalid Choice!" << endl;
        }
    }
}


// =====================================================
// 5. VIEW CUSTOMER ORDERS
// =====================================================

void viewCustomerOrders(MYSQL* conn)
{
    cout << "\n========== CUSTOMER ORDERS ==========" << endl;

    // const char* query =
    //     "SELECT "
    //     "o.order_id, "
    //     "c.name AS customer_name, "
    //     "c.email, "
    //     "c.phone, "
    //     "o.order_date, "
    //     "o.delivery_address, "
    //     "ca.cake_name, "
    //     "oi.quantity, "
    //     "oi.weight, "
    //     "oi.egg_preference, "
    //     "oi.cake_msg, "
    //     "oi.subtotal, "
    //     "o.total_amount, "
    //     "o.order_status, 1"
    //     // "o.payment_status "
    //     "FROM cake_order o "
    //     "INNER JOIN customer c ON o.customer_id = c.customer_id "
    //     "LEFT JOIN order_items oi ON o.order_id = oi.order_id "
    //     "LEFT JOIN cake ca ON oi.cake_id = ca.cake_id "
    //     "ORDER BY o.order_date DESC, o.order_id";

    const char* query =
    "SELECT "
    "o.order_id, "
    "c.name AS customer_name, "
    "c.email, "
    "c.phone, "
    "o.order_date, "
    "o.delivery_address, "
    "ca.cake_name, "
    "oi.quantity, "
    "oi.weight, "
    "oi.egg_preference, "
    "oi.cake_msg, "
    "oi.subtotal, "
    "o.total_amount, "
    "o.order_status "
    "FROM cake_order o "
    "INNER JOIN customer c ON o.customer_id = c.customer_id "
    "LEFT JOIN order_items oi ON o.order_id = oi.order_id "
    "LEFT JOIN cake ca ON oi.cake_id = ca.cake_id "
    "ORDER BY o.order_date DESC, o.order_id";
    displayQueryResults(conn, query);
}


// =====================================================
// 6. UPDATE CUSTOMER ORDER STATUS
// =====================================================

void updateOrderStatus(MYSQL* conn)
{
    int orderId;
    int choice;

    string status;

    cout << "\n========== UPDATE ORDER STATUS ==========" << endl;

    orderId = getIntInput("Enter Order ID: ");

    cout << "\nSelect New Order Status:" << endl;

    cout << "1. Pending" << endl;
    cout << "2. Preparing" << endl;
    cout << "3. Delivered" << endl;

    choice = getIntInput("\nEnter Choice: ");

    switch (choice)
    {
        case 1:
            status = "Pending";
            break;

        case 2:
            status = "Preparing";
            break;

        case 3:
            status = "Delivered";
            break;

        default:
            cout << "\nInvalid Status Choice!" << endl;
            return;
    }

    const char* query =
        "UPDATE cake_order SET order_status=? WHERE order_id=?";

    MYSQL_STMT* stmt = mysql_stmt_init(conn);

    if (stmt == NULL)
    {
        cout << "Statement initialization failed!" << endl;
        return;
    }

    if (mysql_stmt_prepare(stmt, query, strlen(query)) != 0)
    {
        cout << "Query Error: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    MYSQL_BIND params[2] = {};

    unsigned long statusLength = status.length();

    params[0].buffer_type = MYSQL_TYPE_STRING;
    params[0].buffer = (void*)status.c_str();
    params[0].buffer_length = statusLength;
    params[0].length = &statusLength;

    params[1].buffer_type = MYSQL_TYPE_LONG;
    params[1].buffer = &orderId;

    if (mysql_stmt_bind_param(stmt, params) != 0)
    {
        cout << "Binding Error: " << mysql_stmt_error(stmt) << endl;
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_execute(stmt) == 0)
    {
        if (mysql_stmt_affected_rows(stmt) > 0)
            cout << "\nOrder Status Updated Successfully!" << endl;
        else
            cout << "\nOrder Not Found or Status Already Unchanged!" << endl;
    }
    else
    {
        cout << "Status Update Error: "
             << mysql_stmt_error(stmt) << endl;
    }

    mysql_stmt_close(stmt);
}


// =====================================================
// ADMIN MENU / LOGOUT
// =====================================================

void adminMenu(MYSQL* conn)
{
    int choice;

    while (true)
    {
        cout << "\n========== ADMIN MENU ==========" << endl;

        cout << "1. Manage Cakes" << endl;
        cout << "2. View Customer Orders" << endl;
        cout << "3. Update Order Status" << endl;
        cout << "0. Logout" << endl;

        choice = getIntInput("\nEnter Choice: ");

        switch (choice)
        {
            case 1:
                manageCakes(conn);
                break;

            case 2:
                viewCustomerOrders(conn);
                break;

            case 3:
                updateOrderStatus(conn);
                break;

            case 0:
                cout << "\nAdmin Logged Out Successfully!" << endl;
                return;

            default:
                cout << "\nInvalid Choice! Try Again." << endl;
        }
    }
}

// =====================================================
// ADMIN PANEL ENTRY (called from main.cpp)
// =====================================================

void adminPanel(MYSQL* conn)
{
    int choice;

    while (true)
    {
        cout << "\n========== ADMIN PANEL ==========" << endl;
        cout << "1. Admin Signup" << endl;
        cout << "2. Admin Login" << endl;
        cout << "0. Back to Home Page" << endl;

        choice = getIntInput("\nEnter Choice: ");

        switch (choice)
        {
            case 1:
                signupAdmin(conn);
                break;

            case 2:
                if (loginAdmin(conn))
                {
                    adminMenu(conn);
                }
                break;

            case 0:
                cout << "\nReturning to Home Page..." << endl;
                return;

            default:
                cout << "\nInvalid Choice! Try Again." << endl;
        }
    }
}

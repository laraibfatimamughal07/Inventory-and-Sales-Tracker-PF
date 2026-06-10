#include<iostream>
#include<fstream>
#include<string>
#include<cctype>
using namespace std;

#define spaces "   "

const int max_products = 1000;
const int max_sales = 2000;

string productID[max_products];
string productName[max_products];
float productPrice[max_products];
int productQuantity[max_products];
int productSalesCount[max_products];
int productCount = 0;

string saleProductID[max_sales];
int saleQuantitySold[max_sales];
float saleTotal[max_sales];
int saleCount = 0;

bool CaseInsensitivity(string arr1, string arr2) {                 //Function to check case insensitivity
	int i = 0, j = 0;
	while (i < arr1.size() && arr1[i] == ' ')
	{
		i++;
	}
	while (j < arr2.size() && arr2[j] == ' ')
	{
		j++;
	}
	while (i < arr1.size() && j < arr2.size())
	{
		if (arr1[i] == ' ' && arr2[j] == ' ')
		{
			i++;
			j++;
			continue;
		}
		if (tolower(arr1[i]) != tolower(arr2[j]))
		{
			return false;
		}
		i++;
		j++;
	}
	while (i < arr1.size() && arr1[i] == ' ')
	{
		i++;
	}
	while (j < arr2.size() && arr2[j] == ' ')
	{
		j++;
	}
	return i == arr1.size() && j == arr2.size();
}

string IDvalidation(string inputID) {                                        //Function to validate the ID . it returns empty string if the ID is wrong.
	string ID = inputID;
	if (ID.length() < 6)
	{
		return "";
	}
	if (ID[0] >= 'a' && ID[0] <= 'z') 
	{
		ID[0] = ID[0] - 32;
	}
	if (ID[1] >= 'a' && ID[1] <= 'z')
	{
		ID[1] = ID[1] - 32;
	}
	bool isValid = true;
	if (!(ID[0] >= 'A' && ID[0] <= 'Z' && ID[1] >= 'A' && ID[1] <= 'Z'))
	{
		isValid = false;
	}
	for (int i = 2; i < 6; i++)
	{
		if (!(ID[i] >= '0' && ID[i] <= '9'))
		{
			isValid = false;
			break;
		}
	}
	return (isValid && ID.length() == 6) ? ID : "";
}

void AddProduct() {                                                                 //Function to add a product 
	string tempID;
	if (productCount >= max_products)
	{
		cout << spaces << "Error: Maximum capacity reached." << endl;
		cout << spaces << "You can not add more products." << endl;
		return;
	}
	do {
		cout << spaces << "The ID pattern is AA1111. Maximum 6 Letters allowed! " << endl;
		cout << spaces << "Enter Product ID: ";
		cin >> tempID;
		string formatID = IDvalidation(tempID);
		if (formatID.empty())
		{
			cout << spaces << "ERROR!!! ID must be exactly 6 characters: 2 letters + 4 digits" << endl;
			cout << spaces << "Example: AB1234" << endl;
			continue;
		}
		tempID = formatID;
		bool exists = false;
		for (int i = 0; i < productCount; i++)
		{
			if (productID[i] == tempID)
			{
				exists = true;
				cout << spaces << "This ID already Exists!!! Enter a new ID again.";         //check if the ID already exists.
				break;
			}
		}
		if (!exists)
		{
			break;
		}
	} while (true);
	productID[productCount] = tempID;                              //if ID does not exists a new ID is formed
	cout << spaces << "Enter Product Name: ";                                            //input product name
	cin.ignore();
	cout << spaces;
	getline(cin, productName[productCount]);
	cout << spaces << "Enter Product Price: ";
	cin >> productPrice[productCount];                                                 //input product price
	while (!cin) { 
		cout << spaces << "Please enter an integer!!!" << endl;
		cout << spaces << "Please enter a valid Product price: ";
		cin.clear();
		cin.ignore(numeric_limits<int>::max(), '\n');
		cin >> productPrice[productCount];
	}
	while (productPrice[productCount] < 1)
	{
		cout << spaces << "ERROR!!! Price cannot be zero/negative!" << endl;
		cout << spaces << "Please enter a valid Product price: ";
		cin >> productPrice[productCount];
	}
	cout << spaces << "Enter Product Quantity: ";
	cin >> productQuantity[productCount];                                             //input product quantity
	while (!cin) {
		cout << spaces << "Please enter an integer!!!" << endl;
		cout << spaces << "Please enter a valid Product Quantity: ";
		cin.clear();
		cin.ignore(numeric_limits<int>::max(), '\n');
		cin >> productQuantity[productCount];
	}
	while (productQuantity[productCount] < 0)
	{
		cout << spaces << "ERROR!!! Quantity cannot be negative!" << endl;
		cout << spaces << "Please enter a valid Product quantity: ";
		cin >> productQuantity[productCount];
	}
	productCount++;
	cout << spaces << "Product added successfully!" << endl;
}

void UpdateProduct() {                                                       //Function to update a product
	if (productCount == 0)
	{
		cout << endl << spaces << "No products available to update. Sorry." << endl;
		return;
	}
	string ID;
	int index = -1;
	do {
		cout << endl << spaces << "Enter product ID to update: ";
		cin >> ID;
		string formatID = IDvalidation(ID);
		if (formatID.empty())
		{
			cout << spaces << "ERROR!!! Invalid ID format!" << endl;
			cout << spaces << "ID must be exactly 6 characters: 2 letters + 4 digits" << endl;
			cout << spaces << "Example: AB1234" << endl;
		}
		ID = formatID;
		index = -1;
		for (int i = 0; i < productCount; i++)
		{
			if (productID[i] == ID)
			{
				index = i;
				break;
			}
		}
		if (index == -1)
		{
			cout << spaces << "Sorry!!! Product not found." << endl;    //to check if the ID exists because you can not update a product without its existance
			cout << spaces << "please enter a valid ID!!" << endl;
		}
	} while (index == -1);	

		cout << spaces << "What do you want to update?" << endl;           //choice to either update price or quantity
		cout << spaces << "1. Price " << endl;
		cout << spaces << "2. Quantity " << endl;
		int choice;
		cout << spaces;
		cin >> choice;
		if (choice == 1)                                                           //update by price
		{
			cout << spaces << "Enter new price: ";
			cin >> productPrice[index];
			while (!cin) {
				cout << spaces << "Please enter an integer" << endl;
				cout << spaces << "Please enter a valid Product price: ";
				cin.clear();
				cin.ignore(numeric_limits<int>::max(), '\n');
				cin >> productPrice[index];
			}
			while (productPrice[index] < 0)
			{
				cout << spaces << "ERROR!!! Price cannot be negative! " << endl;
				cout << spaces << "Please enter a valid Product price: ";
				cin >> productPrice[index];
			}
			cout << spaces << "Product Price Updated Successfully!!! " << endl;
		}
		else if (choice == 2)                                                    //update by quantity                  
		{
			cout << spaces << "Enter new quantity: ";
			cin >> productQuantity[index];
			while (!cin) {
				cout << spaces << "Please enter an integer!!!" << endl;
				cout << spaces << "Please enter a valid Product Quantity: ";
				cin.clear();
				cin.ignore(numeric_limits<int>::max(), '\n');
				cin >> productQuantity[index];
			}
			while (productQuantity[index] < 0)
			{
				cout << spaces << "ERROR!!! Quantity cannot be negative! " << endl;
				cout << spaces << "Please enter a valid Product Quantity: ";
				cin >> productQuantity[index];
			}
			cout << spaces << "Product Quantity Updated Successfully!!! " << endl;
		}
		else {
			cout << spaces << "INVALID INPUT CHOICE!!!" << endl;
		}
}

void DeleteProduct() {                                                    //Function to delete a product
	if (productCount == 0)
	{
		cout << spaces << "No products available to delete." << endl;
		return;
	}
	else
	{
		string deleteID;
		int index = -1;
		do {
			cout << spaces << "Enter product ID to delete: ";
			cin >> deleteID;
			string formatID = IDvalidation(deleteID);
			if (formatID.empty())
			{
				cout << spaces << "ERROR!!! Invalid ID format!" << endl;
				cout << spaces << "ID must be exactly 6 characters: 2 letters + 4 digits" << endl;
				cout << spaces << "Example: AB1234" << endl;
			}
			deleteID = formatID;
			index = -1;
			for (int i = 0; i < productCount; i++)
			{
				if (productID[i] == deleteID)
				{
					index = i;
					break;
				}
			}
			if (index == -1)                                          //to check if the ID even exists
			{
				cout << spaces << "Sorry!!! Product Not Found! " << endl;
				cout << spaces << "please enter a valid ID product!!" << endl;

			}
		} while (index == -1);
		if (productSalesCount[index] > 0)
			cout << spaces << "WARNING!!!" << endl << spaces << "This product has recorded sales.";
		string confirm;
		bool validconfirm = false;
		do {
			cout << spaces << "Are you sure you want to delete? Y or N : ";       //Double confirmation for deleting a product;
			cin >> confirm;
			for (char& ch : confirm)
			{
				ch = tolower(ch);
			}
			if (confirm == "no" || confirm == "n")
			{
				return;
			}
			else if (confirm == "yes" || confirm == "y")
			{
				for (int i = index; i < productCount - 1; i++)
				{
					productID[i] = productID[i + 1];
					productName[i] = productName[i + 1];
					productPrice[i] = productPrice[i + 1];
					productQuantity[i] = productQuantity[i + 1];
					productSalesCount[i] = productSalesCount[i + 1];
				}
				productCount--;
				cout << spaces << "Product Deleted Successfully!";
				validconfirm = true;
				cout << endl;
			}
			else
			{
				cout << spaces << "Invalid Input!!! " << endl;
			}
		} while (!validconfirm);
	}

}

void ViewProduct() {                                              //Function to view the product list
	if (productCount == 0)
	{
		cout << spaces << "Sorry!!! No products available!" << endl;
		return;
	}
	else {
		cout << endl << spaces << "Product List : " << endl;
		for (int i = 0; i < productCount; i++)
		{
			cout << spaces << "Product: " << i + 1 << endl;
			cout << spaces << "ID: " << productID[i] << endl;
			cout << spaces << "Name: " << productName[i] << endl;
			cout << spaces << "Price: " << productPrice[i] << endl;
			cout << spaces << "Quantity: " << productQuantity[i] << endl;
			cout << endl;
		}
	}
}

void SearchProduct() {                                   //Function to search a product either by ID or name
	if (productCount == 0)
	{
		cout << spaces << "No Products Avaliable! ";
		return;
	}
	else
	{
		int choice;
		bool validChoice = false;
		do {
			cout << spaces << "Search by: " << endl;
			cout << spaces << "1. ID " << endl;
			cout << spaces << "2. Name " << endl;
			cout << spaces;
			cin >> choice;
			while (!cin) {
				cout << spaces << "Please enter an integer!!!" << endl;
				cout << spaces << "Please enter a valid  choice (1 or 2 ): ";
				cin.clear();
				cin.ignore(numeric_limits<int>::max(), '\n');
				cin >> choice;
			}
			if (choice == 1 || choice == 2) {
                validChoice = true;
            }
            else {
                cout << spaces << "Invalid Choice! Please enter 1 or 2." << endl;
            }
        } while (!validChoice);

		if (choice == 1)                                              //search by ID
		{
			string ID;
			bool found = false;
			do {
				cout << spaces << "Enter Product ID: ";
				cin >> ID;
				string formatID = IDvalidation(ID);
				if (formatID.empty())
				{
					cout << spaces << "ERROR!!! Invalid ID format!" << endl;
					cout << spaces << "ID must be exactly 6 characters: 2 letters + 4 digits" << endl;
					cout << spaces << "Example: AB1234" << endl;
					cout << spaces << "Please try again!!" << endl;
					continue;
				}
				ID = formatID;
				found = false;
				for (int i = 0; i < productCount; i++)
				{
					if (productID[i] == ID)
					{
						found = true;
						cout << spaces << "Product Found! " << endl;
						cout << spaces << "ID: " << productID[i] << endl;
						cout << spaces << "Name: " << productName[i] << endl;
						cout << spaces << "Price: " << productPrice[i] << endl;
						cout << spaces << "Quantity: " << productQuantity[i] << endl;
						return;
					}
				}
				if (!found)
				{
					cout << spaces << "Sorry!!! Product Not Found!" << endl;
					cout << spaces << "please enter a different product ID!!" << endl;
				}
			} while (!found);
		}
		else if (choice == 2)                                                     //Search by name
		{
			cin.ignore();
			string name;
			cout << spaces << "Enter Product Name: ";
			getline(cin, name);
			bool found = false;
			for (int i = 0; i < productCount; i++)
			{
				if (CaseInsensitivity(productName[i], name))
				{
					found = true;
					cout << spaces << "Product Found! " << endl;
					cout << spaces << "ID: " << productID[i] << endl;
					cout << spaces << "Name: " << productName[i] << endl;
					cout << spaces << "Price: " << productPrice[i] << endl;
					cout << spaces << "Quantity: " << productQuantity[i] << endl;
					return;
				}
			}
			if (!found) {
				cout << spaces << "Sorry!!! Product Not Found!" << endl;
			}
		}
	}
}

void RecordSale() {                                      //Function to record a sale when products are being sold
	if (productCount == 0)
	{
		cout << spaces << "No products available to Sell !!!" << endl;
		return;
	}
	if (saleCount >= max_sales)
	{
		cout << spaces << "Error: Sales Limit reached!" << endl;
		cout << spaces << "You Can not make any more sales." << endl;
		return;
	}
	string ID;
	int quantity;
	int index = -1;
	do {
		cout << spaces << "Enter Product ID to Sell: ";                              //selling products by their unique ID
		cin >> ID;
		string formatID = IDvalidation(ID);
		if (formatID.empty()) {
			cout << spaces << "ERROR!!! Invalid ID format!" << endl;
			cout << spaces << "ID must be exactly 6 characters: 2 letters + 4 digits" << endl;
			cout << spaces << "Example: AB1234" << endl;
		}
		ID = formatID;
		index = -1;
		for (int i = 0; i < productCount; i++)
		{
			if (productID[i] == ID)
			{
				index = i;
				break;
			}
		}
		if (index == -1)
		{
			cout << spaces << "Sorry!! Product not found!" << endl;

		}
	} while (index == -1);
	cout << spaces << "Enter quantity to sell: ";                           //selecting the quantity to sell
	cin >> quantity;
	while (!cin) {
		cout << spaces << "Please enter an integer!!!" << endl;
		cout << spaces << "Please enter a valid Quantity to sell: ";
		cin.clear();
		cin.ignore(numeric_limits<int>::max(), '\n');
		cin >> quantity;
	}
	if (quantity <= 0)
	{
		cout << spaces << "Invalid Quantity!!!" << endl;
		return;
	}
	if (quantity > productQuantity[index])
	{
		cout << spaces << "SORRY!! Not enough stock!" << endl;
		cout << spaces << "Available stock: " << productQuantity[index] << endl;
		return;
	}
	int discount_choice;                                                           //DISCOUNT
	float discount; 
	bool validDiscountChoice = false;                                 //if there is a sale being happening 
	do {
		cout << spaces << "Enter 1 if TO APPPLY discount and 2 if NOT! ";       //the cashier can apply discounts too
		cin >> discount_choice;
		while (!cin) {
			cout << spaces << "Please enter an integer!!!" << endl;
			cout << spaces << "Please enter a valid Discount Choice: ";
			cin.clear();
			cin.ignore(numeric_limits<int>::max(), '\n');
			cin >> discount_choice;
		}
		if (discount_choice == 1)
		{
			cout << spaces << "Enter Discount Percentage: ";
			cin >> discount;
			while (!cin) {
				cout << spaces << "Please enter an integer!!!" << endl;
				cout << spaces << "Please enter a valid Discount Percentage: ";
				cin.clear();
				cin.ignore(numeric_limits<int>::max(), '\n');
				cin >> discount;
			}
			while (discount < 0 || discount >= 100)
			{
				cout << spaces << "Invalid Discount Percentage!!! ";
				cout << spaces << "Enter Again: ";
				cin >> discount;
			}
			validDiscountChoice = true;
		}
		else if (discount_choice == 2)
		{
			discount = 0.0;
			validDiscountChoice = true;
		}
		else {
			cout << spaces << "Please either enter 1 (for discount) or 2 (without discount)" << endl;

		}
	} while (!validDiscountChoice);
	float total = quantity * productPrice[index] * (1 - (discount / 100));
	saleProductID[saleCount] = ID;
	saleQuantitySold[saleCount] = quantity;
	saleTotal[saleCount] = total;
	saleCount++;
	productQuantity[index] -= quantity;
	productSalesCount[index] += quantity;
	cout << spaces << "Sale recorded successfully!!!" << endl;
	cout << spaces << "Total Bill: " << total << endl;
	cout << spaces << "Remaining Stock: " << productQuantity[index] << endl;
	ofstream salesFile("sales.txt", ios::app);                                             //storing changings
	if (salesFile.is_open())
	{
		salesFile << ID << " " << quantity << " " << total << endl;
		salesFile.close();
	}
}


void ViewSales() {                                        //Function to view all the sales made till now
	if (saleCount == 0) {
		cout << spaces << "Sorry!!! No sales recorded yet!" << endl;
		return;
	}
	else {
		cout << spaces << "Sales List" << endl << endl;
		for (int i = 0; i < saleCount; i++)
		{
			cout << spaces << "Sale " << i + 1 << ": " << endl;
			cout << spaces << "Product ID: " << saleProductID[i] << endl;
			cout << spaces << "Quantity Sold: " << saleQuantitySold[i] << endl;
			cout << spaces << "Total Amount: " << saleTotal[i] << endl;
			cout << endl;
		}
	}

}

void ShowTopProduct() {                                  //Function to find out the most selling product
	if (productCount == 0)
	{
		cout << endl << spaces << " Sorry!!! No products available to Show Top Product." << endl;
		return;
	}
	int max = 0;
	for (int i = 0; i < productCount; i++)
	{
		if (productSalesCount[i] > productSalesCount[max])
		{
			max = i;
		}
	}
	if (productSalesCount[max] == 0)
	{
		cout << spaces << "No products sold yet!" << endl;
		return;
	}
	cout << spaces << "Top Selling Products: " << endl;
	for (int i = 0; i < productCount; i++)
	{
		if (productSalesCount[i] == productSalesCount[max])
		{
			cout << spaces << "ID: " << productID[i] << endl;
			cout << spaces << "Name: " << productName[i] << endl;
			cout << spaces << "Sold: " << productSalesCount[i] << endl;
			cout << endl;
		}
	}
}

void ShowTotalRevenue() {                           //Function to show the total revenue generated 
	if (saleCount == 0)
	{
		cout << spaces << "No sales recorded yet." << endl;
		return;
	}
	else {
		double total = 0;
		for (int i = 0; i < saleCount; i++)
		{
			total += saleTotal[i];
		}
		cout << spaces << "Total Revenue Generated: " << total << endl;
	}
}

void sortProducts() {                    //Function to sort products either by price, quantity or sales count
	if (productCount == 0)
	{
		cout << spaces << "Sorry!! No products are available to sort.";
		return;
	}
	else
	{
		int choice;
		cout << spaces << "Sort by: " << endl;
		cout << spaces << "1. Price." << endl;
		cout << spaces << "2. Quantity. " << endl;
		cout << spaces << "3. Sales Count." << endl;
		cout << spaces;
		cin >> choice;
		while (!cin) {
			cout << spaces << "Please enter an integer!!!" << endl;
			cout << spaces << "Please enter a valid Choice: ";
			cin.clear();
			cin.ignore(numeric_limits<int>::max(), '\n');
			cin >> choice;
		}
		while (choice != 1 && choice != 2 && choice != 3)
		{
			cout << spaces << "Invalid Input! Please choose from the top choices: ";
			cin >> choice;
		}
		string tempID[max_products];
		string tempName[max_products];
		float tempPrice[max_products];
		int tempQuantity[max_products];
		int tempSales[max_products];
		for (int i = 0; i < productCount; i++)
		{
			tempID[i] = productID[i];
			tempName[i] = productName[i];
			tempPrice[i] = productPrice[i];
			tempQuantity[i] = productQuantity[i];
			tempSales[i] = productSalesCount[i];


		}
		for (int i = 0; i < productCount - 1; i++)
		{
			for (int j = 0; j < productCount - i - 1; j++)
			{
				if (choice == 1)                                                       //sorting by price
				{
					if (tempPrice[j] > tempPrice[j + 1])
					{
						swap(tempID[j], tempID[j + 1]);
						swap(tempName[j], tempName[j + 1]);
						swap(tempPrice[j], tempPrice[j + 1]);
						swap(tempQuantity[j], tempQuantity[j + 1]);
						swap(tempSales[j], tempSales[j + 1]);
					}
				}
				else if (choice == 2)                                               //sorting by quantity
				{
					if (tempQuantity[j] > tempQuantity[j + 1])
					{
						swap(tempID[j], tempID[j + 1]);
						swap(tempName[j], tempName[j + 1]);
						swap(tempPrice[j], tempPrice[j + 1]);
						swap(tempQuantity[j], tempQuantity[j + 1]);
						swap(tempSales[j], tempSales[j + 1]);
					}
				}
				else if (choice == 3)                                               //sorting by sales count
				{
					if (tempSales[j] < tempSales[j + 1])
					{
						swap(tempID[j], tempID[j + 1]);
						swap(tempName[j], tempName[j + 1]);
						swap(tempPrice[j], tempPrice[j + 1]);
						swap(tempQuantity[j], tempQuantity[j + 1]);
						swap(tempSales[j], tempSales[j + 1]);
					}
				}
			}
		}
		cout << spaces << "Sorted List: " << endl;
		cout << spaces << "ID\t\tPrice\tQuantity\tSales\tName " << endl;
		for (int i = 0; i < productCount; i++)
		{
			cout << spaces << tempID[i] << "\t" << tempPrice[i] << "\t"
				<< tempQuantity[i] << "\t" << tempSales[i] << "\t"
				<< tempName[i] << "\t" << endl;
		}
	}
}

void DisplayAllProductsFromFile() {               //Function to show all the products that are present in the product file
	ifstream productFile("products.txt");
	if (!productFile) {
		cout << spaces << "Error: Cannot open products.txt" << endl;
		return;
	}

	cout << spaces << "All Products: " << endl;
	cout << spaces << "ID\t\tPrice\tQuantity\tSold\tName" << endl;

	string ID, name;
	float price;
	int quantity, sold;

	while (productFile >> ID >> price >> quantity >> sold)
	{
		productFile.ignore();
		getline(productFile, name);
		cout << spaces << ID << "\t" << price << "\t\t" << quantity << "\t" << sold << "\t" << name << endl;
	}

	productFile.close();
	cout << endl;
}

//Main File Handling
void LoadData() {                                       //Function to load the data from the file
	ifstream productFile("products.txt");
	if (!productFile)
	{
		cout << spaces << "Error: cannot open products.txt ";
		return;
	}
	else if (productFile.is_open())
	{
		productCount = 0;
		while (productFile >> productID[productCount] >> productPrice[productCount]
			>> productQuantity[productCount] >> productSalesCount[productCount])
		{
			productFile.ignore();
			getline(productFile, productName[productCount]);
			productCount++;
		}
		productFile.close();
	}
	ifstream salesFile("sales.txt");
	if (!salesFile)
	{
		cout << spaces << "Error: cannot open sales.txt ";
		return;
	}
	else if (salesFile.is_open())
	{
		saleCount = 0;
		while (salesFile >> saleProductID[saleCount] >> saleQuantitySold[saleCount] >> saleTotal[saleCount])
		{
			saleCount++;
		}
		salesFile.close();
	}
}

void SaveData() {                                              //Function to save the data or changings made
	ofstream productFile("products.txt");
	for (int i = 0; i < productCount; i++)
	{
		productFile << productID[i] << " " << productPrice[i] << " " << productQuantity[i] << " "
			<< productSalesCount[i] << " " << productName[i] << endl;
	}
	productFile.close();
	ofstream salesFile("sales.txt");
	for (int i = 0; i < saleCount; i++)
	{
		salesFile << saleProductID[i] << " " << saleQuantitySold[i] << " " << saleTotal[i] << endl;
	}
	salesFile.close();
}

int main() {

	LoadData();
	int choice;
	char DoubleCheck;
	do
	{
		cout << endl;
		cout << spaces << "_______ Inventory And Sales Tax System _______" << endl << endl;
		cout << spaces << "               _ PHARMABOOST _                " << endl << endl;
		cout << spaces << "1. Add Product." << endl;
		cout << spaces << "2. Update Product." << endl;
		cout << spaces << "3. Delete Product." << endl;
		cout << spaces << "4. View Product." << endl;
		cout << spaces << "5. Search Product." << endl;
		cout << spaces << "6. Record Sale." << endl;
		cout << spaces << "7. View Sale." << endl;
		cout << spaces << "8. Show Top Product." << endl;
		cout << spaces << "9. Show Total Revenue." << endl;
		cout << spaces << "10. Sort Products." << endl;
		cout << spaces << "11. Display All Products From File." << endl;
		cout << spaces << "0. Exit." << endl;
		cout << spaces << "Enter Your Choice( 0 - 11 ): " << endl;
		cout << spaces;
		cin >> choice;
		while (!cin) 
		{
			cout << spaces << "Please enter an integer!!!" << endl;
			cout << spaces << "Please enter a valid Choice: ";
			cin.clear();
			cin.ignore(numeric_limits<int>::max(), '\n');
			cin >> choice;
		}
		cin.ignore();

		switch (choice)
		{
		case 1:
			AddProduct();
			break;
		case 2:
			UpdateProduct();
			break;
		case 3:
			DeleteProduct();
			break;
		case 4:
			ViewProduct();
			break;
		case 5:
			SearchProduct();
			break;
		case 6:
			RecordSale();
			break;
		case 7:
			ViewSales();
			break;
		case 8:
			ShowTopProduct();
			break;
		case 9:
			ShowTotalRevenue();
			break;
		case 10:
			sortProducts();
			break;
		case 11:
			DisplayAllProductsFromFile();
			break;
		default:
			cout<<spaces << "Enter Choice between 0-11.";
			break;
		}
	} while (choice != 0);
	SaveData();
	cout << endl;
	cout << spaces << "Program Ended!!!" << endl;
	cout << spaces << "Bye Bye!!!";
}
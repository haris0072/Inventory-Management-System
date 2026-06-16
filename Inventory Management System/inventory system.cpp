#define _CRT_SECURE_NO_WARNINGS
#include<iostream>
#include<cstring>
#include<fstream>
using namespace std;

void addprd(char pid[][10], char pname[][50], float pprice[], int pqty[], char pcat[][50], int& count);
void creatcart(char pid[][10], char pname[][50], float pprice[], int pqty[], char pcat[][50], int count);
void addtocart(char pid[][10], char pname[][50], float pprice[], int pqty[], int count, int& cartcount, char cid[][20], char cname[][50], float cprice[], int cqty[]);
void displaycart(int cartcount, char cid[][20], char cname[][50], float cprice[], int cqty[]);
float totalbill(int cartcount, float cprice[], int cqty[]);
void alldisplay(char pid[][10], char pname[][50], float pprice[], int pqty[], char pcat[][50], int count);
void Idcheck(char pid[][10], int count, char id[]);
void fileinput(char pid[][10], char pname[][50], float pprice[], int pqty[], char pcat[][50], int count);

int main() {
	int count = 0;
	int cartcount = 0;
	float result;
	float discount, finalbill;

	char pid[100][10];
	char pname[100][50];
	float pprice[100];
	int pqty[100];
	char pcat[100][50];

	char cid[20][20];
	char cname[20][50];
	float cprice[20];
	int cqty[20];

	addprd(pid, pname, pprice, pqty, pcat, count);
	alldisplay(pid, pname, pprice, pqty, pcat, count);
	creatcart(pid, pname, pprice, pqty, pcat, count);
	addtocart(pid, pname, pprice, pqty, count, cartcount, cid, cname, cprice, cqty);
	displaycart(cartcount, cid, cname, cprice, cqty);
	result = totalbill(cartcount, cprice, cqty);
	cout << "The Grand total of Bill: " << result << endl;
	cout << "Thank you for shopping" << endl;
	if (result >= 10000) {
		cout << "Congratulation! You got 10 % discount" << endl;
		discount = result * 0.10;
		finalbill = result - discount;
		cout << "The Final bill after discount is" << finalbill << endl;
		cout << "Thank you for shopping" << endl;
	}
	fileinput(pid, pname, pprice, pqty, pcat, count);
	return 0;
}

void addprd(char pid[][10], char pname[][50], float pprice[], int pqty[], char pcat[][50], int& count) {
	int s;
	for (int i = 0;i < 100;i++) {
		cout << "Enter Product ID(P-digits): ";
		cin.getline(pid[i], 10);
		Idcheck(pid, count, pid[i]);
		cout << "Enter Product Name: ";
		cin.getline(pname[i], 50);
		cout << "Enter Product Catagory: ";
		cin.getline(pcat[i], 50);
		cout << "Enter Product Price: ";
		cin >> pprice[i];
		while (pprice[i] <= 0) {
			cout << "Invalid Entry! Please enter valid number ";
			cin >> pprice[i];
		}
		cout << "Enter Product quantity: ";
		cin >> pqty[i];
		while (pqty[i] <= 0) {
			cout << "Invalid Entry! Please enter valid number ";
			cin >> pqty[i];
		}
		count++;
		cout << "If you want to close inventory data than press 0:" << endl;
		cin >> s;
		cin.ignore(1000, '\n');
		if (s == 0) {
			break;
		}
	}
}

void alldisplay(char pid[][10], char pname[][50], float pprice[], int pqty[], char pcat[][50], int count) {
	for (int i = 0;i < count;i++) {
		cout << "Product ID: " << pid[i] << endl;
		cout << "Product Name:" << pname[i] << endl;
		cout << "Product Catagory: " << pcat[i] << endl;
		cout << "Product Price: " << pprice[i] << endl;
		cout << "Product Quantity: " << pqty[i] << endl;
	}
}

void Idcheck(char pid[][10], int count, char id[]) {
	bool found;
	do {
		found = false;
		for (int i = 0; i < count; i++) {
			if (strcmp(pid[i], id) == 0) {
				cout << "ID already exists!" << endl;
				cout << "Enter another ID: ";
				cin.getline(id, 10);
				found = true;
				break;
			}
		}
	} while (found);
}

void fileinput(char pid[][10], char pname[][50], float pprice[], int pqty[], char pcat[][50], int count) {
	ofstream file("inventory.txt");
	if (!file) {
		cout << "error in opening file" << endl;
		return;
	}
	for (int i = 0; i < count; i++) {
		file << "Product ID: " << pid[i] << endl;
		file << "Product Name: " << pname[i] << endl;
		file << "Product Catagory: " << pcat[i] << endl;
		file << "Product Price: " << pprice[i] << endl;
		file << "Product Quantity: " << pqty[i] << endl;
	}
	file.close();
}

void creatcart(char pid[][10], char pname[][50], float pprice[], int pqty[], char pcat[][50], int count) {
	char cname[50];
	char ccnic[15];
	cout << "Welcome to D-Mart" << endl;
	cout << "Enter your name: ";
	cin.getline(cname, 50);
	bool valid;
	do {
		valid = true;
		cout << "Enter CNIC: ";
		cin.getline(ccnic, 15);
		if (strlen(ccnic) != 13) {
			valid = false;
		}
		else {
			for (int i = 0;ccnic[i] != '\0';i++) {
				if ((ccnic[i] < '0' || ccnic[i] > '9')) {
					valid = false;
					break;
				}
			}
		}
		if (!valid) {
			cout << "Invalid CNIC: " << endl;
		}
	} while (!valid);

	cout << "Welcome !" << cname << endl;
}

void addtocart(char pid[][10], char pname[][50], float pprice[], int pqty[], int count, int& cartcount, char cid[][20], char cname[][50], float cprice[], int cqty[]) {
	char Pid[20];
	int choice = -1;
	do {
		cout << "Please! Enter product ID: ";
		cin.getline(Pid, 20);
		int found = -1;
		for (int i = 0;i < count;i++) {
			if (strcmp(pid[i], Pid) == 0) {
				found = i;
				break;
			}
		}
		if (found == -1) {
			cout << "Product not found" << endl;
		}
		else {
			cout << "Product found: " << pname[found] << endl;

			int quant;
			if (found != -1) {
				cout << "Enter Quantity";
				cin >> quant;
				cin.ignore(1000, '\n');
				while (quant <= 0) {
					cout << "Invalid Entery! Please enter valid enter number" << endl;
					cin >> quant;
					cin.ignore(1000, '\n');
				}
			}
			while (quant > pqty[found]) {
				cout << "The Stock are not available:" << endl;
				cout << "Enter quantity under the " << pqty[found] << " number ";
				cin >> quant;
				cin.ignore(1000, '\n');
			}
			cout << "The Product are found: " << pname[found] << endl;

			strcpy(cid[cartcount], pid[found]);
			strcpy(cname[cartcount], pname[found]);
			cprice[cartcount] = pprice[found];
			cqty[cartcount] = quant;

			pqty[found] -= quant;
			cartcount++;
			cout << "Product Added To Cart Successfully! " << endl;
			cout << "Remaining Stock: " << pqty[found] << endl;
		}

		cout << "DO you want to another cart" << endl;
		cout << "0, for stop" << endl;
		cout << "1, for continue" << endl;
		cout << "Enter choice";
		cin >> choice;
		cin.ignore(1000, '\n');
	} while (choice == 1);
}

void displaycart(int cartcount, char cid[][20], char cname[][50], float cprice[], int cqty[]) {
	if (cartcount == 0) {
		cout << "Cart is Empty! " << endl;
		return;
	}
	for (int i = 0; i < cartcount; i++) {
		cout << "Product ID: " << cid[i] << endl;
		cout << "Product Name: " << cname[i] << endl;
		cout << "Price: " << cprice[i] << endl;
		cout << "Quantity: " << cqty[i] << endl;
	}
}

float totalbill(int cartcount, float cprice[], int cqty[]) {
	float total = 0;
	for (int i = 0; i < cartcount; i++) {
		total += cprice[i] * cqty[i];
	}
	return total;
}
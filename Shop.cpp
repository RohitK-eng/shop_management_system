/*
Project Title: Inventory Management System
*/

#include<iostream>
#include<vector>
#include<string>
#include<fstream>
#include<sstream>
using namespace std;

class Product {
private:
    int id;
    string name;
    double price;
    int quantity;

public:
    Product() {}

    Product(int i,string n,double p,int q) {
        id=i;
        name=n;
        price=p;
        quantity=q;
    }

    int getId() { return id; }
    string getName() { return name; }
    double getPrice() { return price; }
    int getQuantity() { return quantity; }

    void setName(string n) { name=n; }
    void setPrice(double p) { price=p; }
    void setQuantity(int q) { quantity=q; }

    void display() {
        cout<<"ID: "<<id<<" | Name: "<<name<<" | Price: "<<price<<" | Qty: "<<quantity<<endl;
    }

    string toFileString() {
        stringstream ss;
        ss<<id<<","<<name<<","<<price<<","<<quantity;
        return ss.str();
    }

    static Product fromFileString(string line) {
        stringstream ss(line);
        string token;
        vector<string> data;

        while(getline(ss,token,',')) {
            data.push_back(token);
        }

        return Product(stoi(data[0]),data[1],stod(data[2]),stoi(data[3]));
    }
};

class Inventory {
private:
    vector<Product> products;
    string filename="inventory.txt";

public:

    void loadFromFile() {
        ifstream file(filename);
        if(!file) return;

        string line;
        while(getline(file,line)) {
            products.push_back(Product::fromFileString(line));
        }
        file.close();
    }

    void saveToFile() {
        ofstream file(filename);
        for(auto &p:products) {
            file<<p.toFileString()<<endl;
        }
        file.close();
    }

    bool isDuplicate(int id) {
        for(auto &p:products) {
            if(p.getId()==id) return true;
        }
        return false;
    }

    void addProduct() {
        int id,qty;
        string name;
        double price;

        cout<<"Enter ID: ";
        cin>>id;

        if(isDuplicate(id)) {
            cout<<"Duplicate ID not allowed!\n";
            return;
        }

        cout<<"Enter Name: ";
        cin.ignore();
        getline(cin,name);

        cout<<"Enter Price: ";
        cin>>price;

        if(price<0) {
            cout<<"Invalid price!\n";
            return;
        }

        cout<<"Enter Quantity: ";
        cin>>qty;

        if(qty<0) {
            cout<<"Invalid quantity!\n";
            return;
        }

        products.push_back(Product(id,name,price,qty));
        cout<<"Product added successfully!\n";
    }

    void displayAll() {
        if(products.empty()) {
            cout<<"No products available.\n";
            return;
        }

        for(auto &p:products) {
            p.display();
        }
    }

    void searchProduct() {
        int choice;
        cout<<"1. Search by ID\n2. Search by Name\nChoice: ";
        cin>>choice;

        if(choice==1) {
            int id;
            cout<<"Enter ID: ";
            cin>>id;

            for(auto &p:products) {
                if(p.getId()==id) {
                    p.display();
                    return;
                }
            }
        }
        else if(choice==2) {
            string key;
            cout<<"Enter Name keyword: ";
            cin.ignore();
            getline(cin,key);

            for(auto &p:products) {
                if(p.getName().find(key)!=string::npos) {
                    p.display();
                }
            }
        }
        else {
            cout<<"Invalid choice\n";
        }
    }

    void updateProduct() {
        int id;
        cout<<"Enter ID to update: ";
        cin>>id;

        for(auto &p:products) {
            if(p.getId()==id) {
                string name;
                double price;
                int qty;

                cout<<"Enter new name: ";
                cin.ignore();
                getline(cin,name);

                cout<<"Enter new price: ";
                cin>>price;

                cout<<"Enter new quantity: ";
                cin>>qty;

                p.setName(name);
                p.setPrice(price);
                p.setQuantity(qty);

                cout<<"Updated successfully!\n";
                return;
            }
        }
        cout<<"Product not found!\n";
    }

    void deleteProduct() {
        int id;
        cout<<"Enter ID to delete: ";
        cin>>id;

        for(int i=0;i<products.size();i++) {
            if(products[i].getId()==id) {
                char confirm;
                cout<<"Are you sure? (y/n): ";
                cin>>confirm;

                if(confirm=='y'||confirm=='Y') {
                    products.erase(products.begin()+i);
                    cout<<"Deleted successfully!\n";
                }
                return;
            }
        }
        cout<<"Product not found!\n";
    }

    void lowStockReport() {
        int threshold;
        cout<<"Enter threshold: ";
        cin>>threshold;

        for(auto &p:products) {
            if(p.getQuantity()<threshold) {
                p.display();
            }
        }
    }

    void totalValue() {
        double total=0;
        for(auto &p:products) {
            total+=p.getPrice()*p.getQuantity();
        }
        cout<<"Total Inventory Value: "<<total<<endl;
    }
};

int main() {
    Inventory inv;
    inv.loadFromFile();

    int choice;

    do {
        cout<<"\n--- Inventory Menu ---\n";
        cout<<"1. Add Product\n";
        cout<<"2. Display All\n";
        cout<<"3. Search\n";
        cout<<"4. Update\n";
        cout<<"5. Delete\n";
        cout<<"6. Low Stock Report\n";
        cout<<"7. Total Value\n";
        cout<<"8. Exit\n";
        cout<<"Enter choice: ";
        cin>>choice;

        switch(choice) {
            case 1: inv.addProduct(); break;
            case 2: inv.displayAll(); break;
            case 3: inv.searchProduct(); break;
            case 4: inv.updateProduct(); break;
            case 5: inv.deleteProduct(); break;
            case 6: inv.lowStockReport(); break;
            case 7: inv.totalValue(); break;
            case 8: inv.saveToFile(); cout<<"Data saved. Exiting...\n"; break;
            default: cout<<"Invalid choice!\n";
        }

    } while(choice!=8);

    return 0;
}

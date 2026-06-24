#include <iostream.h>
#include <conio.h>
#include <fstream.h>
#include <stdio.h>
#include <string.h>

class librarymanagement{
    int bookid;
    char bookname[30];
    char authorname[30];
    int issued;

public:
    void addbook();
    void showbook();
    int getbookid();
    int isissued();
    void issuebook();
    void returnbook();
};

void librarymanagement::addbook()
{
    cout << "\nEnter Book ID : ";
    cin >> bookid;
    cout << "Enter Book Name : ";
    cin >> bookname;
    cout << "Enter author Name : ";
    cin >> authorname;
    issued = 0;
}

void librarymanagement::showbook()
{
    cout << "\nBook ID : " << bookid;
    cout << "\nBook Name : " << bookname;
    cout << "\nauthor: " << authorname;
    cout << "\nStatus : ";
    if (issued == 0)
        cout << "Available";
    else
        cout << "Issued";
    cout << "\n-----------------------";
}

int librarymanagement::getbookid()
{
    return bookid;
}

int librarymanagement::isissued()
{
    return issued;
}

void librarymanagement::issuebook()
{
    issued = 1;
}

void librarymanagement::returnbook()
{
    issued = 0;
}

void main()
{
    clrscr();
    librarymanagement lib;
    fstream file;
    int choice, id, flag;
    char ch;

    do
    {
        clrscr();
      
        cout << "\n1. Add Book";
        cout << "\n2. Display All Books";
        cout << "\n3. Search Book";
        cout << "\n4. Issue Book";
        cout << "\n5. Return Book";
        cout << "\n6. Exit";
        cout << "\nEnter your choice : ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            file.open("librarymanagement.dat", ios::out | ios::app | ios::binary);
            lib.addbook();
            file.write((char *)&lib, sizeof(lib));
            file.close();
            cout << "\nBook Added Successfully!";
            getch();
            break;

        case 2:
            file.open("librarymanagement.dat", ios::in | ios::binary);
            while (file.read((char *)&lib, sizeof(lib)))
            {
                lib.showbook();
            }
            file.close();
            getch();
            break;

        case 3:
            cout << "\nEnter Book ID to Search : ";
            cin >> id;
            flag = 0;
            file.open("librarymanagement.dat", ios::in | ios::binary);
            while (file.read((char *)&lib, sizeof(lib)))
            {
                if (lib.getbookid() == id)
                {
                    lib.showbook();
                    flag = 1;
                    break;
                }
            }
            file.close();
            if (!flag)
                cout << "\nBook Not found!";
            getch();
            break;

        case 4:
            cout << "\nEnter Book ID to Issue : ";
            cin >> id;
            flag = 0;
            file.open("librarymanagement.dat", ios::in | ios::out | ios::binary);
            while (file.read((char *)&lib, sizeof(lib)))
            {
                if (lib.getbookid() == id && lib.isissued() == 0)
                {
                    lib.issuebook();
                    file.seekp(file.tellg() - sizeof(lib));
                    file.write((char *)&lib, sizeof(lib));
                    cout << "\nBook Issued Successfully!";
                    flag = 1;
                    break;
                }
            }
            file.close();
            if (!flag)
                cout << "\nBook Not Available!";
            getch();
            break;

        case 5:
            cout << "\nEnter Book ID to Return : ";
            cin >> id;
            flag = 0;
            file.open("librarymanagement.dat", ios::in | ios::out | ios::binary);
            while (file.read((char *)&lib, sizeof(lib)))
            {
                if (lib.getbookid() == id && lib.isIssued() == 1)
                {
                    lib.returnbook();
                    file.seekp(file.tellg() - sizeof(lib));
                    file.write((char *)&b, sizeof(lib));
                    cout << "\nBook Returned Successfully!";
                    flag = 1;
                    break;
                }
            }
            file.close();
            if (!flag)
                cout << "\nInvalid Book ID!";
            getch();
            break;

        case 6:
            exit(0);
        }
    } while (choice != 6);
}
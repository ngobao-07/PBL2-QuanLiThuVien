#include <iostream>
#include <limits>
#include "../include/Library.h"

using namespace std;

static int readIntChoice(const char* message)
{
    int value;
    while (true)
    {
        cout << message;
        if (cin >> value)
        {
            return value;
        }

        cout << "Lua chon khong hop le! Vui long nhap so." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

void Library::menu(){
    while (true)
    {
        cout << "\n===== QUAN LY THU VIEN =====" << endl;
        cout << "1. Quan ly sach" << endl;
        cout << "2. Quan ly doc gia" << endl;
        cout << "3. Quan ly muon tra" << endl;
        cout << "4. Thoat" << endl;

        int choice = readIntChoice("Chon chuc nang: ");

        if (choice == 4)
        {
            cout << "Tam biet!" << endl;
            break;
        }

        switch (choice)
        {
            case 1:
            {
                int sub;
                do
                {
                    cout << "\n--- QUAN LY SACH ---" << endl;
                    cout << "1. Them sach vao dau danh sach" << endl;
                    cout << "2. Them sach vao cuoi danh sach" << endl;
                    cout << "3. Them sach tai vi tri" << endl;
                    cout << "4. Hien thi danh sach" << endl;
                    cout << "5. Tim sach theo ma" << endl;
                    cout << "6. Tim sach theo ten" << endl;
                    cout << "7. Sua sach" << endl;
                    cout << "8. Sap xep sach" << endl;
                    cout << "9. Luu danh sach vao file" << endl;
                    cout << "10. Tai danh sach tu file" << endl;
                    cout << "0. Quay lai" << endl;
                    sub = readIntChoice("Chon: ");

                    switch (sub)
                    {
                        case 1:
                            books.addFirst();
                            break;
                        case 2:
                            books.addLast();
                            break;
                        case 3:
                        {
                            int position = readIntChoice("Nhap vi tri chen (bat dau tu 0): ");
                            books.addAtPosition(position);
                            break;
                        }
                        case 4:
                            books.display();
                            break;
                        case 5:
                            books.searchByID();
                            break;
                        case 6:
                            books.searchByTitle();
                            break;
                        case 7:
                            books.updateBook();
                            break;
                        case 8:
                            books.sortBooks();
                            break;
                        case 9:
                            books.saveToFile("data/books.txt");
                            break;
                        case 10:
                            books.loadFromFile("data/books.txt");
                            break;
                        case 0:
                            break;
                        default:
                            cout << "Lua chon khong hop le!" << endl;
                    }
                } while (sub != 0);
                break;
            }
            case 2:
            {
                int sub;
                do
                {
                    cout << "\n--- QUAN LY DOC GIA ---" << endl;
                    cout << "1. Them doc gia" << endl;
                    cout << "2. Hien thi danh sach" << endl;
                    cout << "3. Tim doc gia theo ma" << endl;
                    cout << "4. Tim doc gia theo ten" << endl;
                    cout << "5. Sap xep doc gia" << endl;
                    cout << "6. Luu danh sach vao file" << endl;
                    cout << "7. Tai danh sach tu file" << endl;
                    cout << "0. Quay lai" << endl;
                    sub = readIntChoice("Chon: ");

                    switch (sub)
                    {
                        case 1:
                            readers.addFirst();
                            break;
                        case 2:
                            readers.display();
                            break;
                        case 3:
                            readers.searchById();
                            break;
                        case 4:
                            readers.searchByName();
                            break;
                        case 5:
                            readers.sort();
                            break;
                        case 6:
                            readers.saveToFile("data/readers.txt");
                            break;
                        case 7:
                            readers.loadFromFile("data/readers.txt");
                            break;
                        case 0:
                            break;
                        default:
                            cout << "Lua chon khong hop le!" << endl;
                    }
                } while (sub != 0);
                break;
            }
            case 3:
            {
                int sub;
                do
                {
                    cout << "\n--- QUAN LY MUON TRA ---" << endl;
                    cout << "1. Lap phieu muon" << endl;
                    cout << "2. Hien thi danh sach phieu" << endl;
                    cout << "3. Tim phieu theo ma" << endl;
                    cout << "4. Tim theo ma doc gia" << endl;
                    cout << "5. Tim theo ma sach" << endl;
                    cout << "6. Tra sach" << endl;
                    cout << "7. Xoa phieu muon" << endl;
                    cout << "8. Luu danh sach vao file" << endl;
                    cout << "9. Tai danh sach tu file" << endl;
                    cout << "0. Quay lai" << endl;
                    sub = readIntChoice("Chon: ");

                    switch (sub)
                    {
                        case 1:
                            borrows.addFirst();
                            break;
                        case 2:
                            borrows.display();
                            break;
                        case 3:
                            borrows.searchById();
                            break;
                        case 4:
                            borrows.searchByReaderId();
                            break;
                        case 5:
                            borrows.searchByBookId();
                            break;
                        case 6:
                            borrows.returnBook();
                            break;
                        case 7:
                            borrows.removeById();
                            break;
                        case 8:
                            borrows.saveToFile("data/borrow_slips.txt");
                            break;
                        case 9:
                            borrows.loadFromFile("data/borrow_slips.txt");
                            break;
                        case 0:
                            break;
                        default:
                            cout << "Lua chon khong hop le!" << endl;
                    }
                } while (sub != 0);
                break;
            }
            default:
                cout << "Lua chon khong hop le!" << endl;
        }
    }
}

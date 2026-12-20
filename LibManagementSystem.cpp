#include<iostream>
#include<vector>
using namespace std;

class Book {
private:
    int bookID;
    string title;
    string author;
    bool isAvailable;
public:
    int getBookID(){
        return bookID;
    }
    Book(int id,string bookTitle, string bookAuthor){
        bookID = id;
        title = bookTitle;
        author = bookAuthor;
        isAvailable = true;
    }
    void displayBook(){
        cout<<"Book ID: "<<bookID<<endl;
        cout<<"Title: "<<title<<endl;
        cout<<"Book Author: "<<author<<endl;
        if(isAvailable == true){
            cout<<"Status: Available"<<endl;
        }
        else{
            cout<<"Status: Borrowed"<<endl;
        }
    }
    bool getAvailability(){
        return isAvailable;
    }
    void markBorrowed(){
         isAvailable = false;
    }
    void markReturned(){
         isAvailable = true;
    }
};
//ADDING BOOKS THROUGH USER INPUTS
void addBook(vector<Book>&books){
    int id;
    string title;
    string author;

    cout<<"\nEnter Book ID: ";
    cin>>id;
    cout<<"\nEnter Book Title: ";
    cin>>title;
    cout<<"\nEnter Author's Name: ";
    cin>>author;

    Book newBook(id, title, author);
    books.push_back(newBook);
    cout<<"\nBook Added Successfully!"<<endl;
}

void displayAllBooks(vector<Book>&books){
    if(books.empty()){
        cout<<"\nNo books available in the library."<<endl;
    }
    cout<<"\n===========LIBRARY BOOKS======="<<endl;
    for(int i = 0; i<books.size();i++){
        books[i].displayBook();
        cout<<"_______________________________________"<<endl;
    }
}
void searchBook(vector<Book>&books){
    int searchID;
    bool found = false;
    cout<<"\nEnter book ID to search: ";
    cin>>searchID;

    for(int i = 0;i<books.size(); i++){
        if(books[i].getBookID() == searchID){
            cout<<"\nBook found !"<<endl;

            books[i].displayBook();
            found = true;
            break;
        }
    }
    if(found == false){
        cout<<"\nBook not found"<<endl;
    }
}
void borrowBook(vector<Book>&books){
    int searchID;
    bool found = false;

    cout<<"\nEnter Book ID to borrow: ";
    cin>>searchID;

    for(int i = 0;i<books.size();i++){
        if(books[i].getBookID() == searchID){
            found = true;
            if(books[i].getAvailability() == true){
                books[i].markBorrowed();
                cout<<"\nBook borrowed successfully!"<<endl;

            }
            else{
                cout<<"\nThis book is already borrowed!"<<endl;
            }
            break;
        }
    }
    if(found == false){
        cout<<"\nBook not found!"<<endl;
    }
}
void returnBook(vector<Book>&books){
    int searchID;
    bool found = false;

    cout<<"\nEnter Book ID to return: ";
    cin>>searchID;
    for(int i = 0;i<books.size();i++){
        if(books[i].getBookID() == searchID){
            found = true;
            if(books[i].getAvailability() == false){
                books[i].markReturned();
                cout<<"\nBook returned successfully!"<<endl;
            }
            else{
                cout<<"\nThis book was not borrowed!"<<endl;
            }
            break;
        }
    }
    if(found == false){
        cout<<"\nBook not found!"<<endl;
    }
}
int main(){
    vector<Book> books;

    books.push_back(Book(101,"Introduction to C++ ", "Abigail Mwansa"));
    books.push_back(Book(102,"Computer Networks ", "Ranni Rodriguez"));
    books.push_back(Book(103,"Database Systems", "Noah Smith"));

    addBook(books);
    searchBook(books);
    borrowBook(books);
    returnBook(books);
    displayAllBooks(books);


   /* cout<<"==========LIBRARY SYSTEM========"<<endl;
    for(int i =0; i<books.size();i++){
        books[i].displayBook();
        cout<<"----------------------------------------"<<endl;
    }

   // Book book1(101,"Introduction to C++ ", "Abigail Mwansa");
  //  book1.displayBook(); */
  //  book1.displayBook(); */

    return 0;

}

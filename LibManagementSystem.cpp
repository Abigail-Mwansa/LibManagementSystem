#include<iostream>
#include<vector>
#include<fstream>
using namespace std;

class Book{
private:
    int bookID;
    string title;
    string author;
    bool isAvailable;

public:
    Book(int id,string bookTitle, string bookAuthor){
    bookID = id;
    title = bookTitle;
    author = bookAuthor;
    isAvailable = true;
    }

    int getBookID(){
        return bookID;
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
    string getTitle(){
        return title;
    }
    string getAuthor(){
        return author;
    }
    void displayBook(){
        cout<<"Book ID :"<<bookID<<endl;
        cout<<"Book Title: "<<title<<endl;
        cout<<"Author : "<<author<<endl;
        if(isAvailable == true){
            cout<<"Status: Available"<<endl;
        }
        else{
            cout<<"Status: Borrowed"<<endl;
        }
    }
};
void addBook(vector<Book>& books){
    int id;
    string title;
    string author;

    cout<<"\nEnter Book ID: ";
    cin>>id;
    cin.ignore();
    cout<<"\nEnter Book Title: ";
    getline(cin, title);
    cout<<"\nEnter Author Name: ";
    getline(cin, author);

    Book newBook(id, title, author);

    books.push_back(newBook);
    cout<<"\nBook added successfully!"<<endl;
}
void displayAllBooks(vector<Book>& books){
    if(books.empty()){
        cout<<"\nNo Books available in the library."<<endl;
    }
    else{
        cout<<"\n=====LIBRARY BOOKS======="<<endl;
        for(int i = 0;i<books.size();i++){
            books[i].displayBook();
            cout<<"__________________________________________"<<endl;
        }
    }
}
void searchBook(vector<Book>& books){
    int searchID;
    bool found = false;

    cout<<"\nEnter Book ID to search: ";
    cin>>searchID;
    for(int i = 0;i<books.size();i++){
        if(books[i].getBookID() == searchID){
            cout<<"\nBook found!"<<endl;

            books[i].displayBook();
            found = true;
            break;
        }
    }
    if(found == false){
        cout<<"\nBook not found!"<<endl;
    }
}
//THE BORROW BOOK FUNCTION
void borrowBook(vector<Book>& books){
    int searchID;
    bool found = false;

    cout<<"\nEnter Book ID to borrow: ";
    cin>>searchID;
    for(int i = 0; i<books.size();i++){
        if(books[i].getBookID() == searchID){
            found = true;

            if(books[i].getAvailability() == searchID){
                books[i].markBorrowed();
                cout<<"\nBook Borrowed Successfully."<<endl;
            }
            else{
                cout<<"\nThis book is already borrowed."<<endl;
            }
            break;
        }
    }
    if(found == false){
        cout<<"\nBook not found."<<endl;
    }
}
void returnBook(vector<Book>& books){
    int searchID;
    bool found = false;

    cout<<"\nEnter book ID to return: ";
    cin>>searchID;
    for(int i = 0; i<books.size();i++){
        if(books[i].getBookID() == searchID){
            found = true;
            if(books[i].getAvailability() == false){
            books[i].markReturned();

            cout<<"\nBook Returned Successfully."<<endl;
            }
            else{
                cout<<"\nThis book was not borrowed."<<endl;
            }
            break;
        }
    }
    if(found == false){
        cout<<"\nBook not found."<<endl;
    }
}
void deleteBook(vector<Book>& books){
    int searchID;
    bool found = false;

    cout<<"\nEnter book ID to delete: ";
    cin>>searchID;
    for(int i =0;i<books.size();i++){
        if(books[i].getBookID() == searchID){
            found = true;
            books.erase(books.begin() + i);
            cout<<"\nBook deleted successfully."<<endl;

            break;
        }
    }
    if(found == false){
        cout<<"Book not found."<<endl;
    }
}
//function for saving books
void saveBooks(vector<Book>& books){
    ofstream outFile("books.txt");
    if(!outFile){
        cout<<"Error opening file!"<<endl;
    }
    for(int i =0;i<books.size();i++){
        outFile<<books[i].getBookID()<<"|"<<books[i].getTitle()<<"|"<<books[i].getAuthor()<<"|"<<books[i].getAvailability()<<endl;
    }
    outFile.close();
    cout<<"\nBooks saved successfully."<<endl;
}

void loadBooks(vector<Book>& books){
    ifstream inFile("books.txt");
    if(!inFile){
        cout<<"No Saved books found."<<endl;
    }
    string id;
    string title;
    string author;
    string availability;

    while(getline(inFile, id ,'|') && getline(inFile, title, '|') && getline(inFile, author ,'|') && getline(inFile, availability)){
                                                                     Book newBook(stoi(id), title, author);
                                                                     if(availability == "0"){
                                                                        newBook.markBorrowed();
                                                                     }

                                                                     books.push_back(newBook);
                                                                     }
                                                                     inFile.close();

                                                                     cout<<"\nBooks loaded successfully."<<endl;
}
int main(){

    vector<Book> books;
    books.push_back(Book(101, "Introduction to C++", "John Smith"));
    books.push_back(Book(102, "Computer Networks", "Luke Clayford"));
    books.push_back(Book(103,"DataBase Systems", "Mary Brown"));

   addBook(books);
   loadBooks(books);
   displayAllBooks(books);
   searchBook(books);
   borrowBook(books);
   returnBook(books);
   deleteBook(books);
   displayAllBooks(books);
   saveBooks(books);
   /*cout<<"========LIBRARY BOOKS========"<<endl;
    Book book1(101, "Introduction to C++", "John Smith");
    book1.displayBook();
   for(int i = 0;i<books.size();i++){
    books[i].displayBook();
    cout<<"-----------------------------------------"<<endl;
   }*/
    return 0;
}

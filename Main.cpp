#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <cctype>
#include <algorithm>


//book class
class Book {
private:
    
    int Year;
    std::string BookName;
    std::string AuthorName;
    
public:
//constructor
    Book(int Year, std::string BookName, std::string AuthorName) {
        this->BookName = BookName;
        this->AuthorName = AuthorName;
        this->Year = Year;
    }
//default constructor
    Book() {
        this->Year = 0;
        this->BookName = "";
        this->AuthorName = "";
    }
//setters
    void SetYear(int Year) {
        this->Year = Year;
    }

    void SetBookName(const std::string& BookName) {
        this->BookName = BookName;
    }

    void SetAuthorName(const std::string& AuthorName) {
        this->AuthorName = AuthorName;
    }


//getters
    int GetYear() const {
        return this->Year;
    }

    std::string GetBookName() const {
        return this->BookName;
    }

    std::string GetAuthorName() const {
        return this->AuthorName;
    }
// display book function
    void DisplayBook() const {
        std::cout << "Book Name: " << BookName << "\n";
        std::cout << "Author Name: " << AuthorName << "\n";
        std::cout << "Year: " << Year << "\n";
    }
};

//library class
//has to contain functions :
// add book
//delete book
//search by author's name
//search by book name
//list books

class Library {
private:
    std::vector<Book> Books; //dynamic array 
    
    //lower function for case insensitive inputs
    std::string CleanText(const std::string& Text) {
        std::string Result;
        for (char Character : Text) {
            Result += std::tolower(static_cast<unsigned char>(Character));
        }
        return Result;
    }

    bool CompareCaseInsensitive(const std::string& String1, const std::string& String2) {
        std::string CleanString1 = CleanText(String1);
        std::string CleanString2 = CleanText(String2);
        return CleanString1 == CleanString2;
    }

    bool ContainsCaseInsensitive(const std::string& Text, const std::string& Search) {
        std::string CleanTextString = CleanText(Text);
        std::string CleanSearch = CleanText(Search);
        return CleanTextString.find(CleanSearch) != std::string::npos;
    }

public:
    //addbook function :
   //gets 3 input from user, bookname, author name and Year
  //bookname could be anything, keep the string
  //author's name cannot contain int
  //year cannot be older than 868 (diamond sutra oldest book presumed to be written)
  //nor newer than 2026 (we are no time traveler)
  //if the book is already in the library, ask user if they still want to add.
  //(same named books could have different writers)
  //should be case insensitive, harry PoTTeR = hArrY POTter
    void AddBook() {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //clear buffer 
          //variables
        std::string BookName;
        std::string AuthorName;
        int Year;
        
        //while function to keep the program running
        bool BookNameValid = false;
        while (!BookNameValid) {
            std::cout << "Enter book name: ";
            std::getline(std::cin, BookName);
              //check if the book name is empty.
            if (BookName.empty()) {
                std::cout << "Book name cannot be empty.\n";
                continue;
            }
               //check if the bookname already exists.
            bool DuplicateFound = false;
            for (const auto& CurrentBook : Books) {
                if (CompareCaseInsensitive(CurrentBook.GetBookName(), BookName)) {
                    DuplicateFound = true;
                    break;
                }
            }
            //if the bookname already exists, ask user if they still want to add it.
            if (DuplicateFound) {
                char Choice;
                bool ValidChoice = false;
              
                while (!ValidChoice) {
                    std::cout << "A book with this name already exists.\n";
                    std::cout << "Continue anyway? (y/n): ";
                    std::cin >> Choice;
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                       //make sure there is no other input than y/n
                    if (Choice == 'y' || Choice == 'Y') {
                        BookNameValid = true;
                        ValidChoice = true;
                    } else if (Choice == 'n' || Choice == 'N') {
                        std::cout << "Please enter a different book name.\n";
                        ValidChoice = true;
                        break;
                    } else {
                        std::cout << "Please enter only 'y' or 'n'.\n";
                    }
                }

                if (Choice == 'n' || Choice == 'N') {
                    continue;
                }
            } else {
                BookNameValid = true;
            }
        }
            // ask for author's name
        while (true) {
            std::cout << "Enter author name: ";
            std::getline(std::cin, AuthorName);
             //if it has numbers in the name, cout invalid author name
            bool HasDigit = false;
            for (char Character : AuthorName) {
                if (std::isdigit(static_cast<unsigned char>(Character))) {
                    HasDigit = true;
                    break;
                }
            }

            if (HasDigit || AuthorName.empty()) {
                std::cout << "Invalid author name.\n";
            } else {
                break;
            }
        }
             //publication year 
        std::cout << "Enter publication year: ";
        while (true) {
            if (!(std::cin >> Year) || std::cin.peek() != '\n') { //Check if they entered an integer and also make sure it does not accept inputs like 1.2
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //Clear buffer 
                std::cout << "Invalid input. Please enter an integer: ";
            } else {
                //check if its negative
                if (Year < 0) {
                    std::cout << "Year cannot be negative. Please enter a valid year: ";
                    //check if its valid
                } else if (Year > 2026) {
                    std::cout << "Future year not allowed. Please enter a valid year: ";
                } else if (Year < 868) {
                    std::cout << "Year cannot be earlier than 868. Please enter a valid year: ";
                } else {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //clear buffer
                    break;
                }
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //Clear buffer 
            }
        }

        Books.push_back(Book(Year, BookName, AuthorName)); //add inputs to the dynamic array.
        std::cout << "Book added successfully!\n"; 
    }
     //delete book function 
     
     //check if the library(vector) is empty first, if so, return back to main menu. if not; continue
     //since books deleted by name, no need to limit input.
    //iterate the vector, if found, remove,if not, give massage and turn back to loop
    
     
    void DeleteBook() {
        
        //check if the library is empty.
        if (Books.empty()) {
            std::cout << "Library is empty.\n";
            return;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //clear buffer 
        
        std::string BookName;
        std::cout << "Enter book name to delete: ";
        std::getline(std::cin, BookName); //get string, no need to limit the input since bookname could be anything
       
        bool Found = false;
        //auto it
        for (auto Iterator = Books.begin(); Iterator != Books.end(); ++Iterator) {
            if (ContainsCaseInsensitive(Iterator->GetBookName(), BookName)) {
                std::cout << "\nFound book:\n";
                Iterator->DisplayBook();
                //case insensitive, if the book is named Harry Potter and user searched for  'harry potter' it'd still work.
                
                         //confirmation value, make sure they want to delete.
                char Confirmation;
                bool ValidConfirmation = false; //bool for loop

                while (!ValidConfirmation) {
                    std::cout << "\nConfirm deletion? (y/n): ";
                    std::cin >> Confirmation;
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //Clear buffer 
                      
                      
                      //make sure they don't enter anything else than y/n
                    if (Confirmation == 'y' || Confirmation == 'Y') {
                        Books.erase(Iterator); //delete from vector(Books)
                        std::cout << "Book deleted.\n";
                        ValidConfirmation = true;
                        Found = true;
                    } else if (Confirmation == 'n' || Confirmation == 'N') {
                        std::cout << "Deletion cancelled.\n";
                        ValidConfirmation = true;
                        Found = true;
                    } else {
                        std::cout << "Please enter only 'y' or 'n'.\n";
                    }
                }
                break;
            }
        }
           //if not found, cout message
        if (!Found) {
            std::cout << "Book not found.\n";
        }
    }
       
       //search by name function;
       
       //remaining functions opperate in a similar way.
       //check if the library is empty first, if so, return to main loop. if not; continue 
       
    void SearchByName() {
        if (Books.empty()) {
            std::cout << "Library is empty.\n";
            return;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //clear buffer 

        std::string BookName;
        std::cout << "Enter book name to search: ";
        std::getline(std::cin, BookName);  //no need for limitation since bookname could be anything.

        bool Found = false;
        for (const auto& CurrentBook : Books) {
            if (ContainsCaseInsensitive(CurrentBook.GetBookName(), BookName)) {
                CurrentBook.DisplayBook(); // if the book is found, use DisplayBook function defined earlier for output.
              
                Found = true;
            }
        }
          //book not found
        if (!Found) {
            std::cout << "Book not found.\n";
        }
    }
      //search by author's name function;
     
       //check if the library is empty first, if so, return to main loop. if not; continue 
       //get input from the user and check vector, if it contains the name, call displaybook function, if not display "no books found message"
       
       
       
    void SearchByAuthor() {
        
        //check if the library is empty.
        if (Books.empty()) {
            std::cout << "Library is empty.\n";
            return;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //clear buffer 
            
        std::string AuthorName;
        std::cout << "Enter author name to search: ";
        std::getline(std::cin, AuthorName); //get string, no need to limit like previously since unvalid input would not be involved earlier.
          
        bool Found = false;
        for (const auto& CurrentBook : Books) {
            if (ContainsCaseInsensitive(CurrentBook.GetAuthorName(), AuthorName)) {
                CurrentBook.DisplayBook(); //if the book is found, use display function defined earlier for output.
               
                Found = true;
            }
        }
       //if not found
        if (!Found) {
            std::cout << "No books found for this author.\n";
        }
    }
   //ListAllBooks function;
   
   //check if the library empty.
   //if so, return to main menu. if not, list books from vector
    void ListAllBooks() const {
        if (Books.empty()) {
            std::cout << "Library is empty.\n";
            return;
        }
        
        std::cout << "Library Collection:\n";
        std::cout << "===================\n";
           //for loop for text based interface, adds Book# for each book displayed.
        for (size_t Index = 0; Index < Books.size(); ++Index) {
            std::cout << "Book #" << Index + 1 << ":\n";
            Books[Index].DisplayBook();
            std::cout << "-------------------\n";
        }
    }
};
//main loop
int main() {
    bool Running = true;
    //create an object from the class so we can call the functions defined.
    Library library;

    std::cout << "Library Management System\n";
    

    while (Running) {
        std::cout << "1. Add Book\n";
        std::cout << "2. Delete Book\n";
        std::cout << "3. Search by Book Name\n";
        std::cout << "4. Search by Author\n";
        std::cout << "5. List All Books\n";
        std::cout << "6. Exit\n\n";
        std::cout << "Select option: ";

        int Choice;
        if (!(std::cin >> Choice) || std::cin.peek() != '\n') {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Try again.\n\n";
            continue;
        }

        std::cout << "\n";

        switch (Choice) {
            case 1:
            
            //add book function here
            
                library.AddBook();
                break;
            case 2:
            //delete book function here 
            
                library.DeleteBook();
                break;
            case 3:
            //search by name function here
            
                library.SearchByName();
                break;
            case 4:
            //search by author function here
                library.SearchByAuthor();
                break;
            case 5:
            //list all books funcion here
                library.ListAllBooks();
                break;
            case 6:
            
            //quit massage
            
                std::cout << "Goodbye!\n";
                Running = false;
                break;
                
                //invalid input
            default:
                std::cout << "Invalid option. Try again.\n\n";
        }
    }

    return 0;
}
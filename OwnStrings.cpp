#include <iostream>
using namespace std;

class StringNode {
    public:
        char data;
        StringNode* next;
        StringNode(char c) {
            data = c;
            next = nullptr;
        }
};

class OString {
    public:
        OString(); //Default constructor
        OString(const int length, const char* str); //Constructor from C-string
        StringNode* head;

        //Functions below
        void printStr();
        void destroyStr();
        int strLength();
        OString copyStr(OString original);
        int indexOf(char c);
        void replaceChar(char oldC, char newC);
        OString substring(int start, int length, OString original);
};

OString::OString() {
    head = nullptr;
}

OString::OString(const int length, const char* str)
{
    head = nullptr;
    if( length <=0 )
    {
        cout <<"Invalid String Length" << endl;
        return;
    }
    for( int i = length - 1; i >= 0; i--)
    {
        StringNode* node = new StringNode(str[i]);
        node->next = head;
        head = node;
    }
}

//Simple print function
void OString::printStr()
{
    StringNode* current = head;
    while( current != nullptr )
    {
        cout << current->data;
        current = current->next;
    }
    cout << endl;
}

void OString::destroyStr()
{
    StringNode* current = head;
    StringNode* nextNode;
    while( current != nullptr )
    {
        nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
}

int OString::strLength()
{
    int length = 0;
    StringNode* current = head;
    //Save character just in case
    char saved;
    while( current != nullptr)
    {
        //Need to check if /0 is next, because they need to not be counted
        if (saved == '\\' && current->data == '0')
        {
            length--;
            break;
        }
        length++;
        saved = current -> data;
        current = current -> next;

    }
    return length;
}

OString OString::copyStr(OString original)
{
    //Create a new OString to hod the copy
    OString copy;
    //Use a loop to copy each character from the origibnal to the copy
    StringNode* current = original.head;
    while( current != nullptr)
    {
        StringNode* newNode = new StringNode(current->data);
        //Insert the new node at the end of the copy string
        if( copy.head == nullptr)
        {
            copy.head = newNode;
        }
        else
        {
            StringNode* temp = copy.head;
            while( temp->next != nullptr)
            {
                temp = temp->next;
            }
            temp->next = newNode;
        }
        current = current->next;
    }
    return copy;
}

//index of function, find first occurence otherwise return -1
int OString::indexOf(char c)
{
    int index = 0;
    StringNode* current = head;
    while(current != nullptr)
    {
        if(current -> data == c)
        {
            return index;
        }
        else
        {
            index++;
            current = current -> next;
        }
    }
    return -1;
}

//Replacer function, replaces all instances of a character wuith another chareacter
void OString::replaceChar(char oldC, char newC)
{
    StringNode* current = head;
    while(current != nullptr)
    {
        if(current -> data == oldC)
        {
            current -> data = newC;
            current = current -> next;
        }
        else
            current = current -> next;
    }
}

//Substring funcyion, returns a new OString that is a substring of the original string
OString OString::substring(int start, int length, OString original)
{
    OString subStr;
    //Get into position first
    StringNode* current = original.head;
    for(int i = 0; i < start; i++)
    {
        if(current == nullptr)
        {
            cout <<"Start index out of bounds :(" << endl;
            return subStr;
        }
        current = current -> next;
    }

    //Create the substring while adding correct values
    //Remember to make it in reverse order
    char* temp = new char[length];
    for(int i = 0; i < length; i++)
    {
        if(current == nullptr)
        {
            cout <<"length index out of bounds :(" << endl;
            return subStr;
        }
        //Already in position
        //Time to start copying, INTO AN ARRAY FIRST
        temp[i] = current -> data;
        current = current -> next;
    }
    
    //Call the contructor
    subStr = OString(length, temp);
    delete[] temp;

    //Now this is where the copying begins
    return subStr;
}


int main() {
    int amount;
    cout << "Enter String Length" <<endl;
    cin >> amount;

    char* sampleStr = new char[amount + 1];
    cout << "Enter String Content" << endl;
    cin >> sampleStr;

    OString myString(amount, sampleStr);
    myString.printStr();
    cout << "String Length: " << myString.strLength() <<endl;

    cout << "Testing copy function" <<endl;
    OString copiedString = myString.copyStr(myString);
    copiedString.printStr();

    cout << "Testinng indexOf function, enter a character to find" << endl;
    char search;
    cin >> search;
    int found = myString.indexOf(search);
    if(found != -1)
        cout <<"Character found at index: " << found << endl;
    else
        cout << "Character not found in string" << endl;

    cout << "Testing repaceChar function, enter a character to replace and the new character" << endl;
    char oldC, newC;
    cin >> oldC >> newC;
    myString.replaceChar(oldC, newC);
    cout << "String after the replacement: ";
    myString.printStr();

    cout << "Testing substring function, enter start index and length" << endl;
    int start, length;
    cin >> start >> length;
    OString eeeeeeee = myString.substring(start, length, myString);
    cout << "Substring is: ";
    eeeeeeee.printStr();

    eeeeeeee.destroyStr();
    copiedString.destroyStr();
    myString.destroyStr();
    delete[] sampleStr;
    return 0;
}

//Compiled online via https://www.programiz.com/cpp-programming/online-compiler/
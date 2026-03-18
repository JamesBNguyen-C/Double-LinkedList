#include <iostream>
#include <fstream>
using namespace std;

class DLL
{
	public:
		struct node
		{
			int val;
			node* next;
			node* prev;
		};

	//constructor to initialize head/tail
	DLL()
	{
		head = nullptr;
		tail = nullptr;
	}

	//destructor
	~DLL()
	{
		node* tmp = head;
		while(tmp != nullptr)
		{
			node* next = tmp->next;
			delete tmp;
			tmp = next;
		}
	}

	//function to create a new node
	node* makenode(int data)
	{
		//create a new node
		node* newnode= new node; //dynamically allocated
		newnode->val = data;
		newnode->prev = nullptr;
		newnode->next = nullptr;

		return newnode;
	}

	void insertfront(int data)
	{
		node* newnode = makenode(data);
		if(head == nullptr)
		{
			head = newnode;
			tail = newnode;
		}
		else
		{
			newnode->next = head;
			head->prev = newnode;
			head = newnode;

		}
	cout << "inserted " << data << " into the front" << endl; 

	}
	//insert data at end of list
	void insertback(int data)
	{

		node* newnode = makenode(data);

		//if list is empty
		if(head == nullptr)
		{
			head = newnode;
			tail = newnode;
		}
		else //if list is not empty
		{
			//set last node's next pointer to newnode
			tail->next = newnode;
			newnode->prev = tail;
			tail = newnode;
		}
	cout << "inserted " << data << " into back of list"<< endl;
	}

	//deleting first node
	void deletefront()
	{
		//empty list
		if (head == nullptr)
		{
			cout << "cannot delete from empty list" << endl;
			return;
		}
		int temp = head->val;
		 if (head == tail) //one item in list
		{
			delete head;
			head = nullptr;
			tail = nullptr;
		}
		else //multiple in list
		{
			head = head->next; //set head to 2nd node
			delete head->prev; // set free memory to 1st node
			head->prev = nullptr;
		}
		cout << "deleted: " << temp << " from the list" <<endl ;
		return;
	}
	void deleteback()
	{
		//empty list
		if (tail == nullptr)
		{
			cout << "cannot delete from empty list" << endl;
			return;
		}
		int temp = tail->val;
		if(head == tail)
		{
			delete tail;
			head = nullptr;
			tail = nullptr;
		}
		else
		{
			node* former = tail; //set former as the tail
			tail = tail->prev; // set tail to 2nd to last node
			tail->next = nullptr;

			delete former; // set memory free to last node

		}
	cout<<"deleted: " << temp << " from the list" << endl;
	return;
	}

void scan(int data)
{

	node* tmp = head;

	while(tmp != nullptr)
	{

		if(tmp->val == data) //goes through list to find a value the same as data
			{
			cout << data << " is in the list" << endl;
				return;
			}
		tmp = tmp->next; //this right here moves to the next node in the list
		if(tmp == nullptr )
			cout << data << " is not in the list" <<endl;
	}

}

	//print all values on same line, space inbetween
	void printforwards()
	{
		node* tmp = head;
		cout << "list: ";

		while(tmp != nullptr) //while not at end of list
		{
			cout << tmp->val << " ";
			tmp = tmp->next; //move to next node
		}
	cout << endl;

	}
	void printreverse()
	{
		node* tmp = tail;
		cout << "list: ";

		while(tmp != nullptr)
		{
			cout << tmp->val << " ";
			tmp = tmp->prev;

		}
		cout << endl;

	}

	private:
		node* head;	// start of list
		node* tail; //end of list
};

int main(int argc, char* argv[])
{

	if(argc != 2)
	{
		cout << "no input file given." << endl;
		return 1;
	}

	ifstream infile(argv[1]);

	if(!infile)
	{
		cout << "file could not be opened" << endl;
		return 1;
	}

	DLL list;

	int command;

	while(infile >> command)
	{
		if(command == 1)
		{
			int data;
			if(infile >>data)
			list.insertfront(data);
		}
		if(command == 2)
		{
			list.deletefront();
		}
		if(command == 3)
		{
			int data;
			if(infile >> data)
				list.insertback(data);
			else
				cout << "error. no given value" << endl;
		}
		if(command == 4)
			list.deleteback();
		if(command == 5)
		{
			int data;
			if(infile >>data)
			list.scan(data);
		}
		if(command == 6)
			list.printforwards();
		if(command == 7)
			list.printreverse();
		if(command == 0)
		{
			cout << "Exiting out of program." << endl;
			infile.close();
		}
	}

	return 0;
}

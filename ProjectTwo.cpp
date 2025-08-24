// ProjectTwo.cpp 
//Ashley Molina-Runez

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include <limits>

using namespace std;

// Function Trim for s:String points to String
//Remove whitespace from the beginning and end of a string
//Input: string s
//Display string with no leading or trailing spaces

static inline std::string trim(string s) {
	auto notSpace = [](unsigned char ch) { return !std::isspace(ch);
	};
	s.erase(s.begin(), std::find_if(s.begin(), s.end(), notSpace));
	s.erase(std::find_if(s.rbegin(), s.rend(), notSpace).base(), s.end());
	return s;
}

static inline void to_upper_inplace(string& s) {
	for (auto& ch : s) ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
}

static std::vector<string> splitCSV(const string& line) {
	vector<string> out;
	string token;
	stringstream ss(line);
	while (std::getline(ss, token, ',')) out.push_back(trim(token));
	return out;
}

 //define struct to read course file information
struct Course {
	
	string courseId; //courseId
	string courseName;//courseName
	vector<string> preReq_courseId; //vector to hold preReq Id's

};



//Define nodes for vector data structure to show Courses in a courseList
struct Node {
	string key;//course used for ordering
	Course value; 
	Node* left;
	Node* right;
	Node(const Course& c)
		:
	key(c.courseId), value(c), left(nullptr), right(nullptr) {}

};



//struct Binary Search Tree			
//      	newNode points to New Node
//      	newNode key points to courseId
//       	newNode value points to course		
//     	newNode left points to Null
//		newNode right points to Null
//   If the tree root points to Null Then
//		tree root points to newNode
// 		Return
//  current node points to the tree root
// While true
//	    If newNode key is less than current key Then
//	        If current left points to Null Then
//		current left points to newNode
//		Return
//.          Else
//		  current node points to current left
//	       Else if newNode key is greater than the current key Then
//	          If current right points to Null Then
//		current right points to newNode
//		Return
//	       Else
//		current node points to current right
//	       Else
//		current value points to course
//	Return		

struct BinarySearchTree {//Define BST
	Node* root = nullptr; //root equals nullptr

	//function to insert course objects in BST
	void insertNode(const Course& course) {
		Node* newNode = new Node(course);
		if (root == nullptr) {
			root = newNode;
			return;
		}

		Node* curr = root;
		while (true) {
			if (newNode->key < curr->key) {
				if (curr->left == nullptr) {
					curr->left = newNode;
					return;
				}
				else {
					curr = curr->left;
				}
			}
			else if (newNode->key > curr->key) {
				if (curr->right == nullptr) {
					curr->right = newNode;
					return;
				}
				else {
					curr = curr->right;
				}
			}
			else {
				curr->value = course;
				delete newNode;
				return;
			}
		}
	}

	//search course by key
	//      current node points to tree root
//      While current node is not equal to Null
//          If key equals current key Then
//              Return current node
//          Else If key is less than current key Then
//              current node points to current left node
//          Else
//              current node points to current right node
//      End Loop
//      Return Null


	Node* findNode(const string& key) const {
		Node* current = root;
		while (current != nullptr) {
			if (key == current->key)
				return current;
			else if (key < current->key) current = current->left;
			else current = current->right;
		}
		return nullptr;
	}

	//print alphanumeric by courseId
	// Create Function called printCourseList()
//      PRINT "Course List (BinarySearchTree):"
//      Call inOrderTraversal(tree.root)
//
// Function inOrderTraversal(node)
//      If node equals null Then
//	Return
//      Call inOrderTraversal(left node)
//      Print node value of courseId, and  node value for courseName
//      Call inOrderTraversal(right node)

	void inOrderTraversal(Node* node) const { //inOrderTraversal function
		if (node == nullptr) //node equals nullptr
			return;
		inOrderTraversal(node->left); //call inOrderTraversal for left node
		std::cout << node->value.courseId << "-" << node->value.courseName << '\n'; //print node values for courseId and courseName 
		inOrderTraversal(node->right);//call inOrderTraversal for left node
	}
};
//initialize the file using the given CSV path
//if file cannot be opened, Then display error
//return

bool loadCourses(const string& csvPath, BinarySearchTree& bst) {
	ifstream f(csvPath);
	if (!f.is_open()) {
		cout << "Errors found: Unable to open file\n";
		return false;
	}

	string line;
	while (getline(f, line)) {
		line = trim(line);
	if (line.empty()) 
		continue;
	
	if (line.find(',') == string::npos)
		continue;
//split lines into section using comma delimiter
	vector<string> t = splitCSV(line);
	if (t.size() < 2 || t[0].empty() || t[1].empty()) {//if the line contains empty or missing course information
		cout << "Error: Course is missing courseId or courseName -> " << line << '\n';
		continue;
}
//Define how course information is read
Course c;
c.courseId = t[0];
c.courseName = t[1];
to_upper_inplace(c.courseId);

for (size_t i = 2; i < t.size(); ++i) {
	if (!t[i].empty()) {
		to_upper_inplace(t[i]);
		c.preReq_courseId.push_back(t[i]);
	}
  }
	bst.insertNode(c);
}

f.close();
return true;

}

// //      query points to Trim(courseNumber)
//      node points to findNode(courses, query)             
//      If node points to Null Then
//          Print "Course not found."
//          Return
//      course points to node value
//      Display courseId and courseName
//      If size of preReq_courseId equals 0 Then
//          Print "Prerequisites: None found"
//          Return
//      Print  “Prerequisites:”
//      For each prereq_courseId  In course.preReq_courseId
//         preReq Node points to findNode(courses, prereq_courseId)      
//          If preReq Node is not equal to Null Then
//              Print Node value for courseId and preReq Node value for courseName
//          Else
//              Print  preReq_courseId is missing    
//      End Loop

void searchCourse(const BinarySearchTree& courses, const string& courseNumber) {
	string query = trim(courseNumber);
	to_upper_inplace(query);
	Node* node = courses.findNode(query);

	if (node == nullptr) { //if node points to nullptr 
		cout << "Course not found.\n"; //display course not found
		return;
	}
	const Course& course = node->value;
	cout << course.courseId << "-" << course.courseName << '\n';
	cout << "Prerequisites:\n";
	if (course.preReq_courseId.empty()) {
		cout << "None\n";
	} else {
		for (const auto& pid : course.preReq_courseId) {
			Node* pNode = courses.findNode(pid);
			if (pNode != nullptr) {
				cout << " " << pNode->value.courseId
					<< " - " << pNode->value.courseName << '\n';
			} else {
				cout << " " << pid << " (missing)\n";

			}
		}
	}
}

//print alphanumeric course list
void printCourseList(const BinarySearchTree& tree) {
	cout << "Course List:\n";
	tree.inOrderTraversal(tree.root);
}

//Create Menu

// While true
   //  Print “Option 1: Load file data into data structure.” 
   //  Print “Option 2: Print Course List
   //  Print “Option 3: Print Course 
   //  Print “Option 9: Exit program.”
   //  Print “Enter your choice:”
   //
   //  If choice equals Option 1 Then
   //      Print “Loading data structure”
   //      Call loadCourses()
   //      Print “Courses successfully loaded.”
   //  Else if Choice equals Option 2 Then
   //      Print “What course do you want to know about? :”
   //      Call printCourseList()
   //  Else if Choice equals Option 3 Then
   //      Print “Enter course number:”
   //      Read courseNumber
   //      Call searchCourse(courseNumber)
   //  Else if Choice equals 9 Then
   //      Print “Exiting program.”
   //  Else
   //      Print “Invalid choice, please enter a valid choice.”
   // End loop
//main menu
int main() {
	BinarySearchTree bst;

	cout << "Welcome to the course planner.\n\n";

	while (true) {
		cout << "Option 1: Load data structure.\n";
		cout << "Option 2: Print course list.\n";
		cout << "Option 3: Print course.\n";
		cout << "Option 9: Exit Program\n\n";
		cout << "What would you like to do? : ";

		int choice = 0;
		if (!(cin >> choice)) {
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid choice, please entered a valid choice.\n";
			continue;
		}

		if (choice == 1) {
			cout << "Enter the course data file name: ";

			string filename;
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			getline(cin, filename);
			filename = trim(filename);
			
			if (loadCourses(filename, bst)) {
				cout << "Courses successfully loaded.\n\n";
			} else {
				cout << "Failed to load courses.\n";
			}
		} 
		else if (choice == 2) {
			cout << "\nHere is a sample schedule:\n\n";
			printCourseList(bst);
			cout << "\n";
		}
		else if (choice == 3) {
			cout << "What course do you want to know about? ";
			string courseNumber;
			cin >> courseNumber;
			cout << "\n";
			searchCourse(bst, courseNumber);
			cout << "\n";
		}
		 else if (choice == 9) {
			cout << "Thank you for using the course planner!\n";
			break;
		}
		else {
			cout << "Invalid choice, please enter a valid choice.\n\n";
		}
	}

	return 0;
}

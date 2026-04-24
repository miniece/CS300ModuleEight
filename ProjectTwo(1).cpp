// ============================================================
// ProjectTwo.cpp
// ABCU Academic Advising Assistance Program
// CS-300 | Southern New Hampshire University
//
// Data Structure: Binary Search Tree (BST)
// Courses are stored by courseNumber (alphanumeric key).
// In-order traversal of the BST yields courses sorted
// alphanumerically, satisfying Option 2 with no extra sort step.
// ============================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// ============================================================
// Course struct
// Holds a course number, course name, and a list of prereqs.
// ============================================================
struct Course {
    string courseNumber;    // "CSCI300"
    string courseName;      // "Introduction to Algorithms"
    vector<string> prereqs; // {"CSCI200", "MATH201"}
};

// ============================================================
// BST Node
// ============================================================
struct Node {
    Course course;
    Node* left;
    Node* right;

    // Constructor
    Node(Course c) : course(c), left(nullptr), right(nullptr) {}
};

// ============================================================
// BinarySearchTree class
// ============================================================
class BinarySearchTree {
private:
    Node* root;

    // Helper: recursive insert
    Node* insertHelper(Node* node, Course course) {
        if (node == nullptr) {
            return new Node(course);
        }
        // Compare alphanumerically (case-insensitive via stored uppercase)
        if (course.courseNumber < node->course.courseNumber) {
            node->left = insertHelper(node->left, course);
        } else if (course.courseNumber > node->course.courseNumber) {
            node->right = insertHelper(node->right, course);
        }
        // Duplicate course numbers are ignored
        return node;
    }

    // Helper: in-order traversal prints sorted list
    void inOrderHelper(Node* node) const {
        if (node == nullptr) {
            return;
        }
        inOrderHelper(node->left);
        cout << node->course.courseNumber << ", " << node->course.courseName << endl;
        inOrderHelper(node->right);
    }

    // Helper: search by courseNumber
    Node* searchHelper(Node* node, const string& courseNumber) const {
        if (node == nullptr) {
            return nullptr;
        }
        if (courseNumber == node->course.courseNumber) {
            return node;
        }
        if (courseNumber < node->course.courseNumber) {
            return searchHelper(node->left, courseNumber);
        }
        return searchHelper(node->right, courseNumber);
    }

    // Helper: recursive destructor
    void destroyHelper(Node* node) {
        if (node != nullptr) {
            destroyHelper(node->left);
            destroyHelper(node->right);
            delete node;
        }
    }

public:
    BinarySearchTree() : root(nullptr) {}

    ~BinarySearchTree() {
        destroyHelper(root);
    }

    // Insert a course into the BST
    void insert(Course course) {
        root = insertHelper(root, course);
    }

    // Print all courses in alphanumeric (in-order) sequence
    void printCourseList() const {
        inOrderHelper(root);
    }

    // Search for a course by courseNumber; returns nullptr if not found
    Course* search(const string& courseNumber) {
        Node* result = searchHelper(root, courseNumber);
        if (result != nullptr) {
            return &result->course;
        }
        return nullptr;
    }

    // Returns true if the BST contains at least one course
    bool isEmpty() const {
        return root == nullptr;
    }
};

// ============================================================
// Utility: convert a string to uppercase in-place
// Used so course-number lookups are case-insensitive.
// ============================================================
string toUpperCase(const string& str) {
    string upper = str;
    transform(upper.begin(), upper.end(), upper.begin(), ::toupper);
    return upper;
}

// ============================================================
// Utility: trim leading/trailing whitespace and \r from a string
// ============================================================
string trim(const string& str) {
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}

// ============================================================
// loadDataStructure
// Reads the CSV file and populates the BST.
// Each line format: courseNumber, courseName[, prereq1[, prereq2...]]
// Returns true on success, false on any file/format error.
// ============================================================
bool loadDataStructure(const string& fileName, BinarySearchTree& bst) {
    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "Error: Could not open file \"" << fileName << "\". "
             << "Please verify the file name and try again." << endl;
        return false;
    }

    // First pass: collect all valid course numbers for prereq validation
    vector<string> validCourseNumbers;
    string line;
    while (getline(file, line)) {
        line = trim(line);
        if (line.empty()) continue;
        stringstream ss(line);
        string token;
        getline(ss, token, ',');
        token = trim(token);
        if (!token.empty()) {
            validCourseNumbers.push_back(toUpperCase(token));
        }
    }

    // Second pass: parse and insert courses
    file.clear();
    file.seekg(0);

    int lineNumber = 0;
    bool anyError = false;

    while (getline(file, line)) {
        lineNumber++;
        line = trim(line);
        if (line.empty()) continue;

        stringstream ss(line);
        vector<string> tokens;
        string token;

        while (getline(ss, token, ',')) {
            tokens.push_back(trim(token));
        }

        // A valid line must have at least courseNumber and courseName
        if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
            cout << "Warning: Line " << lineNumber
                 << " is malformed and was skipped." << endl;
            anyError = true;
            continue;
        }

        Course course;
        course.courseNumber = toUpperCase(tokens[0]);
        course.courseName   = tokens[1];

        // Parse any prerequisite columns (index 2 onward)
        for (size_t i = 2; i < tokens.size(); ++i) {
            if (tokens[i].empty()) continue;

            string prereqUpper = toUpperCase(tokens[i]);

            // Validate that the prereq exists in the file
            bool found = false;
            for (const string& cn : validCourseNumbers) {
                if (cn == prereqUpper) { found = true; break; }
            }
            if (!found) {
                cout << "Warning: Prerequisite \"" << prereqUpper
                     << "\" on line " << lineNumber
                     << " does not match any course in the file and was skipped." << endl;
                anyError = true;
            } else {
                course.prereqs.push_back(prereqUpper);
            }
        }

        bst.insert(course);
    }

    file.close();

    if (!anyError) {
        cout << "Data loaded successfully." << endl;
    } else {
        cout << "Data loaded with warnings (see above)." << endl;
    }
    return true;
}

// ============================================================
// printCourseList
// Prints all courses in alphanumeric order via BST in-order.
// ============================================================
void printCourseList(BinarySearchTree& bst) {
    if (bst.isEmpty()) {
        cout << "No data loaded. Please use Option 1 to load the data file first." << endl;
        return;
    }
    cout << "\nHere is a sample schedule:\n" << endl;
    bst.printCourseList();
    cout << endl;
}

// ============================================================
// printCourseInfo
// Prompts for a course number and displays its info + prereqs.
// ============================================================
void printCourseInfo(BinarySearchTree& bst) {
    if (bst.isEmpty()) {
        cout << "No data loaded. Please use Option 1 to load the data file first." << endl;
        return;
    }

    string input;
    cout << "What course do you want to know about? ";
    cin >> input;
    cin.ignore();

    string courseUpper = toUpperCase(input);
    Course* course = bst.search(courseUpper);

    if (course == nullptr) {
        cout << "Course \"" << courseUpper << "\" was not found." << endl;
        return;
    }

    // Print course number and name
    cout << course->courseNumber << ", " << course->courseName << endl;

    // Print prerequisites (if any)
    if (course->prereqs.empty()) {
        cout << "Prerequisites: None" << endl;
    } else {
        cout << "Prerequisites: ";
        for (size_t i = 0; i < course->prereqs.size(); ++i) {
            cout << course->prereqs[i];
            if (i < course->prereqs.size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

// ============================================================
// displayMenu
// Prints the main menu options to the console.
// ============================================================
void displayMenu() {
    cout << "\n   1. Load Data Structure." << endl;
    cout << "   2. Print Course List." << endl;
    cout << "   3. Print Course." << endl;
    cout << "   9. Exit" << endl;
    cout << "\nWhat would you like to do? ";
}

// ============================================================
// main
// Entry point; drives the menu loop.
// ============================================================
int main() {
    BinarySearchTree bst;   // The BST that holds all courses
    int choice = 0;

    cout << "Welcome to the course planner." << endl;

    // Menu loop — runs until the user selects 9
    while (choice != 9) {
        displayMenu();

        // Read input; guard against non-integer entry
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a number." << endl;
            continue;
        }
        cin.ignore(); // consume trailing newline

        switch (choice) {

            case 1: {
                // Prompt for file name and load into BST
                string fileName;
                cout << "Enter the file name to load: ";
                getline(cin, fileName);
                fileName = trim(fileName);
                loadDataStructure(fileName, bst);
                break;
            }

            case 2:
                // Print all courses alphanumerically
                printCourseList(bst);
                break;

            case 3:
                // Print individual course info
                printCourseInfo(bst);
                break;

            case 9:
                // Exit — loop condition handles this
                break;

            default:
                // Any other number is invalid
                cout << choice << " is not a valid option." << endl;
                break;
        }
    }

    cout << "Thank you for using the course planner!" << endl;
    return 0;
}

// -----------------------------------------------------
// File: CommitHistory.cpp
// Name: Mustafa Chaudhry
// Course: Data Structures - C++
// Description:
//   Implements all methods for the CommitHistory class.
//   Each method simulates Git-like version control
//   behavior using a singly linked list.
//
//   Functions Implemented:
//   - commit()      → Add a commit (insert at end)
//   - log()         → Display commit history
//   - reset()       → Remove last commit
//   - merge()       → Combine two histories into new one
//   - gitShow()     → Search for a commit by hash value
//   - ~CommitHistory() → Destructor to free memory
// ======================================================



// header that defines the class and struct
#include "CommitHistoryy.h"
// library for rand() to generate random hash values
#include <cstdlib>

// Bring specific std names into scope to avoid writing std:: repeatedly
using std::string;
using std::cout;
using std::endl;

// -----------------------------------------------
// Function: CommitHistory::commit
// Purpose:  Append a new commit node at the end
//           of the linked list representing history
// ===============================================
void CommitHistory::commit(const string& message) {

    // Generate a pseudo-random integer to simulate a unique commit hash
    int hash = rand() % 10000;

    // Dynamically create a new Commit node containing the hash and message
    Commit* n = new Commit(hash, message);

    // If the list is empty (no head yet)...
    if (!head) {
        // ...make this node the head (first element)
        head = n;
    }

    // Otherwise, traverse to the last node in the list
    else {
        Commit* cur = head;

        // Move forward until reaching the last node (next is null)
        while (cur->next)
            cur = cur->next;

        // Link the new node at the end of the chain
        cur->next = n;
    }

    // Confirm to the user that a commit was added
    cout << "Commit added: [" << hash << "] " << message << endl;
}

// -----------------------------------------------
// Function: CommitHistory::log
// Purpose:  Display all commits in order, showing
//           how they connect through arrows
// ===============================================
void CommitHistory::log() const {

    // If no commits exist, show that history is empty
    if (!head) {
        cout << "(empty history)" << endl;
        return;
    }

    // Start traversal from the first node
    const Commit* cur = head;

    // Loop through all commits until reaching the end
    while (cur) {
        // Print this commit's hash and message
        cout << "[" << cur->hash << "] " << cur->message;

        // Print an arrow if another commit follows
        if (cur->next)
            cout << " <- ";

        // Move to the next commit
        cur = cur->next;
    }

    // End with a newline after displaying the full chain
    cout << endl;
}

// -----------------------------------------------
// Function: CommitHistory::reset
// Purpose:  Remove the most recent (last) commit
// ===============================================
void CommitHistory::reset() {

    // If there are no commits, print a message and exit
    if (!head) {
        cout << "No commits to reset." << endl;
        return;
    }

    // If only one commit exists...
    if (!head->next) {
        // ...delete that single commit
        delete head;

        // Set head to null to mark the list as empty
        head = nullptr;

        // Print confirmation
        cout << "Last commit removed (reset)." << endl;
        return;
    }

    // If multiple commits exist, find the second-to-last node
    Commit* prev = head;

    // Stop when prev->next is the last node
    while (prev->next->next)
        prev = prev->next;

    // Delete the last node in memory
    delete prev->next;

    // Disconnect it from the list
    prev->next = nullptr;

    // Print confirmation message
    cout << "Last commit removed (reset)." << endl;
}

// -----------------------------------------------
// Function: CommitHistory::merge
// Purpose:  Create and return a NEW CommitHistory
//           that copies all commits from branch1,
//           then all from branch2
// ===============================================
CommitHistory CommitHistory::merge(const CommitHistory& b1, const CommitHistory& b2) {

    // Create an empty history for the merged result
    CommitHistory out;

    // Copy all commits from the first branch
    const Commit* cur = b1.head;
    while (cur) {
        // Append each commit to the new list
        out.commit(cur->message);
        cur = cur->next;
    }

    // Then copy all commits from the second branch
    cur = b2.head;
    while (cur) {
        out.commit(cur->message);
        cur = cur->next;
    }

    // Inform user that merging completed successfully
    cout << "Branches merged." << endl;

    // Return the new merged commit history
    return out;
}

// -----------------------------------------------
// Function: CommitHistory::gitShow
// Purpose:  Search through the list for a commit
//           matching the given hash and print it
// ===============================================
void CommitHistory::gitShow(int hash) const {

    // Start searching from the first commit
    const Commit* current = head;

    // Traverse every node in the list
    while (current) {

        // Check if current node matches the given hash
        if (current->hash == hash) {

            // If found, print confirmation
            cout << "Commit found!" << endl;

            // Display the commit details
            cout << "[" << current->hash << "] " << current->message << endl;

            // Exit after finding the correct commit
            return;
        }

        // Continue searching the rest of the list
        current = current->next;
    }

    // If we reach this point, no commit matched the hash
    cout << "No commit found with hash: " << hash << endl;
}

// -----------------------------------------------------
// Destructor: CommitHistory::~CommitHistory
// Purpose:    Delete all commits (nodes) in memory
//             to prevent memory leaks when program ends
// =====================================================
CommitHistory::~CommitHistory() {

    // Start from the head of the list
    Commit* cur = head;

    // Keep deleting until all nodes are freed
    while (cur) {

        // Save pointer to next node before deleting
        Commit* nxt = cur->next;

        // Delete current node
        delete cur;

        // Move to next node
        cur = nxt;
    }

    // After deleting all nodes, mark list as empty
    head = nullptr;
}
//pasted from vscode

#include "llrec.h"

//*********************************************
// Provide your implementation of llpivot below
//*********************************************

void llpivot(Node*& head, Node*& smaller, Node*& larger, int pivot)
{
    //base case
    if (head == nullptr) {
        smaller = nullptr;
        larger = nullptr;
        return;
    }

    Node* rest = head->next;
    head->next = nullptr;

    //recursive call
    llpivot(rest, smaller, larger, pivot);


    //determine what side node goes to
    if (head->val <= pivot) {
        head->next = smaller;
        smaller = head;
    } else {
        head->next = larger;
        larger = head;
    }

    head = nullptr;
}



#include <algorithm>
#include <stack>
#include <vector>
#include <cstdlib>
#include <iostream>
#include <cctype>
#include <string>


std::vector<int> asteroidCollision (std::vector<int> asteroids)
{
    std::stack<int> asteroid_holder;
    std::vector<int> result;

    if (asteroids.empty()) return {};

    asteroid_holder.push(asteroids.back());

    bool survived = true;

    for(int i = (int)asteroids.size()-2; i>=0; i--)
    {



     while(!asteroid_holder.empty()
               && asteroids[i] >0 
               && asteroid_holder.top() < 0)
        {

            if(std::abs(asteroids[i]) == std::abs(asteroid_holder.top()))
            {
                asteroid_holder.pop();
                survived = false;
                break;
            }

            else if(std::abs(asteroids[i]) > std::abs(asteroid_holder.top()))
            {
                asteroid_holder.pop();
            }

            else {
                survived = false;
                break;
            }
            

    }
    if(survived){
    asteroid_holder.push(asteroids[i]);
    }
    else{
        survived = true;
    }

}

    while(!asteroid_holder.empty())
    {
        result.push_back(asteroid_holder.top());
        asteroid_holder.pop();
    }

    return result;
}



int reversePolishNotation (std::vector<std::string> operation)
{
    std::vector<std::string> operands = {"+", "-", "*", "/"};
    int result = 0;
    std::stack<int> numHolder;
    int num = 0;

    for(int i = 0; i <(int)operation.size(); i++)
    {

        if(std::find(operands.begin(), operands.end(), operation[i]) != operands.end())
        {

            int leftOperand = numHolder.top();
            numHolder.pop();
            int rightOperand = numHolder.top();
            numHolder.pop();

            if(operation[i] == "+")
                {
                    int sum = rightOperand + leftOperand;
                    numHolder.push(sum);

                }

            if(operation[i] == "*")
                {
                    int product = rightOperand * leftOperand;
                    numHolder.push(product);
                
                }
            if(operation[i] == "-")
                {
                    int difference = rightOperand - leftOperand;
                    numHolder.push(difference);
                
                }
            if(operation[i] == "/")
                {
                    int remainder = rightOperand / leftOperand;
                    numHolder.push(remainder);
                
                }

        }
        else{
            numHolder.push( std::stoi(operation[i]));
        }


    }

    result = numHolder.top();
    numHolder.pop();
    return result;

}





struct ListNode
{

    int value;
    ListNode* next;

};

ListNode* reverseLinkedList(ListNode* node)
{
    if(node == nullptr)
    {
        return;
    }
    
    ListNode* pointer_A = node;
    ListNode* pointer_B = pointer_A->next;

    pointer_A->next = NULL;

    while(pointer_B != NULL)
    {
        ListNode* temp = pointer_B->next;
        pointer_B->next = pointer_A;
        pointer_A = pointer_B;
        pointer_B = temp;
    }

    return pointer_A;
  
}

struct ListNode
{

    int value;
    ListNode* next;

};

ListNode* middleNode(ListNode* head)
{
    ListNode* fastPointer = head;
    ListNode* slowPointer = head;

    while(fastPointer != nullptr && fastPointer->next != nullptr)
    {
        fastPointer = fastPointer->next->next;
        slowPointer = slowPointer->next;
    }

    return slowPointer;

}


bool hasCycle(ListNode* head) 
{
     
    ListNode* fastPointer = head;
    ListNode* slowPointer = head;

    while(fastPointer != nullptr && fastPointer->next != nullptr)
    {

        fastPointer = fastPointer->next->next;


        if(fastPointer == slowPointer)
        {
            return true;
        }

        slowPointer = slowPointer->next;
    }

    return false;



}


ListNode* mergeTwoLists(ListNode* list1, ListNode* list2)

{


    if(list1 == nullptr && list2 == nullptr)
    {
        return nullptr;
    }

    else if(list1 == nullptr)
    {
        return list2;
    }

    else if (list2 == nullptr){
        return list1;
    }

    ListNode* merger = (list1->value <= list2->value)? list1 : list2;
    ListNode* mergee = (list1->value > list2->value)? list1 : list2;

    ListNode* head = merger;

        



    while(mergee != nullptr)
     {

        if(merger->next == nullptr)
        {
            ListNode* temp = mergee->next;
            merger->next = mergee;
            mergee->next = nullptr;
            mergee = temp;

        }
        else if(merger->next->value > mergee->value)
        {
            ListNode* temp = mergee->next;
            ListNode* m_next = merger->next;
            merger->next = mergee;
            mergee->next = m_next;
            mergee = temp;
        }

        else{
            merger = merger->next;
        }

     }


     return head;


}


ListNode* removeNthFromEnd(ListNode* head, int n)
{
    ListNode* fastPointer = head;
    ListNode* slowPointer = head;

    // Move fast pointer n nodes ahead
    for (int i = 0; i < n; i++)
    {
        fastPointer = fastPointer->next;
    }

    // If fast reaches nullptr, remove the head
    if (fastPointer == nullptr)
    {
        ListNode* newHead = head->next;
        delete head;
        return newHead;
    }

    // Move both pointers until fast reaches the last node
    while (fastPointer->next != nullptr)
    {
        fastPointer = fastPointer->next;
        slowPointer = slowPointer->next;
    }

    // Remove the target node
    ListNode* temp = slowPointer->next;
    slowPointer->next = temp->next;
    delete temp;

    return head;
}

void reorderList(ListNode* head) {

    //find the middle pointer

    ListNode* middle = middleNode(head);
    ListNode* secondHead = middle->next;;


    //break the list

    ListNode* curr = head;
    while(curr != middle)
    {
        curr = curr->next;
    }

    curr->next = nullptr;

    //reverse the broken List

    secondHead = reverseLinkedList(secondHead);

    //merge

    curr = head;
    ListNode* s_curr = secondHead;

    while( s_curr != nullptr )
    {
        ListNode* temp = s_curr->next;
        ListNode* temp2 = curr->next;
        curr->next = s_curr;
        s_curr->next = temp2;
        s_curr = temp;
        curr = temp2;
    }



}



std::vector<int> arraySelfMultiplication(std::vector<int> nums)
{
    std::vector<int> answer (nums.size(), 0);

    int suffix = 1;
    int prefix = 1;

    for(int i=0; i<(int)nums.size(); i++)
    {
        answer[i] = prefix;
        prefix *= nums[i];

    }

    for(int i=(int)nums.size()-1; i>=0; i--)
    {

        answer[i] *= suffix;
        suffix *= nums[i];
    }

    return answer;
}
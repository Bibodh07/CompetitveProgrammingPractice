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



struct LinkedList
{

    int value;
    LinkedList* next;

};

LinkedList* reverseLinkedList(LinkedList* node)
{
    if(node == nullptr)
    {
        return;
    }
    
    LinkedList* pointer_A = node;
    LinkedList* pointer_B = pointer_A->next;

    pointer_A->next = NULL;

    while(pointer_B != NULL)
    {
        LinkedList* temp = pointer_B->next;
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
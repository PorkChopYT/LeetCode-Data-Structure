// https://leetcode.com/problems/add-two-numbers/description/?envType=problem-list-v2&envId=linked-list
// Iterate the whole link list from LSB, don't forget the carry.

/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     struct ListNode *next;
 * };
 */
struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2) {
    struct ListNode *head = NULL;
    struct ListNode *cur = NULL;
    int carry = 0;

    while(l1 != NULL || l2 != NULL || carry != 0) {
        int sum = carry;

        // Add the current digit from L1.
        if(l1 != NULL) {
            sum += l1->val;
            l1 = l1->next;
        }

        // Add the current digit from L2.
        if(l2 != NULL) {
            sum += l2->val;
            l2 = l2->next;
        }

        // Calculate the current digit and the carry for the next position.
        struct ListNode *node = malloc(sizeof(struct ListNode));
        node->val = sum % 10;
        node->next = NULL;
        carry = sum / 10;

        // Keep track of the head node and append new nodes to the answer list.
        if(head == NULL) {
            head = node;
            cur = node;
        }
        else {
            cur->next = node;
            cur = cur->next;
        }
    }

    return head;
}

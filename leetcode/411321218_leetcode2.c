struct ListNode* addTwoNumbers(struct ListNode* l1, struct ListNode* l2) {
    struct ListNode* add(struct ListNode* l1, struct ListNode* l2, int add_num) {
        if(l1==NULL && l2==NULL && add_num==0) return NULL;
        struct ListNode* node = (struct ListNode*)malloc(sizeof(struct ListNode));
        int sum=add_num;
        if(l1 && l2) sum=sum+l1->val+l2->val;
        else if(l1) sum+=l1->val;
        else if(l2) sum+=l2->val;
        node->val=sum%10;
        node->next=add( (l1) ? l1->next : NULL,(l2) ? l2->next : NULL,sum/10);
        return node;
    }
    return add(l1,l2,0);
}
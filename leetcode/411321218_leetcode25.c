struct ListNode* reverseKGroup(struct ListNode* head, int k) {
    int count=0,temp[k];
    struct ListNode *current=head,*result=head;
    while(1){
        if(count<k && current){
            temp[count]=current->val;
            current=current->next;
            count++;
        }
        else if(count==k){
            for(count-=1;count>=0;count--){
                result->val=temp[count];
                result=result->next;
            }
            count=0;
        }
        else if(!current) return head;
    }
}
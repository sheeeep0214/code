#include <limits.h>
int max(int a, int b) {
    if (a > b) return a;
    return b;
}
int maxroad(struct TreeNode* root,int *maxsum) {
    if(root==NULL) return 0;
    int addleft=max(0,maxroad(root->left,maxsum));
    int addright=max(0,maxroad(root->right,maxsum));
    *maxsum=max(*maxsum,addleft+addright+root->val);
    return root->val+max(addleft,addright);
}
int maxPathSum(struct TreeNode* root) {
    int maxsum=INT_MIN;
    maxroad(root,&maxsum);
    return maxsum;
}
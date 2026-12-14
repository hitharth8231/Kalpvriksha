long largestRectangle(int h_count, int* h) {

    int *stack = malloc(h_count*sizeof(int));
    
    int top =-1;
    long maxArea =0;
    
    for(int i=0;i<=h_count;i++)
    {
        int curr;
        
        if(i==h_count)
        {
            curr=0;
        }
        else{
            curr = h[i];
        }
        
        while(top != -1 &&h[stack[top]]>=curr)
        {
            int height = h[stack[top]];
            top--;
            
            int width;
            
            if(top == -1)
            {
                width =i;
            }
            else{
                width = i-stack[top]-1;
            }
            
            long area = height*width;
            
            if(area>maxArea)
            {
                maxArea = area;
            }
        }
        stack[++top] = i;
    }
    free(stack);
    return maxArea;
}



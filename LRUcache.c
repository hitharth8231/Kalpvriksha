#include<stdio.h>
#include<stdlib.h>


typedef struct Cache
{
    int data;
    char name[51];
    struct Cache *next;
    struct Cache *prev;

} Cache;

typedef struct HashMap
{
    int key;
    Cache *address;
   struct HashMap *next;
}HashMap;

HashMap *Hash[1009];

int hashFunction(int key)
{
    return key%1009;
}

Cache *searchHashMap(int key)
{
    int index = hashFunction(key);
    HashMap *traversal = Hash[index];

    while(traversal != NULL)
    {
        if(traversal->key == key)
        {
            return traversal->address;
        }
        traversal = traversal->next;
    }
    return NULL;
}

int insertHashMap(int key, Cache *address)
{
    int index = hashFunction(key);

    HashMap *newNode = malloc(sizeof(*newNode));

    if(newNode == NULL)
    {
        return 1;
    }

    newNode->key = key;
    newNode->address = address;

    newNode->next = Hash[index];
    Hash[index] = newNode;

    return 0;
}

int deleteHashMap(int key)
{
    
    int index = hashFunction(key);
  
    HashMap *temp = Hash[index];
    HashMap *prev = NULL;

    if(temp == NULL)
    {
        return 1;
    }

    if(Hash[index]->key == key)
    {
        Hash[index] = temp->next;
        free(temp);
        return 0;
    }
    while( temp != NULL && temp->key != key )
    {
        prev = temp;
        temp = temp->next;
    }

    if(temp != NULL)
    {
        prev->next = temp->next;
        free(temp);
        return 0;
    }

    return 1;
}
int main()
{
    int size = 0;
    int choice;
    int elements = 0;

    Cache *dummy = malloc(sizeof(*dummy));
    Cache *tail = NULL;
    if(dummy == NULL)
    {
        printf("Memory Not Alloted!");
        return 1;
    }
    dummy->prev = NULL;
    dummy->next = NULL;


    do
    {
    printf("----Menu----\n");
    printf("1.Create Cache.\n");
    printf("2.Put in cache.\n");
    printf("3.Get from cache.\n");
    printf("4.Exit\n");

    printf("Enter Choice: ");
    scanf("%d",&choice);

    switch(choice)
    {
        case 1:
        {
            if(size != 0)
            {
                printf("Cache Already Created!");
                break;
            }
            
            printf("Enter size of cache(size>0): ");
            scanf("%d",&size);
            if(size < 1 || size > 1000)
            {
                printf("Invalid Size!");
                size =0;
            }
            break;
        }
        case 2:
        {
            int key;
            if(size<1)
            {
                printf("No Cache Created!");
                break;
            }

            printf("Enter Key: ");
            scanf("%d",&key);

            Cache *traversal = searchHashMap(key);

            if(traversal != NULL)
            {
                printf("Enter string value: ");
                scanf("%50s",traversal->name);

                if(traversal != dummy->next)
                {
                    traversal->prev->next = traversal->next;
                    if(traversal == tail)
                    {
                        tail = traversal->prev;
                    }
                    else{
                        traversal->next->prev = traversal->prev;
                    }

                    traversal->prev = dummy;
                    traversal->next = dummy->next;
                    dummy->next->prev = traversal;
                    dummy->next = traversal;
                }
                break;
            }

            Cache *cache = malloc(sizeof(*cache));
            if(cache == NULL)
            {
                printf("Memory Not Alloted!");
                break;
            }
            cache->data = key;
            printf("Enter string value: ");
            scanf("%50s",cache->name);

            if(insertHashMap(key,cache) != 0)
            {
                printf("hashMap Memory Not Alloted!");
                free(cache);
                break;
            }
            
            if(elements == 0)
            {
                dummy->next = cache;
                cache->prev = dummy;
                cache->next = NULL;
         
                elements++;
                tail = cache;
                break;
            }

                cache->prev = dummy;
                cache->next = dummy->next;
                dummy->next = cache;
                cache->next->prev = cache;
                elements++;

              if(size < elements)
                {
                   Cache *temp = tail;
                   tail = tail->prev;
                   tail->next = NULL;

                   deleteHashMap(temp->data);
                   free(temp);
                   elements--;
                }
                break;
        }
           
        case 3:
        {
            if(elements == 0)
            {
                printf("No Elements Inserted!");
                break;
            }

            int key;
            printf("Enter Key: ");
            scanf("%d",&key);

            Cache *traversal = searchHashMap(key);
             if(traversal != NULL)
            {
                printf("String value: %s\n",traversal->name);
              if(traversal != dummy->next)
              { 
                traversal->prev->next = traversal->next;
                if(traversal == tail)
                {
                    tail = traversal->prev;
                }
                else{
                     traversal->next->prev = traversal->prev;
                }

                traversal->prev = dummy;
                traversal->next = dummy->next;
                dummy->next->prev = traversal;
                dummy->next = traversal;
              }
            }
            else{
                 printf("NULL\n");
            }
            break;
        }
        case 4:
        {
            printf("Exit!");
            while(dummy != NULL)
            {
                Cache *temp = dummy;
                dummy = dummy->next;
                free(temp);
            }

            for(int i=0;i<1009;i++)
            {
                HashMap *temp = Hash[i];

                while(temp != NULL)
                {
                    HashMap *nextNode = temp->next;
                    free(temp);
                    temp = nextNode;
                }
                Hash[i] = NULL;
            }
            break;
        }
        default:
        {
            printf("Invalid Choice!");
        }
    }
} while (choice != 4);

    return 0;
}


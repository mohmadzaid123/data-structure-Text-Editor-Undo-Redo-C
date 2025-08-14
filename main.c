#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAXSIZE 500
typedef struct nodeStack* PtrToNodeStack;
typedef struct nodeQueue* PtrToNodeQueue;
struct nodeStack{
    char text[50];
    int op;
    int index;
    PtrToNodeStack Next;
};


struct nodeQueue{
    char text[50];
    int index;
   PtrToNodeQueue Next;
};

//***********************Stack************************
typedef PtrToNodeStack Stack;
int IsEmptyStack(Stack S ){
    return S->Next == NULL;
}
Stack Pop( Stack S ){
    PtrToNodeStack firstCell;

    if(IsEmptyStack(S) )
        return NULL;
    else{
        firstCell = S->Next;
        S->Next = S->Next->Next;
        return firstCell;
    }
}
void MakeEmptyStack(Stack S ){
    if( S == NULL )
        printf( "Out of space!" );
    else
    while(!IsEmptyStack(S))
        Pop(S);
}

Stack CreateStack(){
    Stack S;
    S = (Stack)malloc( sizeof( struct nodeStack ) );
    if( S == NULL )
        printf( "Out of space!" );
    S->Next = NULL;
    MakeEmptyStack(S);
    return S;
}

Stack Top( Stack S ){
    if( !IsEmptyStack(S) )
        return S->Next;
    printf( "Empty stack");
    return NULL;
}
void Push( char X[],int op,int index, Stack S ){
    PtrToNodeStack temp;
    temp = ( Stack )malloc( sizeof( struct nodeStack ) );
    if( temp == NULL)
        printf( "Out of space!" );
    else{
        strcpy(temp->text , X);
        temp->op=op;
        temp->index=index;
        temp->Next = S->Next;
        S->Next = temp;
    }
}
void DisposeStack( Stack S ){
    MakeEmptyStack(S);
    free( S );
}
//******************************Queue********************************
typedef PtrToNodeQueue Queue;
int IsEmptyQueue( Queue Q ){
    return Q->Next == NULL;
}
void Dequeue( Queue front ){
    PtrToNodeQueue firstCell;

    if(IsEmptyQueue(front) )
        printf( "Empty Queue");
    else{
        firstCell = front->Next;
        front->Next = front->Next->Next;
        free(firstCell);
    }
}
Queue front(Queue front){
    if(!IsEmptyQueue(front))
        return front->Next;

    return NULL;
}
void MakeEmptyQueue(Queue Q ){
    if( Q == NULL )
        printf( "Out of space!" );
    else
        while(!IsEmptyQueue(Q))
            Dequeue(Q);
}
Queue CreateQueue(){
    Queue Q;
    Q = (Queue)malloc(sizeof( struct nodeQueue ) );
    if(Q == NULL )
        printf( "Out of space!" );
    Q->Next = NULL;
    MakeEmptyQueue(Q);
    return Q;
}

Queue Enqueue(char X[],int index,Queue rear){
    if(rear ==NULL){
        printf("empty queue");
        return rear;
    }
    else{
        PtrToNodeQueue temp;
        temp = ( Queue )malloc( sizeof( struct nodeQueue ) );
        if( temp == NULL){
            printf( "Out of space!" );
            return rear;
        }
        else{
            strcpy(temp->text , X);
            temp->index=index;
            temp->Next = NULL;
             rear->Next=temp;
             rear=temp;
            return rear;
        }

    }

}
void DisposeQueue( Queue Q ){
    MakeEmptyQueue(Q);
    free( Q );
}






void loud(char X[]);
Stack insert(char text[], Stack undo);
int indexOfWord(char String[],  char word[]);
int shift(char String[], char line[], int index);
Queue addToQueue(char line[],int indexOfFirstWord);
Stack addQueueToStackAndString(Queue adding, Stack thisStack,char thisString[],int thisIndex);
Stack delete(char text[], Stack undo);
void shiftLeft(char String[],char line[],int from);
void shiftRight(char String[],char line[],int from);
Stack performUndo(Stack undo,Stack redo, char text[]);
Stack performRedo(Stack undo,Stack redo, char text[]);
Stack printStack(Stack thisStack);
void update(char text[]);
int main(){
//char k[26]="hii mohmmad zaid alnable";
//char *ptr= strstr(k,"mohmmad zoid");
//int o=ptr-k;
//    printf("%s, %d",ptr,o);


//    char t1[13]="hii    bye";
//    char *p=&t1[4];
//    char t2[5]="ok";
//    strcpy(p,t2);
//    t1[strlen(t1)]=' ';


    char text[MAXSIZE];
   text[0]=NULL;
    loud(text);
    printf("%s\n",text);
    printf("%d\n", strlen(text));
    update(text);
    Stack undoStack=CreateStack();
    Stack redoStack=CreateStack();

        int op;
        do{

            scanf("%d",&op);
            switch (op) {
                case 1:undoStack= insert(text,undoStack);
                    break;
                case 2: undoStack= delete(text,undoStack);
                    break;
                case 3: redoStack= performUndo(undoStack,redoStack,text);
                    break;
                case 4: undoStack= performRedo(undoStack,redoStack,text);
                    break;
                case 5:
                    printf("\nundoStack");
                        undoStack= printStack(undoStack);
                    printf("\nredoStack");
                        redoStack= printStack(redoStack);
                    break;
            }

            printf("%s",text);
        } while (op!=0);



    printf("%s",text);

    return 0;
}
void loud(char X[]){
    FILE *in;
    in = fopen("Input.txt","r");
    char temp[70];
    while (fgets(temp,70,in) != NULL)
        strcat(X,temp);


}
Stack insert(char text[],Stack undo){
    Queue add;

    int op;
    if(strlen(text)==0)
    {
        printf("empty text\n");
     op=2;
    }else {
        printf("please enter 1 if you want to add in last \n");
        printf("please enter 2 if you want to add in first \n");
        printf("please enter 3 if you want to add after a specific word \n");
        scanf("%d", &op);
    }
    getchar();
    if(op==3) {
        char Word[50];
        printf("please enter the word that you want add after: ");
        scanf("%s", Word);
        getchar();
        int index = indexOfWord(text, Word);
        if (index == -1)
            printf("not found\n");
        else {

            printf("\nplease enter the text: ");
            char line[70];
            gets(line);
            strcat(line, " ");


            int possible = shift(text, line, index);
            if (possible == -1)
                printf("the text editor is full\n");
            else if (possible == 0)
                printf("the text u added is too long\n");
            else{
                add= addToQueue(line,index);
                undo=addQueueToStackAndString(add,undo,text,index);
                printf("\nadded successfully\n");
            }


        }
    } else if(op==2){
        printf("\nplease enter the text: ");
        char line[70];
        gets(line);
        strcat(line, " ");



        int possible = shift(text, line, 0);
        if (possible == -1)
            printf("the text editor is full\n");
        else if (possible == 0)
            printf("the text u added is too long\n");
        else{
            add= addToQueue(line,0);
           undo=addQueueToStackAndString(add,undo,text,0);
            printf("\nadded successfully\n");
        }
    } else if(op == 1){
        printf("\nplease enter the text: ");
        char line[70];

        gets(line);
        strcat(line, " ");


//        int indexBeforeShift=strlen(text);
//        int possible = shift(text, line, indexBeforeShift);
        if (strlen(text) >= MAXSIZE)
            printf("the text editor is full\n");
        else if ((strlen(text)+ strlen(line)) >= 500)
            printf("the text u added is too long\n");
        else {
            add= addToQueue(line,-1);
            undo=addQueueToStackAndString(add,undo,text,-1);
            printf("\nadded successfully\n");

        }

    } else
        printf("not valid operation");

    return undo;

}
int indexOfWord(char String[],  char word[]){

    int index=0;

  char temp[500];
    strcpy(temp,String);
    char *ptr= strtok(temp," ");
    index= index+strlen(ptr)+1;
    while ( strcmp(ptr,word) != 0 ){
        ptr= strtok(NULL," ");
        if(ptr == NULL)
            break;
        index= index+strlen(ptr)+1;
    }


    if (ptr != NULL) {
       return index;//  the index
    } else {
        return -1; // Word not found
    }

}
int shift(char String[], char line[], int index){
    int stringLength= strlen(String);
    int lineLength = strlen(line);
    if(stringLength>=500)
        return -1;

    if((stringLength + lineLength) <= 500 ){

    if(stringLength<lineLength)
        while (lineLength> strlen(String))
            strcat(String," ");

        stringLength= strlen(String);


        shiftRight(String,line,index);



//        for (int i = stringLength-1,y=lineLength; y > 0 || i >=index;--i,--y){
//            String[i + lineLength]=String[i];
//        }

        String[stringLength+lineLength]=NULL;

        return 1;
    } else
        return 0;

}
Queue addToQueue(char line[],int indexOfFirstWord){

    Queue adding=CreateQueue();
    Queue thisRear=adding;
    char *ptr= strtok(line," ");
    thisRear=Enqueue(ptr, indexOfFirstWord, thisRear);
    while (ptr != NULL){

        if(indexOfFirstWord != -1)
        indexOfFirstWord+= strlen(ptr) + 1;
        ptr= strtok(NULL," ");
        if(ptr ==NULL)
            break;
        thisRear=Enqueue(ptr, indexOfFirstWord, thisRear);
    }
    return adding;
}
Stack addQueueToStackAndString(Queue adding, Stack thisStack,char thisString[],int thisIndex){

    Queue thisNode;
    int indexOfThisWord=0;


    while (!IsEmptyQueue(adding)){
       thisNode= front(adding);
          if(thisNode ==NULL)
              break;

        Push(thisNode->text,1,thisNode->index,thisStack);

        if(thisIndex!=-1) {
            char *p = &thisString[thisIndex + indexOfThisWord];
            strcpy(p, thisNode->text);
            thisString[strlen(thisString)] = ' ';
            indexOfThisWord += strlen(thisNode->text) + 1;
        } else{
            strcat(thisString," ");
            strcat(thisString,thisNode->text);

        }
        Dequeue(adding);
    }

    return thisStack;

}
Stack delete(char text[], Stack undo){

    if(strlen(text)==0)
    {
        printf("\nempty text");
        return undo;
    }

int op;
    printf("\nplease enter 1 if you want to delete word\n");
    printf("please enter 2 if you want to delete a line\n");
    scanf("%d",&op);


    if(op==1) {
        char deletedWord[20];
        printf("\nplease enter the deleted Word that you want to delete :");
        scanf("%s", deletedWord);
        int nextWordIndex=indexOfWord(text, deletedWord);
        if(nextWordIndex == -1)
            printf("not found\n");

        else{
            int deletedIndex= nextWordIndex - strlen(deletedWord) - 1;


            if(strlen(text)<nextWordIndex){
                Push(deletedWord, 0, -1, undo);// when undo happen we just concat it(strcat)
                text[deletedIndex-1]=NULL;
                text[deletedIndex]=NULL;//in case there was juxt one word in text
            }
            else{
                Push(deletedWord, 0, deletedIndex, undo);
                shiftLeft(text,deletedWord,nextWordIndex);

            }

        }


    } else if(op==2){
        char deletedLine[70];
        printf("\nplease enter the deleted Word that you want to delete :");
        getchar();
        gets(deletedLine);
        char *ptr= strstr(text,deletedLine);

        if(ptr==NULL)
            printf("not found");
        else {
            int firstIndex = ptr - text;
            int nextIndex = firstIndex + strlen(deletedLine) + 1;
            if (strlen(text) <= nextIndex) {
                Push(deletedLine, 0, -1, undo);
                text[firstIndex - 1] = NULL;
                text[firstIndex] = NULL;
            } else {
                Push(deletedLine, 0, firstIndex, undo);
                shiftLeft(text,deletedLine,nextIndex);

            }
        }




    } else{
        printf("not valid operation\n");
    }


    return undo;

}

void shiftLeft(char String[],char line[],int from){
    int lineLength = strlen(line);
    int next = 0;// next
    for (int j = 0; j <= lineLength; ++j) {// length of line +space

        for (int i = from + next; i <= strlen(String); ++i) {// shift 1 time// i nextlineindex
            String[i-1] = String[i];
        }
        next--;
    }

}
void shiftRight(char String[],char line[],int from){
    int lineLength = strlen(line);
    int next = 0;// next
    for (int j = 0; j < lineLength; ++j) {// length of line without space

        for (int i = strlen(String) + next; i >= from; --i) {// shift 1 time// i nextlineindex
            String[i+1] = String[i];
        }
        next++;
    }

}
Stack performUndo(Stack undo,Stack redo, char text[]){

    Stack temp= Pop(undo);
    if(temp==NULL){
        printf("you can not do undo\n");
        return redo;
    }

        Push(temp->text, temp->op, temp->index, redo);

        if (temp->op == 1) {// undo for insert= delete
            if (temp->index != -1) {
                int From = (temp->index) + strlen(temp->text) + 1;
                shiftLeft(text, temp->text, From);
            } else {
              text[temp->index -1]=NULL;
                text[temp->index]=NULL;
            }


        } else{// undo for delete = insert

            if(temp->index != -1) {
                strcat(temp->text, " ");
                shiftRight(text, temp->text, temp->index);
                temp->text[strlen(temp->text) - 1] = NULL;
                char *p = &text[temp->index];
                strcpy(p, temp->text);
                text[strlen(text)] = ' ';
            } else{
                strcat(text," ");
                strcat(text,temp->text);
            }
        }

    return redo;

}
Stack performRedo(Stack undo,Stack redo, char text[]){
    Stack temp= Pop(redo);
    if(temp==NULL){
        printf("you can not do redo\n");
        return redo;
    }

    Push(temp->text, temp->op, temp->index, undo);

    if (temp->op == 0) {// redo for delete= delete
        if (temp->index != -1) {
            int From = (temp->index) + strlen(temp->text) + 1;
            shiftLeft(text, temp->text, From);
        } else {
            text[temp->index -1]=NULL;
            text[temp->index]=NULL;
        }


    } else{// undo for insert = insert

        if(temp->index != -1) {
            strcat(temp->text, " ");
            shiftRight(text, temp->text, temp->index);
            temp->text[strlen(temp->text) - 1] = NULL;
            char *p = &text[temp->index];
            strcpy(p, temp->text);
            text[strlen(text)] = ' ';
        } else{
            strcat(text," ");
            strcat(text,temp->text);
        }
    }

    return undo;
}

Stack printStack(Stack thisStack){

    Stack tempStack=CreateStack();
    Stack temp= Pop(thisStack);
    if(temp==NULL){
        printf("\nempty Stack\n");
        return thisStack;
    }
    printf("\n");
    while (temp != NULL){
        printf("test: %s ",temp->text);
        if(temp->op==1)
            printf(", op: insert ");
        else
            printf(", op: delete ");

        printf(", index: %d\n",temp->index);
        Push(temp->text,temp->op,temp->index,tempStack);
        temp= Pop(thisStack);
    }
    temp= Pop(tempStack);
    while (temp != NULL){
        Push(temp->text,temp->op,temp->index,thisStack);
        temp= Pop(tempStack);
    }
    DisposeStack(tempStack);
    return thisStack;
}
void update(char text[]){
    char copyOfText[MAXSIZE];
    strcpy(copyOfText,text);
    int length=65;
    int lengthOFText= strlen(copyOfText);
    while (65< lengthOFText) {
        char *ptr = copyOfText+length;
       ptr = strchr(ptr, ' ');
       if(ptr==NULL)
           break;
       *ptr='\n';
       length+=65;
       lengthOFText-=65;
    }
    FILE *out;
    out = fopen("output.txt","w");
    fprintf(out,"%s",copyOfText);
    printf("\n the update file is : \n");
    printf("%s",copyOfText);
}
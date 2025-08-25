#include "tetris.h"

static struct sigaction act, oact;

Node* head = NULL; 

void insertNode(char * name, int score){
	Node* newNode = (Node*)malloc(sizeof(Node));
	strcpy(newNode -> name, name);
	newNode -> score = score;
	newNode -> next = NULL;
	// 리스트가 비어 있거나 새 점수가 헤드 노드의 점수보다 클 경우
	if(head == NULL || score > head -> score){
		newNode -> next = head;
		head = newNode;
	}
	 //리스트에 노드가 있고, 점수가 헤드보다 작거나 같음
	else{
		Node *temp = head;
		while (temp->next != NULL && temp->next->score >= score) {
            temp = temp->next;
        }
        newNode->next = temp->next;
        temp->next = newNode;
	}
}

int main(){
	int exit=0;

	initscr();
	noecho();
	keypad(stdscr, TRUE);	

	srand((unsigned int)time(NULL));

	createRankList();

	while(!exit){
		clear();
		switch(menu()){
		case MENU_PLAY: play(); break;
		case MENU_RANK: rank(); break;
		case MENU_REC_PLAY: recommendedPlay(); break;
		case MENU_EXIT: exit=1; break;
		default: break;
		}
	} 

	endwin();
	system("clear");
	return 0;
}

void InitTetris(){
	int i,j;

	for(j=0;j<HEIGHT;j++)
		for(i=0;i<WIDTH;i++)
			field[j][i]=0; // field 0으로 초기화

	nextBlock[0]=rand()%7;
	nextBlock[1]=rand()%7;
	nextBlock[2]=rand()%7;
	blockRotate=0;
	blockY=-1;
	blockX=WIDTH/2-2;
	score=0;	
	gameOver=0;
	timed_out=0;

	DrawOutline();
	DrawField();
	DrawBlockWithFeatures(blockY,blockX,nextBlock[0],blockRotate);
	DrawNextBlock(nextBlock);
	PrintScore(score);
}

void DrawOutline(){	
	int i,j;
	/* 블럭이 떨어지는 공간의 태두리를 그린다.*/
	DrawBox(0,0,HEIGHT,WIDTH);

	// NEXT BLOCK 1
	move(2,WIDTH+10);
	printw("NEXT BLOCK 1");
	DrawBox(3,WIDTH+10,4,8);

	// NEXT BLOCK 2
	move(9,WIDTH+10);
	printw("NEXT BLOCK 2");
	DrawBox(10,WIDTH+10,4,8);

	// SCORE
	move(16,WIDTH+10);
	printw("SCORE");
	DrawBox(17,WIDTH+10,1,8);
}

int GetCommand(){
	int command;
	command = wgetch(stdscr);
	switch(command){
	case KEY_UP:
		break;
	case KEY_DOWN:
		break;
	case KEY_LEFT:
		break;
	case KEY_RIGHT:
		break;
	case ' ':	/* space key*/
		/*fall block*/
		break;
	case 'q':
	case 'Q':
		command = QUIT;
		break;
	default:
		command = NOTHING;
		break;
	}
	return command;
}

int ProcessCommand(int command){
	int ret = 1;
	int drawFlag=0;
	switch(command){
	case QUIT:
		ret = QUIT;
		break;
	case KEY_UP: // ncurses에서 KEY_UP 정의 되어 있음
		if((drawFlag = CheckToMove(field,nextBlock[0],(blockRotate+1)%4,blockY,blockX)))
			blockRotate=(blockRotate+1)%4;
		break;
	case KEY_DOWN:
		if((drawFlag = CheckToMove(field,nextBlock[0],blockRotate,blockY+1,blockX)))
			blockY++;
		break;
	case KEY_RIGHT:
		if((drawFlag = CheckToMove(field,nextBlock[0],blockRotate,blockY,blockX+1)))
			blockX++;
		break;
	case KEY_LEFT:
		if((drawFlag = CheckToMove(field,nextBlock[0],blockRotate,blockY,blockX-1)))
			blockX--;
		break;
	default:
		break;
	}
	if(drawFlag){
		DrawChange(field,command,nextBlock[0],blockRotate,blockY,blockX);
	} 
	return ret;	
}

void DrawField(){
	int i,j;
	for(j=0;j<HEIGHT;j++){
		move(j+1,1);
		for(i=0;i<WIDTH;i++){
			if(field[j][i]==1){   //블록 있는칸은반전 공백백
				attron(A_REVERSE);
				printw(" ");   
				attroff(A_REVERSE);
			}
			else printw(".");   // 블록 없는 칸은 .
		}
	}
}

void PrintScore(int score){
	move(18,WIDTH+11);
	printw("%7d",score);
}

void DrawNextBlock(int *nextBlock){
	int i, j;
	for( i = 0; i < 4; i++ ){
		move(4+i,WIDTH+13);
		for( j = 0; j < 4; j++ ){
			if( block[nextBlock[1]][0][i][j] == 1 ){
				attron(A_REVERSE);
				printw(" ");
				attroff(A_REVERSE);
			}
			else printw(" ");
		}
	}

	for( i = 0; i < 4; i++ ){
		move(11+i, WIDTH+13);  
		for( j = 0; j < 4; j++ ){
			if( block[nextBlock[2]][0][i][j] == 1 ){
				attron(A_REVERSE);
				printw(" ");
				attroff(A_REVERSE);
			}
			else printw(" ");
		}
	}
}

void DrawBlock(int y, int x, int blockID,int blockRotate,char tile){
	int i,j;
	for(i=0;i<4;i++){
		for(j=0;j<4;j++){
			if(block[blockID][blockRotate][i][j]==1 && i+y>=0){
				move(i+y+1,j+x+1);
				attron(A_REVERSE); //반전 효과 켜기
				printw("%c",tile); // 공백 하나 출력
				attroff(A_REVERSE); //반전 효과 끄기기
			}
		}
	}
}

void DrawBox(int y,int x, int height, int width){
	int i,j;
	move(y,x);
	addch(ACS_ULCORNER);
	for(i=0;i<width;i++)
		addch(ACS_HLINE);
	addch(ACS_URCORNER);
	for(j=0;j<height;j++){
		move(y+j+1,x);
		addch(ACS_VLINE);
		move(y+j+1,x+width+1);
		addch(ACS_VLINE);
	}
	move(y+j+1,x);
	addch(ACS_LLCORNER);
	for(i=0;i<width;i++)
		addch(ACS_HLINE);
	addch(ACS_LRCORNER);
}

void play(){
	int command;
	clear();
	act.sa_handler = BlockDown;  //1초마다 block down
	sigaction(SIGALRM,&act,&oact);
	InitTetris();
	do{
		if(timed_out==0){
			alarm(1);
			timed_out=1;
		}

		command = GetCommand();
		if(ProcessCommand(command)==QUIT){
			alarm(0);
			DrawBox(HEIGHT/2-1,WIDTH/2-5,1,10);
			move(HEIGHT/2,WIDTH/2-4);
			printw("Good-bye!!");
			refresh();
			getch();

			return;
		}
	}while(!gameOver);

	alarm(0);
	getch();
	DrawBox(HEIGHT/2-1,WIDTH/2-5,1,10);
	move(HEIGHT/2,WIDTH/2-4);
	printw("GameOver!!");
	refresh();
	getch();
	newRank(score);
}

char menu(){
	printw("1. play\n");
	printw("2. rank\n");
	printw("3. recommended play\n");
	printw("4. exit\n");
	return wgetch(stdscr);  //숫자 키를 받아서 그 값을 그대로 반환
}

/////////////////////////첫주차 실습에서 구현해야 할 함수/////////////////////////

int CheckToMove(char f[HEIGHT][WIDTH],int currentBlock,int blockRotate, int blockY, int blockX){
	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 4; j++) {
			if (block[currentBlock][blockRotate][i][j] == 1) {
				int y = i + blockY;
				int x = j + blockX;
				if (y < 0 || y >= HEIGHT || x < 0 || x >= WIDTH){
					return 0;
				}
				if (f[y][x] == 1){
					return 0;
				}
			}
		}
	}
	return 1;
}

void DrawChange(char f[HEIGHT][WIDTH],int command,int currentBlock,int blockRotate, int blockY, int blockX){
	// user code
	//1. 이전 블록 정보를 찾는다. ProcessCommand의 switch문을 참조할 것
	//2. 이전 블록 정보를 지운다. DrawBlock함수 참조할 것.
	//3. 새로운 블록 정보를 그린다. 

	int prevRotate = blockRotate;
	int prevY = blockY;
	int prevX = blockX;

	//이전 block 위치 작업업
	switch(command){
		case KEY_UP:
			prevRotate = (blockRotate + 3) % 4; 
			break;
		case KEY_DOWN:
			prevY = blockY - 1;
			break;
		case KEY_RIGHT:
			prevX = blockX - 1;
			break;
		case KEY_LEFT:
			prevX = blockX + 1;
			break;
		default:
			break;
	}

	int min_height = HEIGHT - 1;
	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++){
			int temp = 0;
			if(block[currentBlock][prevRotate][i][j]==1 && i+blockY>=0){
				while(true){
					if(i + prevY + temp >= HEIGHT || f[i + prevY + temp][j + prevX] == 1){
						break;
					}
					temp ++;
				}
				if(min_height > temp - 1){
					min_height = temp - 1;
				}
			}
		}
	}
	for(int i=0;i<4;i++){
		for(int j=0;j<4;j++){
			if(block[currentBlock][prevRotate][i][j]==1 && i+blockY>=0){
				move(i+prevY+1,j+prevX+1);
				printw("."); 
				move(i+prevY+1+min_height,j+prevX+1);
				printw("."); 
			}
		}
	}
	DrawBlockWithFeatures(blockY, blockX, currentBlock, blockRotate);
}

int AddBlockToField(char f[HEIGHT][WIDTH],int currentBlock,int blockRotate, int blockY, int blockX){
	// user code
	//Block이 추가된 영역의 필드값을 바꾼다.
	int touched = 0;

	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++){
			if(block[currentBlock][blockRotate][i][j]==1){
				if(f[blockY + i+1][blockX + j] == 1 || blockY+i == HEIGHT -1){
					touched ++;
				}
				f[blockY + i][blockX + j] = 1;
			}
		}
	}
	return touched * 10;
}

int DeleteLine(char f[HEIGHT][WIDTH]) {
    int line = 0;
    for (int i = HEIGHT - 1; i >= 0; i--) {
        int flag = 0;
        for (int j = 0; j < WIDTH; j++) {
            if (f[i][j] == 0) {
                break;
            }else{
				flag ++;
			}
        }
        if (flag == WIDTH) {
            line++;
			for (int k = 0; k < WIDTH; k++){
				f[i][k] = 0;
			}
        }
		else if (line && i + line < HEIGHT){
			for(int k = 0; k < WIDTH; k++){
				f[line + i][k] = f[i][k];
				f[i][k] = 0;
			}
		}
    }
    return line * line * 100;
}

void BlockDown(int sig){
	// user code
	//강의자료 p26-27의 플로우차트를 참고한다.
	if(CheckToMove(field,nextBlock[0],blockRotate,blockY+1,blockX)){
		blockY++;
		DrawChange(field,KEY_DOWN,nextBlock[0],blockRotate,blockY,blockX);
	}
	else{
		if(blockY == -1){
			gameOver = 1;
		}
		else{
			score += AddBlockToField(field,nextBlock[0],blockRotate,blockY,blockX);
			score += DeleteLine(field);
			
			nextBlock[0] = nextBlock[1];
			nextBlock[1] = nextBlock[2];
       		nextBlock[2] = rand() % 7;
			
			//root 생성
			recRoot = (RecNode*)malloc(sizeof(RecNode));
			recRoot->lv = 0;
			recRoot->accumulateScore = 0;
			memcpy(recRoot->recField, field, sizeof(char) * HEIGHT * WIDTH);
			recRoot->child = NULL;
			recRoot->parent = NULL;

			recommend(recRoot);

			free(recRoot);

			//다시 초기화
			blockRotate=0;
			blockY=-1;
			blockX=WIDTH/2-2;

			DrawNextBlock(nextBlock);
			PrintScore(score);
			DrawField();
		}
	}
	timed_out = 0;
}

///////////////////////////////////////////////////////////////////////////

void DrawShadow(char f[HEIGHT][WIDTH], int y, int x, int blockID,int blockRotate){
	// block X, block Y 들어 옴
	int min_height = HEIGHT - 1;
	for(int i = 0; i < 4; i++){
		for(int j = 0; j < 4; j++){
			int temp = 0;
			if(block[blockID][blockRotate][i][j]==1 && i+y>=0){
				while(true){
					if(i + y + temp >= HEIGHT || f[i + y + temp][j + x] == 1){
						break;
					}
					temp ++;
				}
				if(min_height > temp - 1){
					min_height = temp - 1;
				}
			}
		}
	}
	DrawBlock(y + min_height,x,blockID,blockRotate,'/');
}

void DrawBlockWithFeatures(int y, int x, int blockID, int blockRotate){
	DrawBlock(y,x,blockID,blockRotate,' ');
	DrawShadow(field,y,x,blockID,blockRotate);
	DrawRecommend(recommendY, recommendX, blockID, recommendR);
	move(HEIGHT,WIDTH+10); //커서를 아예 화면 아래 오른쪽 구석으로 옮김
}

void createRankList(){
	// 목적: Input파일인 "rank.txt"에서 랭킹 정보를 읽어들임, 읽어들인 정보로 랭킹 목록 생성
	// 1. "rank.txt"열기
	// 2. 파일에서 랭킹정보 읽어오기
	// 3. LinkedList로 저장
	// 4. 파일 닫기
	FILE *fp;
	int i; // i는 총 읽을 항목 수
	int score;
	char name[NAMELEN];  // rank.txt 이름

	//1. 파일 열기
	fp = fopen("rank.txt", "r");
	if (fp == NULL) {
		printw("Failed to open rank.txt\n"); 
		return; 
	}

	// 2. 정보읽어오기
	/* int fscanf(FILE* stream, const char* format, ...);
	stream:데이터를 읽어올 스트림의 FILE 객체를 가리키는 파일포인터
	format: 형식지정자 등등
	변수의 주소: 포인터
	return: 성공할 경우, fscanf 함수는 읽어들인 데이터의 수를 리턴, 실패하면 EOF리턴 */
	// EOF(End Of File): 실제로 이 값은 -1을 나타냄, EOF가 나타날때까지 입력받아오는 if문
	
	if (fscanf(fp, "%d", &rank_count) != EOF) { // 랭킹 수 읽기
        i = rank_count;
        while (i > 0) {
            if (fscanf(fp, "%s %d", name, &score) != 2) {
				break;
			}
            insertNode(name, score);
            i--;
        }
    }
	fclose(fp);
}

void rank(){
	clear();
	//목적: rank 메뉴를 출력하고 점수 순으로 X부터~Y까지 출력함
	//1. 문자열 초기화
	int X = 1, Y = rank_count, count;

	//2. printw()로 3개의 메뉴출력
	printw("1. List ranks from X to Y\n");
	printw("2. List ranks by a specific name\n");
	printw("3. Delete a specific rank X\n");

	//3. wgetch()를 사용하여 변수 ch에 입력받은 메뉴번호 저장
	int ch = wgetch(stdscr);

	//4. 각 메뉴에 따라 입력받을 값을 변수에 저장
	//4-1. 메뉴1: X, Y를 입력받고 적절한 input인지 확인 후(X<=Y), X와 Y사이의 rank 출력
	if (ch == '1') {

		echo();
		printw("X: ");
		scanw("%d", &X);
		printw("Y: ");
		scanw("%d", &Y);
		noecho();

		count = X;

		if (X > Y) {
            printw("search failure: no rank in the list\n");
        } 
		else{
            Node *p = head;
			printw("num     name     score\n");
			printw("-----------------------\n");
            while (p != NULL) {
                if (count <= Y) {
                    printw("%d.    %s     %d\n", count, p->name, p->score);
                }
                else{
					break;
				}
                p = p->next;
                count++;
            }
        }
	}

	//4-2. 메뉴2: 문자열을 받아 저장된 이름과 비교하고 이름에 해당하는 리스트를 출력
	else if (ch == '2') {
        char str[NAMELEN+1];
        int check = 0;
        echo();
        printw("input the name: ");
        scanw("%s", str);
        noecho();

        Node *p = head;
        count = 1;
        while (p != NULL) {
            if (strcmp(p->name, str) == 0) {
                printw("%d. %s %d\n", count, p->name, p->score);
                check = 1;
            }
            p = p->next;
            count++;
        }
        if (!check)
            printw("search failure: no name in the list\n");
    }
	
	//4-3. 메뉴3: rank번호를 입력받아 리스트에서 삭제
    else if (ch == '3') {
        int num;
        echo();
        printw("input the rank: ");
        scanw("%d", &num);
        noecho();
		

        if (num < 1 || num > rank_count) {
            printw("search failure: the rank not in the list\n");
        } 
		else {
            Node *p = head;
            Node *prev = NULL;
            count = 1;

            while (p != NULL && count < num) {
                prev = p;
                p = p->next;
                count++;
            }

            if (p != NULL) {
                if (prev == NULL)
                    head = p->next;
                else
                    prev->next = p->next;
                free(p);
				rank_count --;
                printw("result: the rank deleted\n");
                writeRankFile(); 
            }
        }
    }
	getch();
}

void writeRankFile(){
	// 목적: 추가된 랭킹 정보가 있으면 새로운 정보를 "rank.txt"에 쓰고 없으면 종료
	//1. "rank.txt" 연다
	FILE *fp = fopen("rank.txt", "w");
    if (fp == NULL) {         
        printw("Failed to open rank.txt\n");
        return;
    }

	//2. 랭킹 정보들의 수를 "rank.txt"에 기록 -> rank_count이용
	Node *p = head;

	//3. 탐색할 노드가 더 있는지 체크하고 있으면 다음 노드로 이동, 없으면 종료
	if (rank_count != 0) {  
        fprintf(fp, "%d\n", rank_count);
        p = head;
        while (p != NULL) {
            fprintf(fp, "%s %d\n", p->name, p->score);
            p = p->next;
        }
	}
	fclose(fp);
	return; 
}

void newRank(int score){
	// 목적: GameOver시 호출되어 사용자 이름을 입력받고 score와 함께 리스트의 적절한 위치에 저장
	char str[NAMELEN+1];
	clear();
	//1. 사용자 이름을 입력받음
	echo(); //사용자가 입력한 문자가 화면에 출력됨
	printw("Your name: ");
	scanw("%s", str);
	noecho();  //사용자가 입력한 문자가 화면에 표시되지 않음

	//2. 새로운 노드를 생성해 이름과 점수를 저장, score_number가
	insertNode(str, score);
	rank_count++;

	writeRankFile();
}

void DrawRecommend(int y, int x, int blockID,int blockRotate){
    for(int i=0;i<4;i++){
        for(int j=0;j<4;j++){
            if(block[blockID][blockRotate][i][j]==1 && i+y>=0){
                move(i+y+1, j+x+1);
                attron(A_REVERSE);
                printw("R");
                attroff(A_REVERSE);
            }
        }
    }
}

int recommend(RecNode *root){
//초기화 시키고 받은 상태.

/*
현재 블록과 다음 2개의 블록을 고려해서 모든 play 시퀀스를 나타낼 수 있는 tree를 구성하고,
tree의 정보를 바탕으로 사용자가 좋은 score를 얻을 수 있는 현재 블록의 위치를 계산하는 기능을 한다.
Tree의 구성과 블록의 추천 위치를 찾는 과정은 함께 이루어진다.
Tree에서 고려하는 블록의 수를 조정하는 것에 의존하지 않고 함수가 수행되어야 한다.
*/
	int max = 0;
    int level = root->lv;
    int curBlockID = nextBlock[level];
    int childCount = 0;

 	for(int r = 0; r < NUM_OF_ROTATE; r++){
        for(int x = -1; x < WIDTH + 1; x++){
            int y = 0;

			// y 떨어 트리기
            while(true){
				if(CheckToMove(root->recField, curBlockID, r, y + 1, x)){
					y++;
				}else{
					break;
				}
			} 

            char newField[HEIGHT][WIDTH];
            memcpy(newField, root->recField, sizeof(char) * HEIGHT * WIDTH);

            int tree_score = AddBlockToField(newField, curBlockID, r, y, x);
            tree_score += DeleteLine(newField);

            RecNode *child = (RecNode*)malloc(sizeof(RecNode));
            child->lv = level + 1;
            child->accumulateScore = root->accumulateScore + tree_score;
            memcpy(child->recField, newField, sizeof(char) * HEIGHT * WIDTH);
            child->child = NULL;
            child->parent = root;
            child->curBlockID = curBlockID;
            child->recBlockX = x;
            child->recBlockY = y;
            child->recBlockRotate = r;

            if(root->child == NULL){
                root->child = (RecNode**)malloc(sizeof(RecNode*) * CHILDREN_MAX);
            }
            root->child[childCount] = child;
			childCount++;

            int result;
            if(child->lv < VISIBLE_BLOCKS){
                result = recommend(child);
            } else {
                result = child->accumulateScore;
            }

            if(result > max){
                max = result;
                if(level == 0){
                    recommendX = x;
                    recommendY = y;
                    recommendR = r;
                }
            }
        }
    }
    return max;
}

void recommendedPlay(){ //자동 모드
    
}

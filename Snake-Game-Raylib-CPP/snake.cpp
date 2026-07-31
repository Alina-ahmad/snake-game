
#include <iostream>
#include <raylib.h> //run the .exe file if raylib is not installed on ur system
#include "raymath.h" 
#include<fstream>
#include<cstdlib>
#include<ctime>
using namespace std;

Color green = {173, 204, 96, 255};
Color snakeColor = {43, 51, 24, 255};
string foodPic = "Graphics/apple2.png";

//--------------------------GRID of our game
const int cellSize = 30;
const int cellCount = 25;
const int MAX_SNAKE_LENGTH = cellCount * cellCount;


//--------------------------Game States
enum GameState { 
    PLAYING,
    GAME_OVER
};

GameState currentState = PLAYING;

//------------------ TIME CONTROL (speed of snake)
double lastUpdateTime = 0;
bool eventTriggered(double interval) {  
    double currentTime = GetTime();
    if (currentTime - lastUpdateTime >= interval) { 
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}

//---//---------------food spawn Other than Snake 
bool ElementInArray(Vector2 element, Vector2 body[], int length) { 
    for (int i = 0; i < length; i++) {
        if (Vector2Equals(body[i], element)) {
            return true;
        }
    }
    return false;
}

//------------------ SNAKE
class Snake {
public:
    Vector2 body[MAX_SNAKE_LENGTH];
    int length;
    Vector2 direction; 
    bool addSegment;


    Snake() {
        Reset(); 
    }


    void Draw() {
        for (int i = 0; i < length; i++) {
            Rectangle segment = {   
                body[i].x * cellSize,
                body[i].y * cellSize,
                (float)cellSize,
                (float)cellSize
            };
            DrawRectangleRounded(segment, 0.5f, 6, snakeColor); 
        }
    }


    void Update() {
    Vector2 previousTail = body[length - 1]; 

    for (int i = length - 1; i > 0; i--) { 
        body[i] = body[i - 1];
    }

    body[0] = Vector2Add(body[0], direction); 

    if (addSegment) {
        body[length] = previousTail;  
        length++;
        addSegment = false;
    }
}


    void Reset() {
        length = 3;
        body[0] = {6, 9};
        body[1] = {5, 9};
        body[2] = {4, 9};
        direction = {1, 0};
        addSegment = false;
    }
};

//------------------------------- FOOD 
class Food {
public:
    Vector2 position;
    Texture2D texture;

    Food(Vector2 snakeBody[], int snakeLength) {  
        Image image = LoadImage(foodPic.c_str()); 
        ImageResize(&image, cellSize, cellSize);
        texture = LoadTextureFromImage(image);
        UnloadImage(image);

        position = GenerateRandomPos(snakeBody, snakeLength); 
    }

    ~Food() { 
        UnloadTexture(texture);
    }


    void Draw() {
    	float scale = 1.5f;  
		DrawTextureEx(texture, {position.x * cellSize, position.y * cellSize}, 0.0f, scale, WHITE); 
    }

    Vector2 GenerateRandomCell() {
         int x = rand() % cellCount; 
   		 int y = rand() % cellCount;

    	 return { (float)x, (float)y }; 
    }

    Vector2 GenerateRandomPos(Vector2 snakeBody[], int snakeLength) {
        Vector2 pos = GenerateRandomCell(); 
        while (ElementInArray(pos, snakeBody, snakeLength)) { 
            pos = GenerateRandomCell();
        }
        return pos;
    }
};

//---------------------------------FILE HANDLING
class Player {
	string name;
    string username;
    int age;
    int score;
public:
    void input() {
        cout<<"Enter your first name: ";
        cin>>name;
        cout<<"Enter your User name: ";
        cin>>username;
        cout<<"Enter your age: ";
        cin>>age;
    }
    void output(){
    	ifstream file("records.txt",ios::in);
	if(!file){
		cout<<"Could not open file";
		return;
	}
	string Name, Username;
    int Age, Score;
    
	cout<<"Name\t\tUser\t\tage\t\tScore\n";
	cout<<"------------------------------------------------------\n";
	while(file>>Name>>Username>>Age>>Score){
		cout<<Name<<"\t\t"<<Username<<"\t\t"<<Age<<"\t\t"<<Score<<endl;
	}
	file.close();
	system("pause");
	}
	void sFName(){
		ifstream file("records.txt",ios::in);
		if(!file){
		cout<<"Could not open file";
		return;
		}
		
		string Name, Username;
  		int Age, Score, choice, f=0;
		string Sname, Uname;
		cout<<"1:By Name\n2:By UserName\n3:Highest Record\n I want to search by (1,2,3): ";
		cin>>choice;
		if(choice==1){
		cout<<"Enter first name to search: ";
		cin>>Sname;
		cout<<endl;
		cout<<"---------------------------------------------\n";
		cout<<"Name\tUser\tage\tScore\n";
		while(file>>Name>>Username>>Age>>Score){
				if(Sname==Name){
				cout<<Name<<"\t"<<Username<<"\t"<<Age<<"\t"<<Score<<endl;
				f++;
			}
		}
	}
	else if(choice==2){
		cout<<"Enter username to search: ";
		cin>>Uname;
		cout<<endl;
		cout<<"---------------------------------------------\n";
		cout<<"Name\tUser\tage\tScore\n";
		while(file>>Name>>Username>>Age>>Score){
				if(Uname==Username){
				cout<<Name<<"\t"<<Username<<"\t"<<Age<<"\t"<<Score<<endl;
				f++;
			}
		}
	}
	else if(choice==3){
		int max=0;
		while(file>>Name>>Username>>Age>>Score){
			if(Score>max) max=Score;
		}
		file.clear();
		file.seekg(0);
		cout<<"Name\tUser\tage\tScore\n";
		cout<<"------------------------------"<<endl;
		while(file>>Name>>Username>>Age>>Score){
			if(max==Score){
				cout<<Name<<"\t"<<Username<<"\t"<<Age<<"\t"<<Score<<endl;
				f++;
			}
		}
		
	}
	else cout<<"Wrong choice\n";
		if(f==0) cout<<"Record not found"<<endl;
			
	file.close();
	system("pause");
}
	void deleteRecord(){
	ifstream Rfile("records.txt",ios::in);
	ofstream Wfile("tmp.txt",ios::out);
	
	string Name, Username;
  	int Age, Score;
	string delName;
	
	cout<<"Enter first name of record you want to delete: ";
	cin>>delName;
	bool check = false;
	while(Rfile>>Name>>Username>>Age>>Score){
		if(Name!=delName){
			Wfile<<Name<<"\t"<<Username<<"\t"<<Age<<"\t"<<Score<<endl; 
			
		}
		else{
			check=true;
		}
	}
		if(check){
			cout<<"record deleted!"<<endl;
		}
		else
			cout<<"record not found"<<endl;
		 system("pause");
		
		Rfile.close();
		Wfile.close(); 
		remove("records.txt");
		rename("tmp.txt","records.txt");
		return;
	}
	void updateRecord(){
	string UpdName;
	ifstream Rfile("records.txt",ios::in);
	ofstream Wfile("tmp.txt",ios::out);
	
	string Name, Username;
  	int Age, Score;
	string delName;
	cout<<"Enter first name of record you want to update: ";
	cin>>UpdName;
	bool check = false;
	while(Rfile>>Name>>Username>>Age>>Score){
		if(Name==UpdName){
				cout<<"Enter First name: "; cin>>Name;
				cout<<"Enter user name: "; cin>>Username;
				cout<<"Enter age: "; cin>>Age;
				Wfile<<Name<<"\t"<<Username<<"\t"<<Age<<"\t"<<Score<<endl;
				check=true;
		}
		else{
			Wfile<<Name<<"\t"<<Username<<"\t"<<Age<<"\t"<<Score<<endl;
		}
	}
		if(check){
			cout<<"record updated!"<<endl;
		}
		else
			cout<<"record not found"<<endl;
		 system("pause");
		
		Rfile.close();
		Wfile.close(); 
		remove("records.txt");
		rename("tmp.txt","records.txt");
		return;
	}
	void deleteAll(){
		ofstream file("records.txt", ios::out);
		file.close();
		cout<<endl<<"Succesfully deleted!"<<endl;
		system("pause");
	}
	void saveRecord(int score) {
    ofstream file("records.txt", ios::app);
    if (!file) {
        cout<<"Could not open file";
        return;
    }
    
    file<<name<<" "<<username<<" "<<age<<" "<<score<<endl;
    file.close();
}
	int HighScore(){
		int MaxScore=0;
		ifstream file("records.txt",ios::in);
		if(!file){
			cout<<"Could not open file";
		}
		
		string Name, Username;
  		int Age, Score;
		while(file>>Name>>Username>>Age>>Score){
			if(Score>MaxScore) MaxScore=Score;
		}
		return MaxScore;
	}
		
};

Player s1; 

//------------------ GAME
class Game {
public:
    Snake snake;
    Food food;
    bool running;
    int score;
    int MaxScore;
    Texture bgImage;

    Game() : food(snake.body, snake.length) { 
        running = false; 
        score =0; 
        MaxScore = s1.HighScore();
    	Image bgImg = LoadImage("Graphics/ground.png");
    	ImageResize(&bgImg, cellSize * cellCount, cellSize * cellCount);
        bgImage = LoadTextureFromImage(bgImg);

    }

    void Draw() {
        food.Draw();
        snake.Draw();
        DrawText(TextFormat("Score: %d", score), 10, 10, 20, DARKGREEN); 
    }

    void Update() {
        if (!running) return;

        snake.Update();
        CheckCollisionWithFood();
        CheckCollisionWithEdges();
        CheckCollisionWithTail();
    }

    void CheckCollisionWithFood() {
        if (Vector2Equals(snake.body[0], food.position)) {
            food.position = food.GenerateRandomPos(snake.body, snake.length);
            snake.addSegment = true;
            score += 1;
        }
    }

    void CheckCollisionWithEdges() {
        if (snake.body[0].x < 0 || snake.body[0].x >= cellCount ||
            snake.body[0].y < 0 || snake.body[0].y >= cellCount) {
            GameOver();
        }
    }

    void CheckCollisionWithTail() {
        for (int i = 1; i < snake.length; i++) {
            if (Vector2Equals(snake.body[0], snake.body[i])) {
                GameOver();
            }
        }
    }

    void GameOver() {
        currentState = GAME_OVER;
        running = false;
        s1.saveRecord(score); 
    }
};

//-----------------------MENUS
void customizeSnake() {
    int choice;
    system("cls");

    cout<<"=== CUSTOMIZE SNAKE ===\n\n";
    cout<<"1. Dark Green\n";
    cout<<"2. Red\n";
    cout<<"3. Blue\n";
    cout<<"4. Yellow\n";
    cout<<"5. Purple\n";
    cout<<"Enter choice: ";
    cin>>choice;

    switch (choice) {
        case 1: snakeColor = {43, 51, 24, 255}; break;
        case 2: snakeColor = RED; break;
        case 3: snakeColor = BLUE; break;
        case 4: snakeColor = YELLOW; break;
        case 5: snakeColor = PURPLE; break;
        default:
            cout << "Invalid choice! Keeping default color.\n";
            system("pause");
    }
}


void customizeFood() {
    int choice;
    system("cls");

    cout<<"=== CHOOSE FOOD ===\n\n";
    cout<<"1. Apple\n";
    cout<<"2. Orange\n";
    cout<<"3. Watermelon\n";
    cout<<"Enter choice: ";
    cin>>choice;

    switch (choice) {
        case 1: foodPic = "Graphics/apple2.png"; break;
        case 2: foodPic = "Graphics/Orange.png"; break;
        case 3: foodPic = "Graphics/watermelon.png"; break;
        default:
            cout << "Invalid choice! Keeping default color.\n";
            system("pause");
    }
}

void customizeGame(){
	int choice;
    system("cls");
    cout<<"You want to customize snake(1) or food(2): ";
    cin>>choice;
    switch(choice){
    	case 1: customizeSnake(); break;
    	case 2: customizeFood(); break;
    	default:
    		cout << "Invalid choice! Keeping default color.\n";
            system("pause");
	}
}


int MainMenu() {
    system("cls");
    cout << "==== RETRO SNAKE ====\n\n";
		int choice;
	while(true){
		system("cls");
		cout<<"1: PLAY"<<endl;
		cout<<"2: CUSTOMIZE GAME"<<endl;
		cout<<"3: DISPLAY ALL"<<endl;
		cout<<"4: SEARCH RECORDS"<<endl;
		cout<<"5: DELETE ONE RECORD"<<endl;
		cout<<"6: UPDATE RECORD"<<endl;
		cout<<"7: DELETE ALL RECORDS"<<endl;
		cout<<"ENTER CHOICE: ";
		cin>>choice;
		cout<<"------------------------------------------------------"<<endl;
		switch(choice){
			case 1: s1.input();  cout<<endl; return 0;
			case 2: customizeGame(); cout<<endl; break;
			case 3: s1.output(); cout<<endl; break;
			case 4: s1.sFName(); cout<<endl; break;
			case 5: s1.deleteRecord(); cout<<endl; break;
			case 6: s1.updateRecord(); cout<<endl; break;
			case 7: s1.deleteAll(); cout<<endl; break;
			default:cout<<"invalid choice"; system("pause");
		}
	}
}

//------------------ MAIN 
int main() {
	srand(time(NULL));
	
	while(true){
		system("cls");
		MainMenu();
		
		currentState = PLAYING; 
		lastUpdateTime = 0; 

    InitWindow(cellSize * cellCount, cellSize * cellCount, "Retro Snake (Array)");
    SetWindowState(FLAG_WINDOW_TOPMOST); 
    SetTargetFPS(60);

    Game game;

    while (!WindowShouldClose()) {
        if (currentState == PLAYING) {
            if (eventTriggered(0.2)) {
                game.Update();
            }

            if (IsKeyPressed(KEY_UP) && game.snake.direction.y != 1){
            	game.running=true;
                game.snake.direction = {0, -1};
            }
            if (IsKeyPressed(KEY_DOWN) && game.snake.direction.y != -1){
            	game.running=true;
                game.snake.direction = {0, 1};
            }
            if (IsKeyPressed(KEY_LEFT) && game.snake.direction.x != 1){
            	game.running=true;
                game.snake.direction = {-1, 0};
            }
            if (IsKeyPressed(KEY_RIGHT) && game.snake.direction.x != -1){
            	game.running=true;
            	game.snake.direction = {1, 0};
			}
                
        }
        else if (currentState == GAME_OVER) {
            system("cls");
        }

        BeginDrawing();
        ClearBackground(green);
        DrawTexture(game.bgImage,0,0,WHITE);

        if (currentState == PLAYING) {
            game.Draw();
        } else {
            DrawText("GAME OVER", 240, 200, 40, RED);
            DrawText(TextFormat("Score: %d", game.score), 290, 300, 30, DARKGREEN);
            DrawText(TextFormat("High Score: %d", game.MaxScore), 260, 350, 30, DARKGREEN);
            DrawText("close the window to continue", 200, 550, 20, GRAY);
            DrawText("or press alt+f4", 260, 570, 20, GRAY);
        }

        EndDrawing();
    }
	CloseWindow();
}
    return 0;
}
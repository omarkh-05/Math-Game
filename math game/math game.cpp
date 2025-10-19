#include <iostream>
#include <cstdlib>
using namespace std;

enum enquestionlevel { easy = 1,med=2,hard=3,mix=4};

enum enoperationtype {add=1,sub=2,mul=3,Div=4,opmix=5};

struct stquestion
{
	int number1 = 0;
	int number2 = 0;
	enquestionlevel questionlevel;
	enoperationtype operationtype;
	short rightanswer=0;
	int playeranswer = 0;
	bool answerresult = false;
};

struct stQuizz { 
	stquestion quistionlist[100];
	short numberofquestion=0;
	enquestionlevel level;
	enoperationtype optype;
	short numberofwronganswer = 0;
	short numberofrightanswer = 0;
	bool ispass = false;
};


/*enter question requirments*/
int randomnumber(int From, int To)
{
	//Function to generate a random number
	int randNum = rand() % (To - From + 1) + From;
	return randNum;
}

short howmanyquestion()
{
	short questionnumber = 1;

	do {
		cout << " how many question do you want to answer : \n";
		cin >> questionnumber;
	} while (questionnumber < 1 || questionnumber >10);

	return questionnumber;
}

enquestionlevel enterquestionlevel()
{
	short level = 1;
	do {
		cout << "\nenter question level : [1]easy, [2]mid, [3]hard ,[4]mix ";
		cin >> level;
	} while (level < 1 || level >4);

	return (enquestionlevel)level;
}

enoperationtype enterquestionoptype()
{
	short operation = 1;
	do {
		cout << "enter operation type : [1]add, [2]sub, [3]mul ,[4]div ,[5]mix ";
		cin >> operation;
	} while (operation < 1 || operation>5);

	return (enoperationtype)operation;
}
/*enter question requirments*/



/*generate questions*/
int calculator(int number1, int number2, enoperationtype optype)
{
	switch (optype)
	{
	case enoperationtype::add:
		return number1+number2;
	case enoperationtype::sub:
		return number1 - number2;
	case enoperationtype::mul:
		return number1 * number2;
	case enoperationtype::Div:
		return number1 / number2;
	default:
		return number1 + number2;
	}
}

stquestion generateqeustions(enquestionlevel level, enoperationtype optype)
{
	stquestion question;

	if (level == enquestionlevel::mix)
	{
		level = (enquestionlevel)randomnumber(1, 3);
	}

	if (optype == enoperationtype::opmix)
	{
		optype=(enoperationtype)randomnumber(1, 4);
	}

	question.operationtype = optype;

	switch (level)
	{
	case enquestionlevel::easy:
		question.number1 = randomnumber(1, 10);
		question.number2 = randomnumber(1, 10);

		question.rightanswer = calculator(question.number1, question.number2, question.operationtype);
		question.questionlevel = level;
		return question;

	case enquestionlevel::med:
		question.number1 = randomnumber(10, 50);
		question.number2 = randomnumber(10, 50);

		question.rightanswer = calculator(question.number1, question.number2, question.operationtype);
		question.questionlevel = level;
		return question;

	case enquestionlevel::hard:
		question.number1 = randomnumber(50, 100);
		question.number2 = randomnumber(50, 100);

		question.rightanswer = calculator(question.number1, question.number2, question.operationtype);
		question.questionlevel = level;
		return question;
	}
return question;
}

void generatequizzquestion(stQuizz& Quizz)
{
	for (short questionnumber = 1; questionnumber <= Quizz.numberofquestion; questionnumber++)
	{
		Quizz.quistionlist[questionnumber] = generateqeustions(Quizz.level,Quizz.optype);
	}
}
/*generate questions*/



/*get text*/
string optypesympoltext(enoperationtype optype)
{
	switch (optype)
	{
	case enoperationtype::add:
		return "+";
	case enoperationtype::sub:
		return "-";
	case enoperationtype::mul:
		return "*";
	case enoperationtype::Div:
		return "/";
	default:
		return "mix";
	}
}

string leveltext(enquestionlevel level)
{
	string arrlevel[4] = {"easy","med","hard","mix"};
	return arrlevel[level - 1];
}

string ispasstext(bool pass)
{
	if (pass)
	{
		return "PASS :)";
	}
	else
	{
		return "FAIL :(";
	}
}
/*get text*/



/*print questions and cheack if it right*/
void printthequestion(stQuizz& Quizz, short questionnumber)
{
	cout << "round [" << questionnumber << "/" << Quizz.numberofquestion << "] " << endl;
	cout << Quizz.quistionlist[questionnumber].number1 << endl;
	cout << optypesympoltext(Quizz.quistionlist[questionnumber].operationtype) << endl;
	cout << Quizz.quistionlist[questionnumber].number2 << endl;
	cout << "--------------\n";
}

int playeranswer()
{
	int answer = 0;
	cin >> answer;
	return answer;
}

void setscreencolor(bool right)
{
	if (right)
	{
		system("color 2F");
	}
	else
	{
		system("color 4F"); //turn screen to Red
		cout << "\a";
	}
}

void cheackanswer(stQuizz& Quizz, short questionnumber)
{
	if (Quizz.quistionlist[questionnumber].playeranswer != Quizz.quistionlist[questionnumber].rightanswer)
	{
		Quizz.quistionlist[questionnumber].answerresult = false;
		Quizz.numberofwronganswer++;

		cout << "the answer is wrong :(\n";
		cout << "right answer is : " << Quizz.quistionlist[questionnumber].rightanswer << endl;
	}
	else
	{
		Quizz.quistionlist[questionnumber].answerresult = true;
		Quizz.numberofrightanswer++;

		cout << "the answer is right :)\n";
	}

	setscreencolor(Quizz.quistionlist[questionnumber].answerresult);

}

void askandgiverightanswer(stQuizz& Quizz)
{
	for (short questionnumber = 1; questionnumber <= Quizz.numberofquestion; questionnumber++)
	{
		printthequestion(Quizz, questionnumber);
		Quizz.quistionlist[questionnumber].playeranswer = playeranswer();
		cheackanswer(Quizz, questionnumber);
	}
	Quizz.ispass = (Quizz.numberofrightanswer>=Quizz.numberofwronganswer);
}
/*print questions and cheack if it right*/



void printquizzresult(stQuizz Quizz)
{
	cout << "\n";
	cout << "______________________________\n\n";
	cout << " Final Resutls is " <<
		ispasstext(Quizz.ispass);
	cout << "\n______________________________\n\n";

	cout << "Number of Questions: " << Quizz.numberofquestion <<
		endl;
	cout << "Questions Level : " <<
		leveltext(Quizz.level) << endl;
	cout << "OpType : " <<
		optypesympoltext(Quizz.optype) << endl;
	cout << "Number of Right Answers: " <<
		Quizz.numberofrightanswer << endl;
	cout << "Number of Wrong Answers: " <<
		Quizz.numberofwronganswer << endl;
	cout << "______________________________\n";
}

void screenreset()
{
	system("cls");
	system("0F");
}

void playgame()
{
	stQuizz Quizz;
	Quizz.numberofquestion = howmanyquestion();
	Quizz.level = enterquestionlevel();
	Quizz.optype = enterquestionoptype();

	generatequizzquestion(Quizz);
	askandgiverightanswer(Quizz);
	printquizzresult(Quizz);
}


void startgame()
{
	char playagain = 'Y';
	do {
		screenreset();
		playgame();

		cout << "do you want to play again ? Y/N ";
		cin >> playagain;
	} while (playagain == 'Y' || playagain == 'y');
}


int main()
{
	srand((unsigned)time(NULL));
	
	startgame();

	return 0;
}

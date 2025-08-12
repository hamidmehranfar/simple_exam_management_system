#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

struct student{
	char stu_name[100];
	long long int username;
	long long int password;
};

struct professor{
	char pro_name[100];
	long long int username;
	long long int password;
};

struct exam_clock{
	int month;
	int day;
	int hour;
	int minute;
};

struct list{
	char name[100];
	long long int username;
	long long int password;
};

struct exam_info{
	char name[100];
	int check;
	int hour;
	int minute;
	int code;
	int duration;
	int counter;
};

int Menu(void);

int Loginmenu(void);

void about(void);

int Managerlogin(void);

void Manager(void);

int check_stu(long long int username);

int check_pro(long long int username);

int count_stu(void);

int count_pro(void);

void Professorlogin(void);

void Professor(char name[100],long long int username);

void exam(long long int username);

void studentlogin(void);

void student(char name[100],long long int username);

int codecheck(long int code);

int count_info_exam(void);

void exam_taken(int code,long long int username);

int exam_start(int code,int duration,int hour,int minute);

void put_grade(long long int username,int code,char name[100],int grade,int number);

void put_exam(long long int username,int code,char name[100]);

void show_stu(void);

void show_pro(void);

void show_exam(int code);

void show_grade_stu(long long int username);

void show_exam_pro(long long int username);

void check_exam_pro(long long int username);

void show_grade_pro(long long int username,int code);

void show_stu_pro(int code);

int count_grade(void);

int count_exam(void);

void show_grade(long long int username,int code);

int one_grade(long long int username,int code);

int examcheck(int code,int month,int day,int hour,int minute,int duration);

int main(void){
	int ans=0;
	
	while(ans!=3){
		ans=Menu(); //show menu
		system("cls");
		
		if(ans==1){
			int temp=Loginmenu();
			
			if(temp==1){
				system("cls");
				int hold=Managerlogin(); 
				
				if(hold!=-1){//check manager informations
					Manager();
				}
			}
			
			else if(temp==2){
				Professorlogin();
			}
			
			else if(temp==3){
				studentlogin();
			}
			
		}
		else if(ans==2){
			system("cls");
			about();
		}
		
		else if(ans==3){
			printf("********\n* Exit *\n********\n\n");
			printf("Goodbye . Have a good time !!\n\n");
		}
		
	}
}

int Menu(void){
	
	system("cls");
	printf("******************************\n* Hello ladies and gentlemen *\n******************************\n\n");
	
	printf("\tMenu :\n");
	printf("\t1 -Login\n");
	printf("\t2 -About\n");
	printf("\t3 -Exit\n");
	printf("\nPlease enter your choice :  ");
	
	int n;
	scanf("%d",&n);
	return n;
}

int Loginmenu(void){
	
	printf("*********\n* Login *\n*********\n");
	
	printf("\n\tLogin as :\n");
	printf("\t1-Manager\n");
	printf("\t2-Professor\n");
	printf("\t3-Student\n\n");
	printf("Please Enter your choice :  ");
	
	int n;
	scanf("%d",&n);
	return n;
}

//show information about this program
void about(void){
	
	printf("*********\n* About *\n*********\n");
	printf("\nThis is a system for schools and universities that manage by manager and it use for exams and homeworks .");
	printf("\n\nPlease Enter any key to back :  ");
	int n;
	scanf("%d",&n);
}
int Managerlogin(void){
	
	char name[100];
	long long int password;
	printf("*****************\n* Manager login *\n*****************\n");
	printf("\nUsername : ");
	scanf("%s",name);
	printf("Password : ");
	scanf("%lld",&password);
	
	if(strcmp(name,"Hamid")==0 && password==1190325901){ // check Manager informations
		return 0;
	}
	
	else {
		printf("There is no manager with this informations!!!");
		int hold;
		printf("\n\nEnter any key to back :  ");
		scanf("%d",&hold);   //for keeping the page
		return -1;
	}
}

//check professor information
void Professorlogin(void){
	system("cls");
	long long int username,password;
	printf("******************\n* Professor login *\n******************");
	printf("\n\nUsername : ");
	scanf("%lld",&username);
	
	printf("Password : ");
	scanf("%lld",&password);
	
	int counter=count_pro();   //count professor list for searching
	counter/=3;     //every professor has three pieces of information
	
	FILE *check;
	check=fopen("professorlist.txt","r"); //open file for reading
	
	if(check==NULL){    //check that file is empty or not
		printf("\nThere is no professor right now!!");
		printf("\n\nEnter any key to back :  ");
		int hold;
		scanf("%d",&hold);   //for keepinp the page
		return;
	}
	else{
		char name[100],temp[100]; 
		long long int pass,user;
		
		for(int i=0;i<counter;i++){ 
			fgets(name,100,check);  //move the file pointer to next line
			
			fscanf(check,"%lld",&user);   //read from file
			
			fgets(temp,100,check);    //move the file pointer to next line
			
			fscanf(check,"%lld",&pass);   //read from file
			
			if(user==username && pass==password){ //check  professor information
			
				Professor(name,username);
				fclose(check); 
				return;
			}
			
			fgets(temp,100,check);  //move the file pointer to next line
		}
	}
	fclose(check);
	
	printf("!!! Not found !!!\n\n Press any key to back : ");
	int hold;
	scanf("%d",&hold);
}

//check student informations
void studentlogin(void){
	system("cls");
	long long int username,password;
	
	printf("****************\n* Student login *\n****************");
	printf("\n\nUsername : ");
	scanf("%lld",&username);
	
	printf("Password : ");
	scanf("%lld",&password);
	
	int counter=count_stu();  //count student list for searching
	counter/=3;  //every student has three pieces of information
	
	FILE *check;
	check=fopen("studentlist.txt","r"); 
	
	if(check==NULL){
		
		printf("\nThere is no student right now!!");
		printf("\n\nEnter any key to back :  ");
		int hold;
		scanf("%d",&hold);
		return;
	}
	
	else{
		
		char name[100];
		char temp[100];
		long long int pass,user;
		
		for(int i=0;i<counter;i++){
			fgets(name,100,check); 
			
			fscanf(check,"%lld",&user);
			
			fgets(temp,100,check);
			
			fscanf(check,"%lld",&pass);
			
			if(user==username && pass==password){
				student(name,username);
				return;
			}
			
			fgets(temp,100,check);
		}
	}
	fclose(check);
	
	printf("!!! Not found !!!\n\n Press any key to back : ");
	int hold;
	scanf("%d",&hold);
}

//manager menu
void Manager(void){
	int n=0;
	while(n!=4){
		
		system("cls");
		printf("***********\n* Manager *\n***********\n\n");
		printf("--------- Hello  Hamid ----------\n\n");
		
		printf("\tMenu :\n");
		printf("\t1-Signup students\n");
		printf("\t2-Signup professors\n");
		printf("\t3-Show lists\n");
		printf("\t4-Logout\n\n");
		
		printf("Enter your choice :  ");
		scanf("%d",&n);
		
		if(n==1){
			
			system("cls");
			
			printf("***********\n* Manager *\n***********\n\n");
			
			printf("Enter the number of students :  ");
			
			int counter;
			scanf("%d",&counter);
			
			fflush(stdin); //make it possible to use fgets after scanf
			
			struct student student1[counter]; 
			
			for(int i=0;i<counter;i++){   //Add students
			
				FILE *students;
				students=fopen("studentlist.txt","a");
				printf("\nEnter name of %d student :  \n",i+1);
				fgets(student1[i].stu_name,100,stdin);
				
				printf("\nEnter username of %d student :  \n",i+1);
				scanf("%lld",&student1[i].username);
				
				int temp=check_stu(student1[i].username);  //check that this username has not use befor
				
				while(temp==-1){
					
					printf("\nThis username is already used.Please choose another one :  ");
					scanf("%lld",&student1[i].username);
					temp=check_stu(student1[i].username);
					
				}
				
				printf("\nEnter password of %d student :  \n",i+1);
				scanf("%lld",&student1[i].password);
				
				fprintf(students,"%s%lld\n%lld\n",student1[i].stu_name,student1[i].username,student1[i].password);  //write information in student file
				
				fflush(stdin);
				fclose(students);
			}
			
			printf("\n\nStudents are registed .\n\nEnter any key to back :  ");
			int n;
			scanf("%d",&n);
			
		}
		else if(n==2){
			
			system("cls");
			
			printf("***********\n* Manager *\n***********\n\n");
			
			printf("Enter the number of professors :  ");
			
			int counter;
			scanf("%d",&counter);
			fflush(stdin);
			
			struct professor professor1[counter];
			
			for(int i=0;i<counter;i++){
				
				FILE *professor;
				professor=fopen("professorlist.txt","a");
				printf("\nEnter name of %d professor :  \n",i+1);
				fgets(professor1[i].pro_name,100,stdin);
				
				printf("\nEnter username of %d professor :  \n",i+1);
				scanf("%lld",&professor1[i].username);
				
				int temp=check_pro(professor1[i].username);  //check that this username has not use befor
				
				while(temp==-1){
					
					printf("\nThis username is already used.Please choose another one :  ");
					scanf("%lld",&professor1[i].username);
					temp=check_pro(professor1[i].username);
				}
				
				printf("\nEnter password of %d professor :  \n",i+1);
				scanf("%lld",&professor1[i].password);
				
				fprintf(professor,"%s%lld\n%lld\n",professor1[i].pro_name,professor1[i].username,professor1[i].password);  //write information in professor file
				
				fflush(stdin);
				fclose(professor);
			}
			
			printf("\n\nProfessors are registed .\n\nEnter any key to back :  ");
			int n;
			scanf("%d",&n);
		}
		
		else if(n==3){
			
			system("cls");
			printf("*****************\n* Manager lists *\n*****************\n\n");
			
			printf("\tLists :\n");
			printf("\t1-Students\n");
			printf("\t2-Professors\n");
			printf("\t3-Exams\n\n");
			
			printf("Enter your choice :  ");
			int ans;
			scanf("%d",&ans);
			
			if(ans==1){
				system("cls");
				printf("***********\n* Student *\n***********\n\n");
				
				show_stu();  //show student list with grades
				
			}
			else if(ans==2){
				system("cls");
				printf("*************\n* professor *\n*************\n\n");
			
				show_pro();  //show professor list with exams
				
			}
			else if(ans==3){
				system("cls");
				printf("*********\n* Exams *\n*********\n");
				
				printf("\n\nEnter code of the exam :  ");
				
				int code;
				scanf("%d",&code);
				
				show_exam(code);  //show questions of exams by its code
				
			}
		}
	}
}

//professor menu
void Professor(char name[100],long long int username){
	
	int temp2=strlen(name);
	
	name[temp2-1]='\0';  //delete \n at the end of the string
	
	long long hold=username;
	int n=0,code_e,code;
	
	while(n!=5){
		
		system("cls");
		printf("*************\n* Professor *\n*************\n");
		printf("-------------- Hello %s --------------\n\n",name);
		
		printf("\tMenu : \n");
		printf("\t1-Add exam\n");
		printf("\t2-Show exam\n ");
		printf("\t3-Show students grades\n");
		printf("\t4-Show built quiz\n");
		printf("\t5-Logout\n\n");
		
		printf("Enter your choice :  ");
		scanf("%d",&n);
		
		if(n==1){
			
			system("cls");
			exam(hold);  //add exam
			
		}
		
		else if(n==2){
			
			system("cls");
			printf("*********\n* Exams *\n*********\n");
			
			printf("\nEnter code of the exam :  ");
			scanf("%d",&code_e);
			
			show_exam(code_e);  //show exam by its code
			
		}
		
		else if(n==3){
			
			system("cls");
			printf("***********\n* Student *\n***********\n\n");
			
			printf("Enter code of the exam :  ");
			scanf("%d",&code);
			
			printf("\n");
			
			show_stu_pro(code); //show student grade 
			
		}
		else if(n==4){
			
			system("cls");
			printf("**************\n* Built Exam *\n**************\n\n");
			
			check_exam_pro(username);  //show exams that professor made
			
		}
	}
}

//make exam by professor
void exam(long long int username){
	
	long long int hold1=username;
	printf("********\n* Exam *\n********\n\n");
	
	printf("Enter the code of lesson :  ");
	int code;
	scanf("%d",&code);
	
	fflush(stdin);
	
	int check_code;
	check_code = codecheck(code);  //check that this exam code has not use befor
	
	while(check_code==-1){
		
		printf("This code is already used.Please choose another :\n");
		scanf("%d",&code);
		check_code = codecheck(code);
		
	}
	fflush(stdin);
	
	printf("\nEnter the name of lesson :  ");
	char name[100];
	fgets(name,100,stdin);
	
	int hold3=strlen(name);
	name[hold3-1]='\0';   //delete \n at the end of the string
	
	put_exam(hold1,code,name);  // put exam for professor
	
	printf("\nEnter the exam duration :  ");
	
	int duration;
	scanf("%d",&duration);
	
	time_t date=time(NULL);  // get current time in second
	
	struct tm *check=localtime(&date);   //get current date
	
	struct exam_clock temp;
	
	temp.month=check->tm_mon+1;  //get current month
	
	temp.day=check->tm_mday;  //get current day
	
	temp.hour=check->tm_hour;  //get current hours
	
	temp.minute=check->tm_min;  //get current minute
	
	printf("\nEnter the date of exam :\n\n");
	printf("current date : %d / %d / 2022      current time : %d : %d\n", temp.day , temp.month , temp.hour , temp.minute);  //show current date
	
	printf("\nEnter the month :  ");
	int month;
	scanf("%d",&month);
	
	while(month<temp.month || month>12){  //check exam month
	
		printf("Please enter correct month :  ");
		scanf("%d",&month);
		
	}
	
	printf("\nEnter the day :  ");
	int day;
	scanf("%d",&day);
	
	if(month==temp.month || day>30){  //check exam day
	
		while(day<temp.day || day >31){
			
			printf("Please enter correct day :  ");
			scanf("%d",&day);
			
		}
	}
	
	printf("\nEnter the hours :  ");
	int hours;
	scanf("%d",&hours);
	
	if((month==temp.month && day==temp.day) || hours>24){  //check exam hours
		
		while(hours<temp.hour || hours>24){  
			
			printf("Please enter correct hour :  ");
			scanf("%d",&hours);
			
		}
	}
	
	printf("\nEnter the minute :  ");
	int minute;
	scanf("%d",&minute);
	
	if((month==temp.month && day==temp.day && hours==temp.hour)){  //check exam minute
		
		while(minute<temp.minute || minute>60){
			
			printf("Please enter correct minute :  ");
			scanf("%d",&minute);
			
		}
	}
	//exam date
	temp.month=month;
	temp.day=day;
	temp.hour=hours;
	temp.minute=minute;
	
	system("cls");
	printf("*************\n* Questions *\n*************\n\n");
	
	FILE *info;  //exem information
	
	info=fopen("information.txt","a");
	
	FILE *question;  //exam questions
	
	question=fopen("questions.txt","a");
	
	printf("Enter the number of questions :  ");
	int number;
	scanf("%d",&number);
	fflush(stdin);
	
	fprintf(info,"%d %s %d %d %d %d %d %d\n", code , name , duration , number , temp.month , temp.day , temp.hour , temp.minute);  //write exam information
	
	fprintf(question,"%d %d %d %d %d %d %d\n",code,number,duration,temp.month,temp.day,temp.hour,temp.minute);  //write some of exam information
	
	char qu[300];
	char op[4][20];
	int answer;
	
	for(int i=0;i<number;i++){
		
		printf("Enter the %d question :\n",i+1);
		fgets(qu,300,stdin);
		
		printf("Enter test options sortly :\n");
		
		for(int j=0;j<4;j++){
			
			fgets(op[j],20,stdin);
			
		}
		
		printf("Enter the answer :  ");
		scanf("%d",&answer);
		
		fprintf(question,"%s1-%s2-%s3-%s4-%s%d\n",qu,op[0],op[1],op[2],op[3],answer);  //write exam quetions
		
		fflush(stdin);
		
	}
	
	fclose(question);
	fclose(info);
	
	printf("The exam is registered . press any key to back :  ");
	int hold;
	scanf("%d",&hold);
}

//student menu
void student(char name[100],long long int username){
	
	int ho=strlen(name);
	name[ho-1]='\0';  //delete \n at the end of the string
	
	long long hold1=username;
	int n=0;
	
	while(n!=2){
		
		system("cls");
		printf("***********\n* Student *\n***********\n\n");
		
		printf("---------- Hello %s------------\n\n",name);
		
		printf("\tMenu : \n");
		printf("\t1-Show exam lists\n");
		printf("\t2-Logout\n\n");
		printf("Enter your choice :  ");
		scanf("%d",&n);
		
		system("cls");
		printf("*******************\n* Exam information *\n*******************\n\n");
		
		if(n==1){
			FILE *examlist;
			examlist=fopen("information.txt","r");
			
			if(examlist==NULL){
				
				printf("There is no exam !!");
				printf("\n\nEnter any key to back : ");
				int hold;
				scanf("%d",&hold);
				
			}
			
			else{
				
				int temp=count_info_exam();  //count exam that are made
				
				struct exam_clock exam_time;
				
				int code,duration,counter;
				
				struct exam_info send[temp];
				
				char name_l[100];
				char temp1[100];
				
				for(int i=0;i<temp;i++){
					
					//read exam information 
					
					fscanf(examlist,"%lld",&code);
					fscanf(examlist,"%s",&name_l);
					fscanf(examlist,"%d",&duration);
					fscanf(examlist,"%d",&counter);
					
					//read exam time
					
					fscanf(examlist,"%d",&exam_time.month);
					fscanf(examlist,"%d",&exam_time.day);
					fscanf(examlist,"%d",&exam_time.hour);
					fscanf(examlist,"%d",&exam_time.minute);
					
					printf("%d - name : %s  ---  code : %d  ---  duration : %d  ---  date : %d / %d  ---  time %d : %d\n",i+1,name_l,code,duration,exam_time.day,exam_time.month,exam_time.hour,exam_time.minute);
					
					int check_exam=examcheck(code,exam_time.month,exam_time.day,exam_time.hour,exam_time.minute,duration);  //check exam time
					
					if(check_exam==-1){
						
						printf("\nExam has not started !!\n\n");
						
					}
					
					else if(check_exam==0){
						
						printf("\nExam is on performing !!\n\n");
						
					}
					
					else{
						
						printf("\nExam is finished !!\n\n");
						
					}
					//save exam information
					
					send[i].check=check_exam;
					send[i].code=code;
					
					send[i].hour=exam_time.hour;
					send[i].minute=exam_time.minute;
	
					send[i].counter=counter;
					send[i].duration=duration;
					strcpy(send[i].name,name_l);
					
					fgets(temp1,100,examlist);  //move the file pointer to next line
					
				}
				
				printf("\nEnter your choice (0 to back):  ");
				int choice;
				scanf("%d",&choice);
				
				if(choice!=0 && choice<=temp){
					
					if(send[choice-1].check==0){
						
						//check exam
						int one=one_grade(username,send[choice-1].code);
						
						if(one==0){
							
							//start exam
							int grade = exam_start(send[choice-1].code,send[choice-1].duration,send[choice-1].hour,send[choice-1].minute);
							
							put_grade(username,send[choice-1].code,send[choice-1].name,grade,send[choice-1].counter);
							
						}
						else{
							
							printf("\nYou already attend in this exam !!!!!!\n\n");
							
							show_grade(username,send[choice-1].code);
							
						}
					}
					
					else if(send[choice-1].check==-1){
						
						printf("\nExam has not started !!\n");
						
						printf("\nEnter any key to back :  ");
						int n;
						scanf("%d",&n);
						
					}
					
					else{
						
						show_grade(username,send[choice-1].code);
					}
				}
			}
			fclose(examlist);
		}
	}
}

//take exam from students
int exam_start(int code,int duration,int hour,int minute){
	FILE *exam;
	exam=fopen("questions.txt","r");
	
	int code_check;
	int counter;
	char temp[300];
	
	fscanf(exam,"%d",&code_check);  //read exam code
	
	fscanf(exam,"%d",&counter);
	
	fgets(temp,300,exam);
	
	while(code_check!=code){
		
		for(int i=0;i<counter*6;i++){
			
			fgets(temp,300,exam);  //skip the questions
			
		}
		
		fscanf(exam,"%d",&code_check);
		fscanf(exam,"%d",&counter);
		fgets(temp,300,exam);
		
	}
	
	system("cls");
	printf("*************\n* Questions *\n*************\n\n");
	
	int hou,min;
	time_t date=time(NULL);  //  get current time in second
	
	struct tm *check=localtime(&date);  // get current date 
	
	hou=check->tm_hour; 
	min=check->tm_min;
	
	// check different between current time and exam time
	int ans_hour=hou-hour; 
	int ans_min=min-minute;
	
	if(ans_hour==0){
		
		if(ans_min<duration){
			
			duration-=ans_min;  //calculate exam duration
			
		}
		else{
			
			printf("Exam is finished !!\n\n");
			printf("Enter any key to back :  ");
			int n;
			scanf("%d",&n);
			return 0;
			
		}
		
	}
	else if(ans_hour>=0){
		
		int sum=(ans_hour-1)*60;
		sum+=(60-minute)+min;
		
		if(sum<duration){
			
			duration-=sum;  //calculate exam duration
		}
		else{
			
			printf("Exam is finished !!\n\n");
			printf("Enter any key to back :  ");
			int n;
			scanf("%d",&n);
			return 0;
			
		}
		
	}
	
	char qu[300],op[20];
	int answer=1,correct=0,check_a,qu_count=1;
	
	time_t timer,now;
	
	now=time(NULL);  
	
	timer=time(NULL)-now;  //exam timer
	
	duration*=60;
	
	while(timer<duration && qu_count<=counter){  //check exam duration
		
		//show questions
		fgets(qu,300,exam);
		printf("%s",qu);
		
		fgets(op,20,exam);
		printf("%s",op);
		
		fgets(op,20,exam);
		printf("%s",op);
		
		fgets(op,20,exam);
		printf("%s",op);
		
		fgets(op,20,exam);
		printf("%s",op);
		
		printf("Enter your chioce (Enter 0 to pass):  ");
		scanf("%d",&answer);
		
		fscanf(exam,"%d",&check_a);
		
		if(check_a==answer){  //check answer
			
			correct++;
			
		}
		if(check_a<5 && check_a>0){  //check answered questions
			
			qu_count++;
			
		}
		
		fgets(temp,300,exam);  //move file pointer to next line
		system("cls");
		
		printf("*************\n* Questions *\n*************\n\n");
		
		printf("Questions you answered is %d\n\n",qu_count-1);
		
		timer=time(NULL)-now;  //check time
		
		if(timer>8*(duration)/10){
			
			printf("Warning !! less than 80%c of time is remain !!\n\n",'%');
			
		}	
	}
	
	printf("Exam registed succesfully.\n\nEnter any key to back :  ");
	
	int holding;
	scanf("%d",&holding);
	
	return correct;
}

//check student username that must be unique
int check_stu(long long int username){
	
	//count student list
	int temp=count_stu();
	temp/=3;
	
	FILE *check;
	check=fopen("studentlist.txt","r");
	
	if(fopen==NULL){
		
		return 0;
		
	}
	
	else{
		
		char hold[100];
		long long int user;
		
		for(int i=0;i<temp;i++){
			
			fgets(hold,100,check);
			
			fscanf(check,"%lld",&user);
			
			if(user==username){
				
				return -1;
				
			}
			
			fgets(hold,100,check);
			fgets(hold,100,check);
			
		}
	}
	return 0;
}

//check professor username that must be unique
int check_pro(long long int username){
	
	//count professor list
	int temp=count_pro();
	temp/=3;
	
	FILE *check;
	check=fopen("professorlist.txt","r");
	
	if(fopen==NULL){
		
		return 0;
		
	}
	
	else{
		
		char hold[100];
		long long int user;
		
		for(int i=0;i<temp;i++){
			
			fgets(hold,100,check);
			fscanf(check,"%lld",&user);
			
			if(user==username){
				
				return -1;
				
			}
			
			fgets(hold,100,check);
			fgets(hold,100,check);
		}
	}
	return 0;
}

//count student list
int count_stu(void){
	
	FILE *hold;
	hold=fopen("studentlist.txt","r");
	
	int counter=0;
	char s1[100];
	
	while(fgets(s1,100,hold)!=NULL){
		
		counter++;
	}
	fclose(hold);
	
	return counter;
}

//count professors list
int count_pro(void){
	
	FILE *hold;
	hold=fopen("professorlist.txt","r");
	
	int counter=0;
	char s1[100];
	
	while(fgets(s1,100,hold)!=NULL){
		
		counter++;
	}
	
	fclose(hold);
	
	return counter;
}

//check exam code that must be unique
int codecheck(long int code){
	
	int temp=count_info_exam();
	
	FILE *check;
	check=fopen("information.txt","r");
	
	if(fopen==NULL){
		return 0;
	}
	
	char hold[200];
	long long int user;
	int code_check;
	
	for(int i=0;i<temp;i++){
		
		fscanf(check,"%d",&code_check);
		
		if(code_check==code){
			
			return -1;
		}
		
		fgets(hold,200,check);
	}
	
	fclose(check);
	
	return 1;
}

//count the exams that made 
int count_info_exam(void){
	
	FILE *hold;
	hold=fopen("information.txt","r");
	
	if(hold==NULL){
		return 0;
	}
	
	int counter=0;
	char s1[100];
	
	while(fgets(s1,100,hold)!=NULL){
		counter++;
	}
	
	fclose(hold);
	
	return counter;
}

//put grade for student
void put_grade(long long int username,int code,char name[100],int grade,int number){
	
	FILE *put;
	put=fopen("grade.txt","a");
	
	fprintf(put,"%lld code : %d --- name : %s --- grade : %d / %d\n",username,code,name,grade,number);
	
	fclose(put);
}

//put exam for professor
void put_exam(long long int username,int code,char name[100]){
	
	FILE *put;
	put=fopen("examlist.txt","a");
	
	fprintf(put,"%lld code : %d --- name : %s\n",username,code,name);
	
	fclose(put);
}

//show exam to professor and manager
void show_exam(int code){
	
	FILE *exam;
	exam=fopen("questions.txt","r");
	
	if(exam==NULL){
		
		printf("\nThere is no exam !!\n\n");
		printf("Enter any key to back :  ");
		int n;
		scanf("%d",&n);
		return;
		
	}
	
	int code_check;
	int counter;
	int duration;
	char temp[300];
	
	struct exam_clock time;
	
	fscanf(exam,"%d",&code_check);
	fscanf(exam,"%d",&counter);
	
	if(code_check==code){
		
		fscanf(exam,"%d",&duration);
		fscanf(exam,"%d",&time.month);
		fscanf(exam,"%d",&time.day);
		fscanf(exam,"%d",&time.hour);
		fscanf(exam,"%d",&time.minute);
		fgets(temp,300,exam);
		
	}
	
	else{
		
		fgets(temp,300,exam);
		
		while(code_check!=code){
			
			for(int i=0;i<(counter*6)-1;i++){
				
				fgets(temp,300,exam);
			}
			
			if(fgets(temp,300,exam)==NULL){
				
				printf("There is no exam with this code !!\n\n");
				printf("Enter any key to back :  ");
				int hold;
				scanf("%d",&hold);
				return;
				
			}
			fscanf(exam,"%d",&code_check);
			fscanf(exam,"%d",&counter);
			fscanf(exam,"%d",&duration);
			
			fscanf(exam,"%d",&time.month);
			fscanf(exam,"%d",&time.day);
			fscanf(exam,"%d",&time.hour);
			fscanf(exam,"%d",&time.minute);
			fgets(temp,300,exam);
			
		}	
	}
	
	system("cls");
	printf("date : %d / %d        time : %d : %d        duration : %d\n\n",time.day,time.month,time.hour,time.minute,duration);
	
	char qu[300],op[20];
	int answer;
	
	for(int i=0;i<counter;i++){
		
		fgets(qu,300,exam);
		printf("%s",qu);
		
		fgets(op,20,exam);
		printf("%s",op);
		
		fgets(op,20,exam);
		printf("%s",op);
		
		fgets(op,20,exam);
		printf("%s",op);
		
		fgets(op,20,exam);
		printf("%s",op);
		
		fscanf(exam,"%d",&answer);
		printf("answer is %d\n\n",answer);
		
		fgets(qu,300,exam);
	}
	
	fclose(exam);
	
	printf("\nEnter any key to back :  ");
	int hold;
	scanf("%d",&hold);
}

//show students list to manager sortly
void show_stu(void){
	
	FILE *show;
	show=fopen("studentlist.txt","r");
	
	int temp=count_stu();
	temp/=3;
	
	char temp1[100];
	struct list stu_list[temp],hold;
	
	for(int i=0;i<temp;i++){
		
		fgets(stu_list[i].name,300,show);
		
		int hold=strlen(stu_list[i].name);
		stu_list[i].name[hold-1]='\0';
		fscanf(show,"%lld",&stu_list[i].username);
		
		fgets(temp1,100,show);
		
		fscanf(show,"%lld",&stu_list[i].password);
		fgets(temp1,100,show);
	}
	
	//sort by name
	for(int i=0;i<temp;i++){
		
		for(int j=0;j<temp-1;j++){
			
			if(strcmp(stu_list[j].name,stu_list[j+1].name)>0){
				
				hold=stu_list[j];
				stu_list[j]=stu_list[j+1];
				stu_list[j+1]=hold;
				
			}
		}
	}
	
	for(int i=0;i<temp;i++){
		
		printf("** Name : %-15s    ",stu_list[i].name);
		
		printf("Username : %-15lld",stu_list[i].username);
		
		printf("Password : %-15lld\n",stu_list[i].password);
		
		show_grade_stu(stu_list[i].username);
		
		printf("-----------------------------------------------------------------------------------\n");
		printf("\n");
	}
	
	fclose(show);
	
	printf("Enter any key to back :  ");
	int n;
	scanf("%d",&n);
}

//show professors list to manager sortly
void show_pro(void){
	
	FILE *show;
	show=fopen("professorlist.txt","r");
	
	int temp=count_pro();
	temp/=3;
	
	char temp1[100];
	struct list pro_list[temp],hold;
	
	for(int i=0;i<temp;i++){
		
		fgets(pro_list[i].name,300,show);
		int hold=strlen(pro_list[i].name);
		pro_list[i].name[hold-1]='\0';
		
		fscanf(show,"%lld",&pro_list[i].username);
		fgets(temp1,100,show);
		
		fscanf(show,"%lld",&pro_list[i].password);
		fgets(temp1,100,show);
	}
	
	//sort by name
	for(int i=0;i<temp;i++){
		
		for(int j=0;j<temp-1;j++){
			
			if(strcmp(pro_list[j].name,pro_list[j+1].name)>0){
				
				hold=pro_list[j];
				pro_list[j]=pro_list[j+1];
				pro_list[j+1]=hold;
				
			}
		}
	}
	
	for(int i=0;i<temp;i++){
		
		printf("** Name : %-20s    ",pro_list[i].name);
		
		printf("Username : %-15lld",pro_list[i].username);
		
		printf("Password : %-15lld\n",pro_list[i].password);
		
		show_exam_pro(pro_list[i].username);
		
		printf("-----------------------------------------------------------------------------------\n");
		printf("\n");
	}
	
	fclose(show);
	
	printf("Enter any key to back :  ");
	int n;
	scanf("%d",&n);
}

//show student grade to manager
void show_grade_stu(long long int username){
	
	FILE *show;
	show=fopen("grade.txt","r");
	
	if(show==NULL){
		
		return;
	}
	
	long long int user;
	
	int hold=count_grade();
	
	char grade[300];
	
	for(int i=0;i<hold;i++){
		
		fscanf(show,"%lld",&user);
		
		if(user==username){
			
			fgets(grade,300,show);
			printf("\n** Grade : %s",grade);
		}
		
		else{
			
			fgets(grade,300,show);
		}
	}
	fclose(show);
}

//show exams that a professor made to manager
void show_exam_pro(long long int username){
	
	FILE *show;
	show=fopen("examlist.txt","r");
	
	if(show==NULL){
		
		return;
	}
	
	long long int user;
	int temp;
	
	int hold=count_exam();
	
	char exam[300];
	
	for(int i=0;i<hold;i++){
		
		fscanf(show,"%lld",&user);
		
		if(user==username){
			
			fgets(exam,300,show);
			printf("\n** Exam : %s\n",exam);
		}
		
		else{
			
			fgets(exam,300,show);
		}
	}
	fclose(show);
}

//count grade list lines
int count_grade(void){
	
	FILE *hold;
	hold=fopen("grade.txt","r");
	
	int counter=0;
	char s1[100];
	
	while(fgets(s1,100,hold)!=NULL){
		
		counter++;
	}
	
	fclose(hold);
	
	return counter;
}

//count examlist lines
int count_exam(void){
	
	FILE *hold;
	hold=fopen("examlist.txt","r");
	
	int counter=0;
	char s1[100];
	
	while(fgets(s1,100,hold)!=NULL){
		
		counter++;
	}
	
	fclose(hold);
	
	return counter;
}

//show exam grade to students
void show_grade(long long int username,int code){
	
	FILE *show;
	show=fopen("grade.txt","r");
	
	int temp=count_grade();
	
	long long int user;
	int code_check;
	
	char grade[20];
	char ch1[100],ch2[100],ch3[100];
	
	for(int i=0;i<temp;i++){
		
		fscanf(show,"%lld",&user);
		
		if(user==username){
			
			fscanf(show,"%s %s %d",ch1,ch2,&code_check);
			
			if(code_check==code){
				
				fscanf(show,"%s %s %s",ch1,ch2,ch3);
				fscanf(show,"%s %s %s",ch1,ch2,ch3);
				fscanf(show,"%s",ch1);
				
				fgets(grade,20,show);
				
				printf("\nYour grade is %s\n\n",grade);
				
				printf("Enter any key to back :  ");
				int n;
				scanf("%d",&n);
				
				fclose(show);
				return;
			}
		}
		fgets(ch1,100,show);
	}
	
	fclose(show);
	printf("\nYou do not attend the exam !!\n\n");
	
	printf("Enter any key to back :  ");
	int n;
	scanf("%d",&n);
	
}

//Avoid taking the exam again for students
int one_grade(long long int username,int code){
	FILE *show;
	show=fopen("grade.txt","r");
	
	if(show==NULL){
		
		return 0;
	}
	
	int temp=count_grade();
	
	long long int user;
	int code_check;
	
	char ch1[100],ch2[100];
	
	for(int i=0;i<temp;i++){
		
		fscanf(show,"%lld",&user);
		
		if(user==username){
			
			fscanf(show,"%s %s %d",ch1,ch2,&code_check);
			
			if(code_check==code){
				
				fclose(show);
				return 1;
			}
		}
		
		fgets(ch1,100,show);
	}
	
	fclose(show);
	return 0;
}

//check exam time to show exam status
int examcheck(int code,int month,int day,int hour,int minute,int duration){
	
	time_t date=time(NULL);
	
	struct tm *check=localtime(&date);
	
	struct exam_clock temp;
	
	//get current date
	temp.month=check->tm_mon+1;
	temp.day=check->tm_mday;
	temp.hour=check->tm_hour;
	temp.minute=check->tm_min;
	
	//check different between current time and exam time
	int ans_mon=temp.month-month;
	int ans_day=temp.day-day;
	int ans_hour=temp.hour-hour;
	int ans_min=temp.minute-minute;
	
	//check exam time
	if(ans_mon<0 || (ans_mon==0 && ans_day<0)){ 
		
		return -1;
	}
	
	else if(ans_mon==0 && ans_day==0){
		
		if(ans_hour==0){
			
			if(ans_min<0){
				
				return -1;
			}
			
			else if(ans_min<duration){
				
				return 0;
			}
			
			else{
				return 1;
			}
		}
		
		else if(ans_hour>0){
			
			int sum=(ans_hour-1)*60;
			sum+=(60-minute)+temp.minute;
			
			if(sum<duration){
				
				return 0;
			}
			
			else{
				return 1;
			}
		}
		
		else{
			
			return -1;
		}
	}
	
	else {
		
		return 1;
	}
}

//show exams that a professor made to himself
void check_exam_pro(long long int username){
	
	FILE *check;
	check=fopen("examlist.txt","r");
	
	if(check==NULL){
		
		printf("There is no built exam .\n");
		printf("\n\nEnter any key to back :  ");
		int n;
		scanf("%d",&n);
		return;
	}
	
	long long int user;
	int temp;
	
	int hold=count_exam();
	
	char exam[300];
	
	for(int i=0;i<hold;i++){
		
		fscanf(check,"%lld",&user);
		
		if(user==username){
			
			fgets(exam,300,check);
			printf("\nExam : %s",exam);
			
		}
		
		else{
			
			fgets(exam,300,check);
		}
	}
	
	fclose(check);
	
	printf("\nEnter any key to back :  ");
	int n;
	scanf("%d",&n);
}

//show student list to professor
void show_stu_pro(int code){
	
	FILE *show;
	show=fopen("studentlist.txt","r");
	
	int temp=count_stu();
	temp/=3;
	
	char temp1[100];
	
	struct list stu_list[temp],hold;
	
	for(int i=0;i<temp;i++){
		
		fgets(stu_list[i].name,300,show);
		int hold=strlen(stu_list[i].name);
		stu_list[i].name[hold-1]='\0';
		
		fscanf(show,"%lld",&stu_list[i].username);
		fgets(temp1,100,show);
		
		fscanf(show,"%lld",&stu_list[i].password);
		fgets(temp1,100,show);
	
	}
	
	//sort by name
	for(int i=0;i<temp;i++){
		
		for(int j=0;j<temp-1;j++){
			
			if(strcmp(stu_list[j].name,stu_list[j+1].name)>0){
				
				hold=stu_list[j];
				stu_list[j]=stu_list[j+1];
				stu_list[j+1]=hold;
			}
		}
	}
	
	for(int i=0;i<temp;i++){
		
		printf("** Name : %-15s    ",stu_list[i].name);
		
		printf("Username : %-15lld",stu_list[i].username);
		
		printf("Password : %-15lld\n",stu_list[i].password);
		
		show_grade_pro(stu_list[i].username,code);
		
		printf("-----------------------------------------------------------------------------------\n");
		printf("\n");
	}
	
	fclose(show);
	
	printf("Enter any key to back :  ");
	int n;
	scanf("%d",&n);
}

//show student garde to professor
void show_grade_pro(long long int username,int code){
	
	FILE *show;
	show=fopen("grade.txt","r");
	
	if(show==NULL){
		return;
	}
	
	long long int user;
	
	int hold=count_grade();
	
	char grade[100];
	int code_c;
	char ch1[100],ch2[100],ch3[100];
	
	for(int i=0;i<hold;i++){
		
		fscanf(show,"%lld",&user);
		
		if(user==username){
			
			fscanf(show,"%s %s %d",ch1,ch2,&code_c);
			
			if(code_c==code){
				
				fscanf(show,"%s %s %s",ch1,ch2,ch3);
				fscanf(show,"%s %s %s",ch1,ch2,ch3);
				
				fgets(grade,100,show);
				
				printf("\n** Grade : %s",grade);
				break;
			}
			
			fgets(grade,300,show);
		}
		
		else{
			
			fgets(grade,300,show);
		}
	}
	
	fclose(show);
}

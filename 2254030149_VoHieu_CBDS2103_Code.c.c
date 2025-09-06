#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h> 

struct employee 
{
    long long int id;
    char name[25];
    float salary;
    int order_number;
};

struct Node 
{
    struct employee data;
    struct Node* next;
};

struct Node* head = NULL;
int employee_count = 0; 

int is_th_employee(int n) {
    return employee_count == n;
}

void insert_at_beginning(long long int id, const char* name, float salary) 
{
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data.id = id;
    strncpy(newNode->data.name, name, sizeof(newNode->data.name));
    newNode->data.salary = salary;
    newNode->data.order_number = employee_count + 1;

    newNode->next = head;
    head = newNode;
    employee_count++;

    printf("\n*The Employee No.%d Information has been saved at the beginning of the list.*\n", newNode->data.order_number);
}

void insert_at_end(long long int id, const char* name, float salary) 
{
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data.id = id;
    strncpy(newNode->data.name, name, sizeof(newNode->data.name));
    newNode->data.salary = salary;
    newNode->data.order_number = employee_count + 1;
    newNode->next = NULL;

    if (head == NULL) 
    {
        head = newNode;
    } 
    else 
    {
        struct Node* lastNode = head;
        while (lastNode->next != NULL) 
        {
            lastNode = lastNode->next;
        }
        lastNode->next = newNode;
    }
    
    employee_count++;
    printf("\n*The Employee No.%d Information has been saved at the end of the list.*\n", newNode->data.order_number);
}

void insert_after_first_emp(long long int id, const char* name, float salary) 
{
    struct Node* newNode = (struct Node*) malloc(sizeof(struct Node));
    struct Node* emp = head;

    newNode->data.id = id;
    strncpy(newNode->data.name, name, sizeof(newNode->data.name));
    newNode->data.salary = salary;
    newNode->data.order_number = employee_count + 1;
    newNode->next = emp->next;

    emp->next = newNode;
    employee_count++;
}

void insert_after_second_emp(long long int id, const char* name, float salary) 
{
    struct Node* newNode = (struct Node*) malloc(sizeof(struct Node));
    struct Node* emp = head;

    newNode->data.id = id;
    strncpy(newNode->data.name, name, sizeof(newNode->data.name));
    newNode->data.salary = salary;
    newNode->data.order_number = employee_count + 1;

    for (int i = 0; i < 2 && emp != NULL; i++) 
    {
        emp = emp->next;
    }

    if (emp != NULL) 
    {
        newNode->next = emp->next;
        emp->next = newNode;
    }
    employee_count++;
}

void insert_after_third_emp(long long int id, const char* name, float salary) 
{
    struct Node* newNode = (struct Node*) malloc(sizeof(struct Node));
    struct Node* emp = head;

    newNode->data.id = id;
    strncpy(newNode->data.name, name, sizeof(newNode->data.name));
    newNode->data.salary = salary;
    newNode->data.order_number = employee_count + 1;

    for (int i = 0; i < 3 && emp != NULL; i++) 
    {
        emp = emp->next;
    }

    if (emp != NULL) 
    {
        newNode->next = emp->next;
        emp->next = newNode;
    }
    employee_count++;
}

int Empty_or_Not() 
{
    return head == NULL;
}

void traverse_employees() 
{
    struct Node* emp = head;
    if (emp != NULL) 
    {
        printf("\nEmployee Information:\n");
        printf("+----------------------+----------------------+----------------------+----------------------+\n");
        printf("| Employee Number      | ID                   | Name                 | Salary               |\n");
        printf("+----------------------+----------------------+----------------------+----------------------+\n");

        while (emp != NULL)
        {
            printf("| %-20d | %-20lld | %-20s | $%.2f\n", emp->data.order_number, emp->data.id, emp->data.name, emp->data.salary);
            emp = emp->next;
        }

        printf("+----------------------+----------------------+----------------------+----------------------+\n");
    }
	else 
	{
        printf("\n*You haven't entered any Employee Information*\n");
    }
}

void insert_line()
{
	for(int i = 0; i <= 92; i++)
	{
		printf("_");
	
	}
		printf("\n");
}

void Menu() 
{ 
    printf("Have a good day! What do you want to do? \n\n");
    insert_line();
    printf("\n  MENU:\n");
    printf(" \t* Press [1]: To Create an empty linked list \n");
    printf(" \t* Press [2]: To Insert new employee node \n");
    printf(" \t* Press [3]: To Check if list is Empty or Not \n");
    printf(" \t* Press [4]: To Traverse employees linked list \n");
    printf(" \t* Press [5]: To Exit  \n");
    printf("\t\n Other selection won't be accepted!\n");
}

void get_valid_name(const char* prompt, char* name) {
    while (1) 
	{
        printf("%s", prompt);
        if (fgets(name, 25, stdin))
		{
            name[strcspn(name, "\n")] = 0;
            if (strlen(name) == 24 && name[23] != '\0') {
                while (getchar() != '\n'); 
                printf("\n*Name too long. Please enter a name with fewer than 24 characters.*\n");
                insert_line();
                continue; 
            }
            
            int valid = 1;
            for (int i = 0; name[i] != '\0'; i++) {
                if (!isalpha(name[i]) && name[i] != ' ') {
                    valid = 0;
                    break;
                }
            }
            if (valid) 
			{
                break; 
            } 
			else 
			{
                printf("\n*Invalid name. Please enter a name with alphabetical characters and spaces only.*\n");
                insert_line();
            }
        } 
		else 
		{
            printf("\n*Error reading input. Please try again.*\n");
            insert_line();
        }
    }
}

long long int get_Valid_Number(const char* prompt) 
{
    long long int value;
    char input[20];
    int validInput = 0;

    while (!validInput) 
    {
        printf("%s", prompt);
        scanf("%s", input);
        
        char* endptr;
        value = strtoll(input, &endptr, 10); 
        
        if (*endptr != '\0')
        {
            printf("\n*Invalid input. Please enter a valid integer.*\n");
        }
        else if (value < 0)
        {
            printf("\n*Invalid input. Please enter a non-negative integer.*\n");
        }
        else
        {
            validInput = 1;
        }
    }
    return value;
}

void free_list() 
{
    while (head != NULL) 
    {
        struct Node* emp = head;
        head = head->next;
        free(emp);
        employee_count = 0;
    }
}

void save_to_file() 
{
    FILE* file = fopen("Employees_Information.dat", "w");
    if (file == NULL) 
	{
        printf("*Error opening file for writing.*\n");
        return;
    }

    struct Node* emp = head;
    if (emp != NULL) 
    {
        fprintf(file,"\nEmployee Information:\n");
        fprintf(file,"+----------------------+----------------------+----------------------+----------------------+\n");
        fprintf(file,"| Employee Number      | ID                   | Name                 | Salary               |\n");
        fprintf(file,"+----------------------+----------------------+----------------------+----------------------+\n");

        while (emp != NULL)
        {
            fprintf(file,"| %-20d | %-20lld | %-20s | $%.2f \n", emp->data.order_number, emp->data.id, emp->data.name, emp->data.salary);
            emp = emp->next;
        }

        fprintf(file,"+----------------------+----------------------+----------------------+----------------------+\n");
    }
    else 
    {
        fprintf(file,"\n*You haven't entered any Employee Information*\n");
    }
    
    if( Empty_or_Not())
	{
	}
	else
	{
		printf("*Employee Information have been saved to file NAME Employees_Information.dat*");
    }
    
    fclose(file);
}

int main() 
{
    Menu();

    int selection ;
    long long int emp_id;
    char emp_name[25];
    float emp_salary;
    int list_created = 0; 

    do
    {
        insert_line();
        selection  = get_Valid_Number("\n** Enter your selection :  ");

        switch (selection ) 
        {
        	case 1:
                if (Empty_or_Not())
                {
                	printf("\n*A new empty list has been created.*\n");
                } 
                else 
                {
	                char selection ;
	                printf("\n*A list already exists. Do you want to insert over the old list? (y/n): ");
	                scanf(" %c", &selection );
	                while (getchar() != '\n');
	                
	                if (selection  == 'y' || selection  == 'Y') 
	                {
		                free_list();
		                printf("\n*The old list has been deleted. A new empty list has been created.*\n");
	                } 
	                else 
	                {
	               		printf("\n*The old list has not been deleted.*\n");
	                }
	            }
	            list_created = 1;
                break;
                
			case 2:
			    if (!list_created) 
			    {
			        printf("\n*Please create an empty linked list first.(Option 1)\n");
			    } 
			    else 
			    {
			    	if (employee_count >= 5) 
                    {
                    	printf("\n*The Employee list is full. Cannot add more Employees.*\n");
                    }
                    else
                    {
                    	printf("\n*Suggest: Employee ID and Employee Salary should be less than 20 number.*\n ");
				        printf("\n    *Employee No.%d Information:\n\n", employee_count + 1);
				        
				        emp_id = get_Valid_Number("      Employee ID: ");
				        while ((getchar()) != '\n');
                        get_valid_name("      Employee Name: ", emp_name);
				        emp_salary = get_Valid_Number("      Employee Salary:");
				      
				        
				        if (is_th_employee(0)) 
				        {
				            insert_at_beginning(emp_id, emp_name, emp_salary);
				        } 
				        else if (is_th_employee(1)) 
				        {
				            printf("\n    Where do you want to insert the new employee?\n");
				            printf("     [1]. At the beginning of the list\n");
				            printf("     [2]. At the end of the list\n");
				            int insert_selection  = get_Valid_Number("     Enter your selection :  ");
				        
				            switch (insert_selection ) 
				            {
				                case 1:
				                    insert_at_beginning(emp_id, emp_name, emp_salary);
				                    break;
				                case 2:
				                    insert_at_end(emp_id, emp_name, emp_salary);
				                    break;
				                default:
				                    printf("\n*Invalid selection . The new employee will be inserted at the end of the list.*\n");
				                    insert_at_end(emp_id, emp_name, emp_salary);
				            }
				        }
				        else if(is_th_employee(2))
				        {
				            printf("\n    Where do you want to insert the new employee?\n");
				            printf("     [1]. At the beginning of the list\n");
				            printf("     [2]. In the middle of the list\n");
				            printf("     [3]. At the end of the list\n");
				            int insert_selection  = get_Valid_Number("     Enter your selection :  ");
				        
				            switch (insert_selection ) 
				            {
				                case 1:
				                    insert_at_beginning(emp_id, emp_name, emp_salary);
				                    break;
				                case 2:
				                    insert_after_first_emp(emp_id, emp_name, emp_salary);
				                    break;
				                case 3:
				                    insert_at_end(emp_id, emp_name, emp_salary);
				                    break;
				                default:
				                    printf("\n*Invalid selection . The new employee will be inserted at the end of the list.*\n");
				                    insert_at_end(emp_id, emp_name, emp_salary);
				            }
				        }
				        else if (is_th_employee(3)) 
				        {
				            printf("\n    Where do you want to insert the new employee?\n");
				            printf("     [1]. At the beginning of the list\n");
				            printf("     [2]. Between the 1st and 2nd employee\n");
				            printf("     [3]. Between the 2nd and 3rd employee\n");
				            printf("     [4]. At the end of the list\n");
				            int insert_selection  = get_Valid_Number(" Enter your selection :  ");
				        
				            switch (insert_selection ) 
				            {
				                case 1:
				                    insert_at_beginning(emp_id, emp_name, emp_salary);
				                    break;
				                case 2:
				                    insert_after_first_emp(emp_id, emp_name, emp_salary);
				                    break;
				                case 3:
				                    insert_after_second_emp(emp_id, emp_name, emp_salary);
				                    break;
				                case 4:
				                    insert_at_end(emp_id, emp_name, emp_salary);
				                    break;
				                default:
				                    printf("\n*Invalid selection . The new employee will be inserted at the end of the list.*\n");
				                    insert_at_end(emp_id, emp_name, emp_salary);
				            }
				        }
				        else if (is_th_employee(4)) 
				        {
				            printf("\n    Where do you want to insert the new employee?\n");
				            printf("     [1]. At the beginning of the list\n");
				            printf("     [2]. Between the 1st and 2nd employee\n");
				            printf("     [3]. Between the 2nd and 3rd employee\n");
				            printf("     [4]. Between the 3rd and 4th employee\n");
				            printf("     [5]. At the end of the list\n");
				            int insert_selection  = get_Valid_Number("     Enter your selection :  ");
				        
				            switch (insert_selection ) 
				            {
				                case 1:
				                    insert_at_beginning(emp_id, emp_name, emp_salary);
				                    break;
				                case 2:
				                    insert_after_first_emp(emp_id, emp_name, emp_salary);
				                    break;
				                case 3:
				                    insert_after_second_emp(emp_id, emp_name, emp_salary);
				                    break;
				                case 4:
				                    insert_after_third_emp(emp_id, emp_name, emp_salary);
				                    break;
				                case 5:
				                    insert_at_end(emp_id, emp_name, emp_salary);
				                    break;
				                default:
				                    printf("\n*Invalid selection . The new employee will be inserted at the end of the list.*\n");
				                    insert_at_end(emp_id, emp_name, emp_salary);
				            }
				        }
				    }
				}
			    break;
			    
			case 3:
            	if (!list_created)
            	{
            		printf("\n*There is no linked list at all.* \n");
            		printf("*Please create linked list first.(Option 1)\n");
				}
                else if (Empty_or_Not()) 
                {
                    printf("\n*The linked list is empty.*\n");
                } 
                else 
                {
                    printf("\n*The linked list is not empty.*\n");
                    printf("*There are: %d Employee in the list.*\n", employee_count);
                }
                break;
                
            case 4:
            	if(!list_created)
            	{
            		printf("\n*There is no linked list at all.*\n");
            		printf("*Please create linked list first.(Option 1)\n");
				}
				else
				{
					traverse_employees();
			    }
                break;
                
            case 5:
                printf("\n*Good bye! See you again.*\n");
                break;
                
            default:
                printf("\n*Invalid selection . Please try suggest number input.*\n");
        }
        
    } while (selection  != 5);
    
    save_to_file();
   
    while (head != NULL) 
    {
        struct Node* emp = head;
        head = head->next;
        free(emp);
    }
    return 0;
}


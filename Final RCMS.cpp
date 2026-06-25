/*=================================================
RCMS 
=================================================*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARS 100

struct Car
{
int id;
char name[50];
float price;
int available;
};

struct Car cars[MAX_CARS];

int carCount=0;

char currentCustomer[50];

int getInt()
{
int value;


while(scanf("%d",&value)!=1)
{
    printf("Invalid Input. Enter Number Only: ");

    while(getchar()!='\n');
}

return value;


}

float getFloat()
{
float value;


while(scanf("%f",&value)!=1)
{
    printf("Invalid Input. Enter Number Only: ");

    while(getchar()!='\n');
}

return value;


}

/*================ FILE FUNCTIONS ================*/

void saveCars()
{
FILE *fp=fopen("cars.txt","w");


if(fp==NULL)
{
    printf("File Error\n");
    return;
}

for(int i=0;i<carCount;i++)
{
    fprintf(fp,"%d,%s,%.0f,%d\n",
    cars[i].id,
    cars[i].name,
    cars[i].price,
    cars[i].available);
}

fclose(fp);


}

void loadCars()
{
FILE *fp=fopen("cars.txt","r");


if(fp==NULL)
{
    carCount=15;

    cars[0]=(struct Car){1,"Suzuki Alto",4500,1};
    cars[1]=(struct Car){2,"Suzuki Cultus",5000,1};
    cars[2]=(struct Car){3,"Suzuki WagonR",5500,1};
    cars[3]=(struct Car){4,"Suzuki Swift",6500,1};
    cars[4]=(struct Car){5,"Toyota Corolla",8000,1};
    cars[5]=(struct Car){6,"Toyota Yaris",8500,1};
    cars[6]=(struct Car){7,"Honda City",9000,1};
    cars[7]=(struct Car){8,"Honda Civic",12000,1};
    cars[8]=(struct Car){9,"Kia Sportage",15000,1};
    cars[9]=(struct Car){10,"Hyundai Tucson",15000,1};
    cars[10]=(struct Car){11,"MG HS",16000,1};
    cars[11]=(struct Car){12,"Haval H6",17000,1};
    cars[12]=(struct Car){13,"Toyota Revo",18000,1};
    cars[13]=(struct Car){14,"Toyota Prado",25000,1};
    cars[14]=(struct Car){15,"Mercedes C Class",40000,1};

    saveCars();
    return;
}

carCount=0;

while(fscanf(fp,"%d,%49[^,],%f,%d\n",
&cars[carCount].id,
cars[carCount].name,
&cars[carCount].price,
&cars[carCount].available)==4)
{
    carCount++;
}

fclose(fp);


}

/*================ VIEW CARS ================*/

void viewCars()
{
printf("\n==============================================\n");
printf("ID\tNAME\t\tPRICE\tSTATUS\n");
printf("==============================================\n");


for(int i=0;i<carCount;i++)
{
    printf("%d\t%s\tRs%.0f\t",
    cars[i].id,
    cars[i].name,
    cars[i].price);

    if(cars[i].available==1)
        printf("Available\n");
    else
        printf("Rented\n");
}


}

/*================ VIEW CARS WITH PRICE ================*/

void viewCarsWithPrice()
{
printf("\n==============================================\n");
printf("ID\tNAME\t\tPRICE/DAY\n");
printf("==============================================\n");


for(int i=0;i<carCount;i++)
{
    printf("%d\t%s\tRs%.0f\n",
    cars[i].id,
    cars[i].name,
    cars[i].price);
}


}
/*================ SEARCH CAR ================*/

void searchCar()
{
char search[50];
int found=0;

printf("Enter Car Name: ");
scanf(" %[^\n]",search);

for(int i=0;i<carCount;i++)
{
    if(strstr(cars[i].name,search))
    {
        printf("\nCar Found\n");
        printf("ID: %d\n",cars[i].id);
        printf("Name: %s\n",cars[i].name);
        printf("Price: Rs%.0f\n",cars[i].price);

        if(cars[i].available)
            printf("Status: Available\n");
        else
            printf("Status: Rented\n");

        found=1;
    }
}

if(found==0)
{
    printf("Car Not Found\n");
}


}

/*================ ADD CAR ================*/

void addCar()
{
if(carCount>=MAX_CARS)
{
printf("Storage Full\n");
return;
}

printf("Enter Car ID: ");
cars[carCount].id=getInt();

printf("Enter Car Name: ");
scanf(" %[^\n]",cars[carCount].name);

printf("Enter Price Per Day: ");
cars[carCount].price=getFloat();

cars[carCount].available=1;

carCount++;

saveCars();

printf("Car Added Successfully\n");


}

/*================ DELETE CAR ================*/

void deleteCar()
{
int id;
int found=-1;


printf("Enter Car ID: ");
id=getInt();

for(int i=0;i<carCount;i++)
{
    if(cars[i].id==id)
    {
        found=i;
        break;
    }
}

if(found==-1)
{
    printf("Car Not Found\n");
    return;
}

for(int i=found;i<carCount-1;i++)
{
    cars[i]=cars[i+1];
}

carCount--;

saveCars();

printf("Car Deleted Successfully\n");


}

/*================ UPDATE CAR ================*/

void updateCar()
{
int id;

printf("Enter Car ID: ");
id=getInt();

for(int i=0;i<carCount;i++)
{
    if(cars[i].id==id)
    {
        printf("New Car Name: ");
        scanf(" %[^\n]",cars[i].name);

        printf("New Price: ");
        cars[i].price=getFloat();

        saveCars();

        printf("Car Updated Successfully\n");

        return;
    }
}

printf("Car Not Found\n");

}

/*================ SELECT AVAILABLE CAR ================*/

int selectAvailableCar()
{
int id;

printf("\n===== AVAILABLE CARS =====\n");

for(int i=0;i<carCount;i++)
{
    if(cars[i].available==1)
    {
        printf("%d - %s - Rs%.0f\n",
        cars[i].id,
        cars[i].name,
        cars[i].price);
    }
}

printf("\nSelect Car ID: ");
id=getInt();

return id;


}

/*================ CUSTOMER SIGN UP ================*/

void customerSignup()
{
char name[50];
char cnic[20];
char email[50];
char username[30];
char password[30];


FILE *fp=fopen("customers.txt","a");

if(fp==NULL)
{
    printf("File Error\n");
    return;
}

printf("Enter Name: ");
scanf(" %[^\n]",name);

printf("Enter CNIC: ");
scanf("%s",cnic);

printf("Enter Email: ");
scanf("%s",email);

printf("Enter Username: ");
scanf("%s",username);

printf("Enter Password: ");
scanf("%s",password);

fprintf(fp,"%s,%s,%s,%s,%s\n",
name,
cnic,
email,
username,
password);

fclose(fp);

printf("Signup Successful\n");


}

/*================ CUSTOMER LOGIN =================

Requirement:
? Login (Name, Password)

===============================================*/

int customerLogin()
{
char loginName[50];
char loginPassword[30];


char name[50];
char cnic[20];
char email[50];
char username[30];
char password[30];

FILE *fp=fopen("customers.txt","r");

if(fp==NULL)
{
    printf("No Customer Record Found\n");
    return 0;
}

printf("Enter Name: ");
scanf(" %[^\n]",loginName);

printf("Enter Password: ");
scanf("%s",loginPassword);

while(fscanf(fp,"%49[^,],%19[^,],%49[^,],%29[^,],%29[^\n]\n",
name,
cnic,
email,
username,
password)==5)
{
    if(strcmp(loginName,name)==0 &&
       strcmp(loginPassword,password)==0)
    {
        strcpy(currentCustomer,name);

        fclose(fp);

        printf("Login Successful\n");

        return 1;
    }
}

fclose(fp);

printf("Invalid Login\n");

return 0;


}

/*================ PRICE CALCULATION ================*/

float calculatePrice(int carId,int days)
{
for(int i=0;i<carCount;i++)
{
if(cars[i].id==carId)
{
return cars[i].price*days;
}
}


return 0;


}

void payment(float amount)
{
    float paid;

    printf("Total Bill: Rs%.0f\n",amount);

    printf("Enter Payment: ");
    paid=getFloat();

    if(paid>=amount)
    {
        printf("Payment Successful\n");
    }
    else
    {
        printf("Insufficient Payment\n");
    }
}
/*================ SEND REQUEST =================

? Select
? Select Available Car
? Rent Car
? Price
? Time
? Payment
? Send Request

requests.txt

===============================================*/

void sendRequest()
{
int carId;
int days;
float totalBill;


FILE *fp=fopen("requests.txt","a");

if(fp==NULL)
{
    printf("File Error\n");
    return;
}

carId=selectAvailableCar();

printf("Enter Time (Days): ");
days=getInt();
if(days<=0)
{
    printf("Invalid Days\n");
    fclose(fp);
    return;
}

totalBill=calculatePrice(carId,days);
if(totalBill<=0)
{
    printf("Invalid Car Selection\n");
    fclose(fp);
    return;
}

printf("Price: Rs%.0f\n",totalBill);

payment(totalBill);

for(int i=0;i<carCount;i++)
{
    if(cars[i].id==carId)
    {
        fprintf(fp,"%s,%d,%s,%d,%.0f,Pending\n",
        currentCustomer,
        cars[i].id,
        cars[i].name,
        days,
        totalBill);

        fclose(fp);

        printf("Request Sent Successfully\n");

        return;
    }
}

fclose(fp);

printf("Car Not Found\n");


}

/*================ RENT CAR =================

Requirement:
? Rent Car

Customer directly request bhejega.

===============================================*/

void rentCar()
{
sendRequest();
}

/*================ CHECK REQUEST STATUS =================*/

void checkRequestStatus()
{
char customer[50];
int id;
int days;


char carName[50];
char status[20];

float amount;

int found=0;

FILE *fp=fopen("requests.txt","r");

if(fp==NULL)
{
    printf("No Request Found\n");
    return;
}

printf("\n===== REQUEST STATUS =====\n");

while(fscanf(fp,"%49[^,],%d,%49[^,],%d,%f,%19[^\n]\n",
customer,
&id,
carName,
&days,
&amount,
status)==6)
{
    if(strcmp(customer,currentCustomer)==0)
    {
        printf("\nCustomer : %s\n",customer);
        printf("Car      : %s\n",carName);
        printf("Days     : %d\n",days);
        printf("Amount   : %.0f\n",amount);
        printf("Status   : %s\n",status);

        found=1;
    }
}

fclose(fp);

if(found==0)
{
    printf("No Request Found\n");
}


}
/*================ APPROVE REQUEST =================

? Employee
? Approve Request (Payment Done)

===============================================*/

void approveRequest()
{
FILE *fp=fopen("requests.txt","r");
FILE *temp=fopen("temp.txt","w");


char customer[50];
char carName[50];
char status[20];

int id;
int days;

float amount;

int approveId;
int found=0;

if(fp==NULL)
{
    printf("No Requests Found\n");
    return;
}

printf("\n===== ALL REQUESTS =====\n");

while(fscanf(fp,"%49[^,],%d,%49[^,],%d,%f,%19[^\n]\n",
customer,
&id,
carName,
&days,
&amount,
status)==6)
{
    printf("\nCustomer : %s\n",customer);
    printf("Car ID   : %d\n",id);
    printf("Car Name : %s\n",carName);
    printf("Days     : %d\n",days);
    printf("Amount   : %.0f\n",amount);
    printf("Status   : %s\n",status);
}

rewind(fp);

printf("\nEnter Car ID To Approve: ");
approveId=getInt();

while(fscanf(fp,"%49[^,],%d,%49[^,],%d,%f,%19[^\n]\n",
customer,
&id,
carName,
&days,
&amount,
status)==6)
{
    if(id==approveId)
    {
    	found=1;

        strcpy(status,"Approved");

        for(int i=0;i<carCount;i++)
        {
            if(cars[i].id==id)
            {
                cars[i].available=0;
                break;
            }
        }
    }

    fprintf(temp,"%s,%d,%s,%d,%.0f,%s\n",
    customer,
    id,
    carName,
    days,
    amount,
    status);
}

fclose(fp);
fclose(temp);

remove("requests.txt");
rename("temp.txt","requests.txt");

saveCars();

if(found)
    printf("Request Approved Successfully\n");
else
    printf("Request Not Found\n");


}

/*================ RETURN CAR =================*/

void returnCar()
{
int id;

printf("Enter Car ID To Return: ");
id=getInt();

for(int i=0;i<carCount;i++)
{
    if(cars[i].id==id)
    {
        cars[i].available=1;

        saveCars();

        printf("Car Returned Successfully\n");

        return;
    }
}

printf("Car Not Found\n");


}

/*================ FINE CALCULATION =================

? Late Fine
? Damage Fine

fines.txt

===============================================*/

void fineCalculation()
{
    char customer[50];

    int lateDays;
    int lateFine;
    int damageFine;

    FILE *fp=fopen("fines.txt","a");

    if(fp==NULL)
    {
        printf("File Error\n");
        return;
    }

    printf("Customer Name: ");
    scanf(" %[^\n]",customer);

    printf("Late Days: ");
    lateDays=getInt();

    printf("Damage Fine: ");
    damageFine=getInt();

    if(lateDays < 0)
    {
        printf("Invalid Late Days\n");
        fclose(fp);
        return;
    }

    if(damageFine < 0)
    {
        printf("Invalid Damage Fine\n");
        fclose(fp);
        return;
    }

    lateFine=lateDays*2000;

    fprintf(fp,"%s,%d,%d\n",
    customer,
    lateFine,
    damageFine);

    fclose(fp);

    printf("Fine Saved Successfully\n");
}

/*================ VIEW FINE DETAILS =================

? View Fine Details
? Late Fine
? Damage Fine

===============================================*/

void viewFineDetails()
{
FILE *fp=fopen("fines.txt","r");


char customer[50];

int lateFine;
int damageFine;

int found=0;

if(fp==NULL)
{
    printf("No Fine Record Found\n");
    return;
}

while(fscanf(fp,"%49[^,],%d,%d\n",
customer,
&lateFine,
&damageFine)==3)
{
    if(strcmp(customer,currentCustomer)==0)
    {
        printf("\n===== FINE DETAILS =====\n");

        printf("Late Fine   : %d\n",
        lateFine);

        printf("Damage Fine : %d\n",
        damageFine);

        printf("Total Fine  : %d\n",
        lateFine+damageFine);

        found=1;
    }
}

fclose(fp);

if(found==0)
{
    printf("No Fine Record Found\n");
}


}

/*================ FINE STATUS =================

? Fine Status
? Late Fine
? Damage Fine

===============================================*/

void fineStatus()
{
FILE *fp=fopen("fines.txt","r");


char customer[50];

int lateFine;
int damageFine;

int found=0;

if(fp==NULL)
{
    printf("No Fine Record Found\n");
    return;
}

while(fscanf(fp,"%49[^,],%d,%d\n",
customer,
&lateFine,
&damageFine)==3)
{
    if(strcmp(customer,currentCustomer)==0)
    {
        printf("\n===== FINE STATUS =====\n");

        printf("Late Fine   : %d\n",
        lateFine);

        printf("Damage Fine : %d\n",
        damageFine);

        if(lateFine+damageFine==0)
            printf("Status : Cleared\n");
        else
            printf("Status : Pending\n");

        found=1;
    }
}

fclose(fp);

if(found==0)
{
    printf("No Fine Record Found\n");
}


}

/*================ FINE CLEAR =================

? Fine Clear / Approve

===============================================*/

void fineClear()
{
FILE *fp=fopen("fines.txt","w");


if(fp==NULL)
{
    printf("File Error\n");
    return;
}

fclose(fp);

printf("All Fines Cleared Successfully\n");


}
/*================ ADMIN LOGIN =================*/

int adminLogin()
{
char username[30];
char password[30];


printf("Admin Username: ");
scanf("%s",username);

printf("Admin Password: ");
scanf("%s",password);

if(strcmp(username,"admin")==0 &&
   strcmp(password,"1234")==0)
{
    return 1;
}

return 0;


}

/*================ EMPLOYEE LOGIN =================*/

int employeeLogin()
{
char username[30];
char password[30];


printf("Employee Username: ");
scanf("%s",username);

printf("Employee Password: ");
scanf("%s",password);

if(strcmp(username,"employee")==0 &&
   strcmp(password,"1234")==0)
{
    return 1;
}

return 0;


}

/*================ ADMIN MENU =================*/

void adminMenu()
{
int choice;


do
{
    printf("\n===== ADMIN MENU =====\n");

    printf("1. Add Car\n");
    printf("2. Delete Car\n");
    printf("3. View Cars\n");
    printf("4. Search Car\n");
    printf("5. Edit / Update Car\n");
    printf("6. Logout\n");

    printf("Choice: ");
choice=getInt();
    switch(choice)
    {
        case 1:
            addCar();
            break;

        case 2:
            deleteCar();
            break;

        case 3:
            viewCars();
            break;

        case 4:
            searchCar();
            break;

        case 5:
            updateCar();
            break;

        case 6:
            printf("Admin Logout\n");
            break;

        default:
            printf("Invalid Choice\n");
    }

}
while(choice!=6);


}

/*================ EMPLOYEE MENU =================*/

void employeeMenu()
{
int choice;


do
{
    printf("\n===== EMPLOYEE MENU =====\n");

    printf("1. Add Car\n");
    printf("2. Delete Car\n");
    printf("3. View Cars\n");
    printf("4. Search Car\n");
    printf("5. Edit Car\n");
    printf("6. Approve Request\n");
    printf("7. Fine Calculation\n");
    printf("8. Fine Clear / Approve\n");
    printf("9. Logout\n");

   printf("Choice: ");
choice=getInt();
    switch(choice)
    {
        case 1:
            addCar();
            break;

        case 2:
            deleteCar();
            break;

        case 3:
            viewCars();
            break;

        case 4:
            searchCar();
            break;

        case 5:
            updateCar();
            break;

        case 6:
            approveRequest();
            break;

        case 7:
            fineCalculation();
            break;

        case 8:
            fineClear();
            break;

        case 9:
            printf("Employee Logout\n");
            break;

        default:
            printf("Invalid Choice\n");
    }

}
while(choice!=9);


}

/*================ CUSTOMER MENU =================*/

void customerMenu()
{
int choice;

do
{
    printf("\n===== CUSTOMER MENU =====\n");

    printf("1. View Cars\n");
    printf("2. View Cars With Price\n");
    printf("3. Rent Car\n");
    printf("4. Check Request Status\n");
    printf("5. View Fine Details\n");
    printf("6. Fine Status\n");
    printf("7. Return Car\n");
    printf("8. Logout\n");

    printf("Choice: ");
choice=getInt();
    switch(choice)
    {
        case 1:
            viewCars();
            break;

        case 2:
            viewCarsWithPrice();
            break;

        case 3:
            rentCar();
            break;

        case 4:
            checkRequestStatus();
            break;

        case 5:
            viewFineDetails();
            break;

        case 6:
            fineStatus();
            break;

        case 7:
            returnCar();
            break;

        case 8:
            printf("Customer Logout\n");
            break;

        default:
            printf("Invalid Choice\n");
    }

}
while(choice!=8);


}
/*================ MAIN FUNCTION =================*/

int main()
{
    int choice;

    loadCars();

    while(1)
    {
        printf("\n====================================\n");
        printf(" CAR RENTAL MANAGEMENT SYSTEM\n");
        printf("====================================\n");

        printf("1. Admin Login\n");
        printf("2. Employee Login\n");
        printf("3. Customer Sign Up\n");
        printf("4. Customer Login\n");
        printf("5. Exit\n");

        printf("Enter Choice: ");
        choice=getInt();

        switch(choice)
        {
            case 1:

                if(adminLogin())
                {
                    printf("Admin Login Successful\n");
                    adminMenu();
                }
                else
                {
                    printf("Invalid Admin Login\n");
                }

                break;

            case 2:

                if(employeeLogin())
                {
                    printf("Employee Login Successful\n");
                    employeeMenu();
                }
                else
                {
                    printf("Invalid Employee Login\n");
                }

                break;

            case 3:

                customerSignup();

                break;

            case 4:

                if(customerLogin())
                {
                    customerMenu();
                }

                break;

            case 5:

                printf("\nThank You For Using RCMS\n");

                return 0;

            default:

                printf("Invalid Choice\n");
        }
    }

    return 0;
}
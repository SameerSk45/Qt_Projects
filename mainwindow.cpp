#include "mainwindow.h"         // Includes our MainWindow class declaration from mainwindow.h
#include "ui_mainwindow.h" // Includes the UI code generated from mainwindow.ui to access the calculator widgets(display,buttons) using ui.

MainWindow::MainWindow(QWidget *parent)     // Defines the MainWindow constructor and receives the parent widget
    : QMainWindow(parent)       // Calls the QMainWindow constructor with the given parent
    , ui(new Ui::MainWindow)        // Creates a new UI object to access the widgets designed in Qt Designer
{
    ui->setupUi(this);      // Sets up and displays all the UI elements designed in Qt Designer

    connect(ui->btn1, &QPushButton::clicked,      // Connects the btn1 clicked signal to numberClicked() to handle the button click
            this, &MainWindow::numberClicked);

    connect(ui->btn2, &QPushButton::clicked,    // Connects the btn2 clicked signal to the numberClicked() function
            this, &MainWindow::numberClicked);

    connect(ui->btn3, &QPushButton::clicked,    // Connects the btn3 clicked signal to the numberClicked() function
            this, &MainWindow::numberClicked);

    connect(ui->btn4, &QPushButton::clicked,
            this, &MainWindow::numberClicked);  // Connects the btn4 clicked signal to the numberClicked() function

    connect(ui->btn5, &QPushButton::clicked,
            this, &MainWindow::numberClicked);  // Connects the btn5 clicked signal to the numberClicked() function

    connect(ui->btn6, &QPushButton::clicked,
            this, &MainWindow::numberClicked);  // Connects the btn6 clicked signal to the numberClicked() function

    connect(ui->btn7, &QPushButton::clicked,
            this, &MainWindow::numberClicked);  // Connects the btn7 clicked signal to the numberClicked() function

    connect(ui->btn8, &QPushButton::clicked,
            this, &MainWindow::numberClicked);  // Connects the btn8 clicked signal to the numberClicked() function

    connect(ui->btn9, &QPushButton::clicked,
            this, &MainWindow::numberClicked);  // Connects the btn9 clicked signal to the numberClicked() function

    connect(ui->btn0, &QPushButton::clicked,
            this, &MainWindow::numberClicked);  // Connects the btn0 clicked signal to the numberClicked() function

    connect(ui->btnPlus, &QPushButton::clicked,
            this, &MainWindow::plusClicked);        // Connects the btnPlus clicked signal to the plusClicked() function

    connect(ui->btnEqual, &QPushButton::clicked,
            this, &MainWindow::equalClicked);       // Connects the btnEqual clicked signal to the equalClicked() function

    connect(ui->btnMinus, &QPushButton::clicked,
            this, &MainWindow::minusClicked);       // Connects the btnMinus clicked signal to the minusClicked() function

    connect(ui->btnMultiply, &QPushButton::clicked,
            this, &MainWindow::multiplyClicked);    // Connects the btnMultiply clicked signal to the multiplyClicked() function

    connect(ui->btnDivide, &QPushButton::clicked,
            this, &MainWindow::divideClicked);      // Connects the btnDivide clicked signal to the divideClicked() function

    connect(ui->btnPercent, &QPushButton::clicked,
            this, &MainWindow::percentClicked);       // Connects the btnPercent clicked signal to the percentClicked() function

    connect(ui->btnSign, &QPushButton::clicked,
            this, &MainWindow::signClicked);        // Connects the btnSign clicked signal to the signClicked() function

    connect(ui->btnBackspace, &QPushButton::clicked,
            this, &MainWindow::backspaceClicked);       // Connects the btnBackspace clicked signal to the backspaceClicked() function

    connect(ui->btnDot, &QPushButton::clicked,
            this, &MainWindow::dotClicked);         // Connects the btnDot clicked signal to the dotClicked() function

    connect(ui->btnAC, &QPushButton::clicked,
            this, &MainWindow::acClicked);      // Connects the btnAC clicked signal to the acClicked() function
}

MainWindow::~MainWindow()       // Defines the destructor of the MainWindow class
{
    delete ui;              // Deletes the UI object and releases the memory allocated for it
}

// Defines the function that handles clicks on all number buttons
void MainWindow::numberClicked()
{
    QPushButton *button = qobject_cast<QPushButton *>(sender());// Gets the button that was clicked and converts it to a QPushButton pointer

    if(button)          // Checks whether a valid button was found
    {
        QString number = button->text();  // Gets the text of the clicked button and stores it in the number variable
        if(calculationDone)              // Checks whether the previous calculation is completed
         {
            ui->display->clear();     // Clears the previous result from the display
            calculationDone = false;    // Marks that a new calculation has started
          }
        if(secondNumberStarted)  // Checks whether the user is starting to enter the second number
        {
            ui->display->clear();    // Clears the first number from the display
            secondNumberStarted = false;    // Indicates that the second number is now being entered
        }
        if(ui->display->text() == "0")  // Checks whether the display currently contains 0
        {
            ui->display->setText(number);   // Replaces 0 with the clicked number
        }
        else
        {
            ui->display->setText(              // If the display is not 0, add the clicked number to the existing number
                ui->display->text() + number
            );
        }
    }
}
 // Defines the function that handles the + button click
void MainWindow::plusClicked()
{
    if(!operation.isEmpty())        // Checks whether an operation is already selected
    {
        return;          // Stops the function if an operation is already selected
    }
    firstNumber = ui->display->text().toDouble();   // Gets the current display value, converts it to double, and stores it as the first number
    operation = "+";        // Stores + as the selected mathematical operation
    secondNumberStarted = true; // Indicates that the calculator is ready to receive the second number
    ui->display->clear();   // Clears the first number from the display to enter the second number
}

/*void MainWindow::equalClicked()
{
    double secondNumber = ui->display->text().toDouble();
    double result = firstNumber + secondNumber;
     double result = firstNumber - secondNumber;
    ui->display->setText(QString::number(result));
}*/

// Defines the equalClicked() function to handle the = button click
void MainWindow::equalClicked()
{
     // Gets the displayed value, converts it to double, and stores it as the second number
    double secondNumber = ui->display->text().toDouble();

    double result=0;          // Declares a variable to store the final calculation result
    if(operation.isEmpty())  // Checks whether operation is empty
    {
        return;           // Stops the function if no operation is selected
    }

    if(operation == "+")     // Checks if the selected operation is +
    {
        result = firstNumber + secondNumber;    // Adds the two numbers
    }
    else if(operation == "-")    // Checks if the selected operation is -
    {
        result = firstNumber - secondNumber;     // Subtracts second number from first
    }
    else if(operation == "*")   // Checks if the selected operation is *
    {
        result = firstNumber * secondNumber;    // Multiplies both numbers
    }
    else if(operation == "÷")   // Checks if the selected operation is division
    {
        if(secondNumber == 0)   // Checks if the second number is zero
            {
                ui->display->setText("Error");  // Displays Error
                 calculationDone = true;     // Marks the calculation as completed
                return;                     // Stops the function
            }
        result = firstNumber / secondNumber;    // Divides first number by second number
    }

    ui->display->setText(QString::number(result, 'g', 15)); // Converts the result to text using general format with up to 15 significant digits and displays it
    firstNumber = result;   // Stores the calculated result as the first number for the next calculation
    operation = "";         // Clears the previous operation
    calculationDone = true;   // Indicates that the calculation is completed
}

// Defines the minusClicked() function to handle the - button click
void MainWindow::minusClicked()
{
    if(!operation.isEmpty())    // Checks whether an operation is already selected
    {
        return;      // Stops if an operation is already selected
    }
    firstNumber = ui->display->text().toDouble(); //Converts the displayed number to double and stores it in firstNumber
    operation = "-";         // Stores the subtraction operation
    secondNumberStarted = true;   // Indicates that the next number will be the second number
    ui->display->clear();        // Clears the display to enter the second number
}

void MainWindow::multiplyClicked()
{
    if(!operation.isEmpty())     // Checks whether an operation is already selected
    {
        return;  // Stops if an operation is already selected
    }
    firstNumber = ui->display->text().toDouble();   // Converts the displayed number to double and stores it in firstNumber
    operation = "*";        // Stores the multiplication operation
    secondNumberStarted = true; // Indicates that the next number will be the second number
    ui->display->clear();    // Clears the display to enter the second number
}

void MainWindow::divideClicked()
{
    if(!operation.isEmpty())   // Checks whether an operation is already selected
    {
        return; // Stops if an operation is already selected
    }
    firstNumber = ui->display->text().toDouble();  // Converts the displayed number to double and stores it in firstNumber
    operation = "÷";     // Stores the division operation
    secondNumberStarted = true;  // Indicates that the next number will be the second number
    ui->display->clear();// Clears the display to enter the second number
}

void MainWindow::percentClicked()
{
    double value = ui->display->text().toDouble();  // Converts the displayed value from QString to double and stores it in value
    if(!operation.isEmpty())         // Checks whether an operation is selecte
        {
            value = firstNumber * value / 100;   // Calculates the percentage based on the first number
        }
        else
        {
            value = value / 100;    // Calculates the percentage of the current value
        }
   // value = value / 100;
    ui->display->setText(QString::number(value));   // Converts value to QString and displays it on the calculator
}

void MainWindow::signClicked()
{
    if(ui->display->text().isEmpty())   // Checks whether the display is empty
    {
        return;  // Stops the function if the display is empty
    }
    double value = ui->display->text().toDouble();   // Converts the displayed text to double and stores it in value
    value = -value; // Changes the sign of the value from positive to negative or negative to positive
    ui->display->setText(QString::number(value)); // Converts the value to QString and displays it
    secondNumberStarted = false;     // Indicates that the current number is being modified, not starting a new number
}

void MainWindow::backspaceClicked()
{
    QString text = ui->display->text();// Gets the current display text and stores it in text

    if(!text.isEmpty())  // Checks whether the text is not empty
    {
        text.chop(1);    // Removes the last character from the text
        ui->display->setText(text);  // Updates the display with the modified text
    }
}

void MainWindow::dotClicked()
{
    if(ui->display->text().isEmpty())    // Checks whether the display is empty
    {
        ui->display->setText("0.");  // Starts the decimal number with 0.
    }
    // Checks whether the display does not already contain a decimal point
    else if(!ui->display->text().contains("."))
    {
        ui->display->setText(
            ui->display->text() + "."        // Adds a decimal point to the current number
        );
    }
}

void MainWindow::acClicked()
{
    ui->display->setText("0");    // Resets the display to 0
    firstNumber = 0;                 // Resets the first number
    operation = "";                 // Clears the selected operatio
    secondNumberStarted = false;    // Resets the second number status
    calculationDone = false;        // Resets the calculation status
}

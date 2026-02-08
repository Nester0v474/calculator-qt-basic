#pragma once 

#include "calculator.h" 
#include <QMainWindow> 

QT_BEGIN_NAMESPACE 
namespace Ui { 
class MainWindow; 
} 
QT_END_NAMESPACE 

enum class Operation { 
    NO_OPERATION, 
    MULTIPLICATION, 
    DIVISION, 
    SUBTRACTION, 
    ADDITION, 
    POWER, 
};

class MainWindow : public QMainWindow { 
    Q_OBJECT 

public: 
    MainWindow(QWidget* parent = nullptr); 
    ~MainWindow(); 

private slots: 
    void on_pb_ADDITION_clicked(); 
    void on_pb_Change_Sign_clicked(); 
    void on_pb_1_clicked(); 
    void on_pb_Backspace_clicked(); 
    void on_pb_2_clicked(); 
    void on_pb_3_clicked(); 
    void on_pb_4_clicked(); 
    void on_pb_5_clicked(); 
    void on_pb_6_clicked(); 
    void on_pb_7_clicked(); 
    void on_pb_8_clicked(); 
    void on_pb_9_clicked(); 
    void on_pb_0_clicked(); 
    void on_pb_Dot_clicked(); 
    void on_pb_Clear_clicked(); 
    void on_pb_Calculate_clicked(); 
    void on_pb_SUBTRACTION_clicked(); 
    void on_pb_MULTIPLICATION_clicked(); 
    void on_pb_DIVISION_clicked(); 
    void on_pb_POWER_clicked(); 
    void on_pb_MC_clicked(); 
    void on_pb_MR_clicked(); 
    void on_pb_MS_clicked(); 
    void on_pb_Number_clicked(const QString &number); 

private: 
    Ui::MainWindow* ui; 

    void UpdateResult(); 
    void UpdateFormula(); 
    QString GetOperation(); 
    void CalculateResult(); 

    Operation current_operation_ = Operation::NO_OPERATION; 
    QString input_number_ = ""; 
    Calculator calculator_; 
    Number active_number_ = 0; 
    Number memory_cell_ = 0; 
    bool memory_saved_ = false; 
}; 
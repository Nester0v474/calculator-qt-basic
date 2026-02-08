#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QDebug>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    ui->l_result->setText("0");
    ui->l_memory->setText("");
    ui->l_formula->setText("");
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::on_pb_Change_Sign_clicked() {
    if (input_number_.startsWith('-')) {
        input_number_ = input_number_.mid(1);
    } else {
        input_number_ = "-" + input_number_;
    }
    active_number_ = input_number_.toDouble();
    UpdateResult();
}

void MainWindow::on_pb_Number_clicked(const QString &number) {
    input_number_ += number;
    active_number_ = input_number_.toDouble();
    UpdateResult();
}

void MainWindow::on_pb_0_clicked() { on_pb_Number_clicked("0"); }
void MainWindow::on_pb_1_clicked() { on_pb_Number_clicked("1"); }
void MainWindow::on_pb_2_clicked() { on_pb_Number_clicked("2"); }
void MainWindow::on_pb_3_clicked() { on_pb_Number_clicked("3"); }
void MainWindow::on_pb_4_clicked() { on_pb_Number_clicked("4"); }
void MainWindow::on_pb_5_clicked() { on_pb_Number_clicked("5"); }
void MainWindow::on_pb_6_clicked() { on_pb_Number_clicked("6"); }
void MainWindow::on_pb_7_clicked() { on_pb_Number_clicked("7"); }
void MainWindow::on_pb_8_clicked() { on_pb_Number_clicked("8"); }
void MainWindow::on_pb_9_clicked() { on_pb_Number_clicked("9"); }

void MainWindow::on_pb_Backspace_clicked() {
    input_number_.chop(1);
    UpdateResult();
}

void MainWindow::on_pb_Dot_clicked() {
   
    if (!input_number_.contains(".")) {
        input_number_ += ".";
    }
    active_number_ = input_number_.toDouble();
    UpdateResult();
}

void MainWindow::on_pb_Clear_clicked() {
    input_number_ = "";
    ui->l_result->setText("0");
    ui->l_formula->setText("");
    active_number_ = 0;
    calculator_.Set(active_number_);
    current_operation_ = Operation::NO_OPERATION;
}

void MainWindow::on_pb_Calculate_clicked() {
    if (current_operation_ == Operation::NO_OPERATION) {
        ui->l_formula->setText((QString::number(active_number_) + " ="));
        input_number_ = "";
        return;
    }

    auto operand_a = QString::number(calculator_.GetNumber());
    auto qt_operation = GetOperation();

    auto operand_b = QString::number(active_number_);
    QString text = operand_a + " " + qt_operation + " " + operand_b + " =";

    CalculateResult();
    active_number_ = calculator_.GetNumber();
    ui->l_result->setText(QString::number(active_number_));
    ui->l_formula->setText(text);
    input_number_ = "";
    current_operation_ = Operation::NO_OPERATION;
}

void MainWindow::on_pb_SUBTRACTION_clicked() {
    if (current_operation_ == Operation::NO_OPERATION) {
        calculator_.Set(active_number_);
        input_number_ = "";
        UpdateFormula();
    }
    current_operation_ = Operation::SUBTRACTION;
    UpdateFormula();
    input_number_ = "";
}

void MainWindow::on_pb_MULTIPLICATION_clicked() {
    if (current_operation_ == Operation::NO_OPERATION) {
        calculator_.Set(active_number_);
        input_number_ = "";
        UpdateFormula();
    }
    current_operation_ = Operation::MULTIPLICATION;
    UpdateFormula();
    input_number_ = "";
}

void MainWindow::on_pb_DIVISION_clicked() {
    if (current_operation_ == Operation::NO_OPERATION) {
        calculator_.Set(active_number_);
        input_number_ = "";
        UpdateFormula();
    }
    current_operation_ = Operation::DIVISION;
    UpdateFormula();
    input_number_ = "";
}

void MainWindow::on_pb_POWER_clicked() {
    if (current_operation_ == Operation::NO_OPERATION) {
        calculator_.Set(active_number_);
        input_number_ = "";
        UpdateFormula();
    }
    current_operation_ = Operation::POWER;
    UpdateFormula();
    input_number_ = "";
}

void MainWindow::on_pb_ADDITION_clicked() {
    if (current_operation_ == Operation::NO_OPERATION) {
        calculator_.Set(active_number_);
        input_number_ = "";
        UpdateFormula();
    }
    current_operation_ = Operation::ADDITION;
    UpdateFormula();
    input_number_ = "";
}

void MainWindow::UpdateFormula() {
    QString operation = GetOperation();
    ui->l_formula->setText(QString::number(calculator_.GetNumber()) + " " + operation);
}

void MainWindow::UpdateResult() {
    if (input_number_.isEmpty()) {
        ui->l_result->setText("0");
        return;
    }
    ui->l_result->setText(input_number_);
}

QString MainWindow::GetOperation() {
    if (current_operation_ == Operation::ADDITION) {
        return "+";
    } else if (current_operation_ == Operation::SUBTRACTION) {
        return "−";
    } else if (current_operation_ == Operation::DIVISION) {
        return "÷";
    } else if (current_operation_ == Operation::MULTIPLICATION) {
        return "×";
    } else if (current_operation_ == Operation::POWER) {
        return "^";
    } else if (current_operation_ == Operation::NO_OPERATION) {
        return "=";
    }
    return "";
}

void MainWindow::CalculateResult() {
    if (current_operation_ == Operation::ADDITION) {
        calculator_.Add(active_number_);
    } else if (current_operation_ == Operation::SUBTRACTION) {
        calculator_.Sub(active_number_);
    } else if (current_operation_ == Operation::DIVISION) {
        calculator_.Div(active_number_);
    } else if (current_operation_ == Operation::MULTIPLICATION) {
        calculator_.Mul(active_number_);
    } else if (current_operation_ == Operation::POWER) {
        calculator_.Pow(active_number_);
    }
}

void MainWindow::on_pb_MC_clicked() {
    ui->l_memory->setText("");
    memory_cell_ = 0;
    memory_saved_ = false;
}

void MainWindow::on_pb_MR_clicked() {
    if (memory_saved_) {
        ui->l_result->setText(QString::number(memory_cell_));
        active_number_ = memory_cell_;
    }
}

void MainWindow::on_pb_MS_clicked() {
    memory_cell_ = active_number_;
    memory_saved_ = true;
    ui->l_memory->setText("M");
    current_operation_ = Operation::NO_OPERATION;
}
#include "calculator.h"

void Calculator::Set(Number n){
    current_number_ = n;
}

Number Calculator::GetNumber() const{
    return current_number_;
}

void Calculator::Add(Number n){
    current_number_ += n;
}

void Calculator::Sub(Number n){
    current_number_ -= n;
}

void Calculator::Div(Number n){
    current_number_ /= n;
}

void Calculator::Mul(Number n){
    current_number_ *= n;
}

void Calculator::Pow(Number n){
    current_number_ = std::pow(current_number_ , n);
}

std::string Calculator::GetNumberRepr() const{
    return std::to_string(current_number_);
}
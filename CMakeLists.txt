cmake_minimum_required(VERSION 4.0)
project(Module_5_prt2_Composition)

set(CMAKE_CXX_STANDARD 20)

add_executable(Module_5_prt2_Composition main.cpp
        BankAccount.cpp
        CheckingAccount.cpp
        SavingsAccount.cpp
        Transaction.h)

#ifndef ACTIVITY_FACTORY_H
#define ACTIVITY_FACTORY_H

#include "../core/App.h"
#include <memory>

// --- Declarações das Funções de "Fábrica" ---
// Nomes simplificados, sem o prefixo da aula.
std::unique_ptr<App> createExercise01();
std::unique_ptr<App> createExercise02(); 
std::unique_ptr<App> createExercise03(); 
std::unique_ptr<App> createExercise04();
std::unique_ptr<App> createExercise05();
std::unique_ptr<App> createExercise06();
std::unique_ptr<App> createExercise07();
std::unique_ptr<App> createExercise08();

std::unique_ptr<App> createLesson01(); 
std::unique_ptr<App> createLesson02(); 
std::unique_ptr<App> createLesson03(); 
std::unique_ptr<App> createLesson04(); 
std::unique_ptr<App> createLesson05(); 

std::unique_ptr<App> createWork01(const std::string& csvFilePath);

#endif
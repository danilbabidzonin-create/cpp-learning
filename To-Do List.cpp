#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

class Task {
public:
    int id;
    std::string text;
    bool is_done;

    Task(int task_id, std::string task_text) {
        id = task_id;
        text = task_text;
        is_done = false;
    }

    void print() const {
        if (is_done) std::cout << "[x] ";
        else std::cout << "[ ] ";
        std::cout << "(" << id << ") " << text << "\n";
    }
};

void printAllTasks(const std::vector<Task>& tasks) {
    for (int i = 0; i < tasks.size(); i++) {
        tasks[i].print();
    }
}

void saveToFile(const std::vector<Task>& tasks) {
    std::ofstream file("tasks.txt");
    if (file.is_open()) {
        for (int i = 0; i < tasks.size(); i++) {
            file << tasks[i].id << "|" << tasks[i].text << "|" << tasks[i].is_done << "\n";
        }
        file.close();
    }
}

int main() {
    std::vector<Task> tasks;

    std::ifstream inFile("tasks.txt");
    std::string line;
    if (inFile.is_open()) {
        while (std::getline(inFile, line)) {
            std::stringstream ss(line);
            std::string id_str, text, done_str;

            std::getline(ss, id_str, '|');
            std::getline(ss, text, '|');
            std::getline(ss, done_str, '|');

            int id = std::stoi(id_str);
            bool is_done = (done_str == "1");

            Task t(id, text);
            t.is_done = is_done;
            tasks.push_back(t);
        }
        inFile.close();
    }

    while (true) {
        std::cout << "\n--- МЕНЕДЖЕР ЗАДАЧ ---\n";
        std::cout << "1. Показать задачи\n";
        std::cout << "2. Добавить задачу\n";
        std::cout << "3. Удалить задачу\n";
        std::cout << "4. Отметить задачу выполненной\n";
        std::cout << "5. Выход\n";
        std::cout << "Выбери действие: ";

        int choice;
        std::cin >> choice;

        switch (choice) {
        case 1:
            printAllTasks(tasks);
            break;
        case 2: {
            std::string text;
            std::cout << "Введи текст задачи: ";
            std::getline(std::cin >> std::ws, text);

            Task newTask(tasks.size() + 1, text);
            tasks.push_back(newTask);

            saveToFile(tasks);
            std::cout << "Задача добавлена!\n";
            break;
        }
        case 3: {
            int del_id;
            std::cout << "Введи ID задачи для удаления: ";
            std::cin >> del_id;

            bool found = false;
            for (int i = 0; i < tasks.size(); i++) {
                if (tasks[i].id == del_id) {
                    tasks.erase(tasks.begin() + i);
                    std::cout << "Задача удалена!\n";
                    saveToFile(tasks);
                    found = true;
                    break;
                }
            }
            if (!found) std::cout << "Задача с таким ID не найдена.\n";
            break;
        }
        case 4:
            int id_complete;
            std::cout << "Введи ID задачи: ";
            std::cin >> id_complete;
            for (int i = 0; i < tasks.size(); i++) {
                if (tasks[i].id == id_complete) {
                    tasks[i].is_done = true;
                    saveToFile(tasks);
                    std::cout << "Задача выполнена!";
                    break;
                }
            }
            break;
        case 5:
            std::cout << "Выход...\n";
            return 0;
        default:
            std::cout << "Неверный выбор!\n";
            break;
        }
    }
    return 0;
}

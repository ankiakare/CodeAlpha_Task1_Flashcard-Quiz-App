#include <iostream>
#include <vector>
#include <string>

struct Flashcard {
    std::string question;
    std::string answer;
};

void show_flashcard(const Flashcard &card, bool showAnswer)
{
    std::cout << "Question:\n " << card.question << std::endl;
    if (showAnswer) {
        std::cout << "Answer: " << card.answer << std::endl;
    }
}

int main() {
    std::vector<Flashcard> flashcards = {
        {"What is the capital of France?", "Paris"},
        {"What is 2 + 2?", "4"},
        {"Who wrote '1984'?", "George Orwell"}
	}
    int current = 0;
    bool running = true;
    bool showAnswer = false;
    std::string cmd;
    while (running) {
        std::cout << "---------------------------";
        show_flashcard(flashcards[current], showAnswer);
        std::cout << "Type: next, prev, show, hide, add, edit, delete, exit";
        std::cout << "Command: ";
        std::getline(std::cin, cmd);

        if (cmd == "next") {
            current = (current + 1) % flashcards.size();
            showAnswer = false;
        } else if (cmd == "prev") {
            current = (current - 1 + flashcards.size()) % flashcards.size();
            showAnswer = false;
        } else if (cmd == "show") {
            showAnswer = true;
        } else if (cmd == "hide") {
            showAnswer = false;
        } else if (cmd == "add") {
            Flashcard newCard;
            std::cout << "Enter question: ";
            std::getline(std::cin, newCard.question);
            std::cout << "Enter answer: ";
            std::getline(std::cin, newCard.answer);
            flashcards.push_back(newCard);
            current = flashcards.size() - 1;
            showAnswer = false;
        } else if (cmd == "edit") {
            std::cout << "Edit question (current: " << flashcards[current].question << "): ";
            std::getline(std::cin, flashcards[current].question);
            std::cout << "Edit answer (current: " << flashcards[current].answer << "): ";
            std::getline(std::cin, flashcards[current].answer);
            showAnswer = false;
        } else if (cmd == "delete") {
            if (flashcards.size() > 1) {
                flashcards.erase(flashcards.begin() + current);
                current = current % flashcards.size();
                showAnswer = false;
            } else {
                std::cout << "Cannot delete the last flashcard!";
            }
        } else if (cmd == "exit") {
            running = false;
        } else {
            std::cout << "Invalid command.";
        }
    }
    std::cout << "Goodbye!";
    return 0;
}


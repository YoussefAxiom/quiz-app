// Quiz App
// Reads multiple-choice questions from a text file, asks them one by one,
// and shows the score at the end.

#include <exception>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

const string QUESTIONS_FILE = "questions.txt";

struct Question {
    string text;
    vector<string> options; // four answers
    int correct;            // 1 - 4
};

// Reads a whole number inside [low, high]. Returns false at end of input.
bool readInt(const string &prompt, int low, int high, int &value) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            return false;
        }
        if (line.empty()) {
            continue;
        }
        try {
            size_t used = 0;
            int parsed = stoi(line, &used);
            if (used == line.size() && parsed >= low && parsed <= high) {
                value = parsed;
                return true;
            }
        } catch (const exception &) {
            // reported below
        }
        cout << "  Invalid input: enter a whole number from " << low
             << " to " << high << ".\n";
    }
}

// Splits one line on the '|' character.
vector<string> splitLine(const string &line) {
    vector<string> parts;
    size_t start = 0;
    while (true) {
        size_t bar = line.find('|', start);
        if (bar == string::npos) {
            parts.push_back(line.substr(start));
            break;
        }
        parts.push_back(line.substr(start, bar - start));
        start = bar + 1;
    }
    return parts;
}

// Reads the questions. A broken line is skipped and reported.
bool loadQuestions(vector<Question> &questions) {
    ifstream in(QUESTIONS_FILE);
    if (!in) {
        cout << "Could not open " << QUESTIONS_FILE << ".\n";
        cout << "Put the file next to the program and try again.\n";
        return false;
    }

    string line;
    int lineNumber = 0;
    while (getline(in, line)) {
        ++lineNumber;
        if (line.empty() || line[0] == '#') {
            continue; // blank line or comment
        }

        vector<string> parts = splitLine(line);
        if (parts.size() != 6) {
            cout << "Skipping line " << lineNumber << ": expected 6 fields.\n";
            continue;
        }

        Question question;
        question.text = parts[0];
        for (int i = 0; i < 4; ++i) {
            question.options.push_back(parts[1 + i]);
        }

        try {
            question.correct = stoi(parts[5]);
        } catch (const exception &) {
            cout << "Skipping line " << lineNumber << ": the answer number is not a number.\n";
            continue;
        }
        if (question.correct < 1 || question.correct > 4) {
            cout << "Skipping line " << lineNumber << ": the answer number must be 1-4.\n";
            continue;
        }

        questions.push_back(question);
    }

    return !questions.empty();
}

int main() {
    cout << "Quiz App\n";
    cout << "========\n\n";

    vector<Question> questions;
    if (!loadQuestions(questions)) {
        cout << "No questions loaded.\n";
        return 1;
    }

    cout << questions.size() << " question(s) loaded from " << QUESTIONS_FILE << ".\n";

    int score = 0;
    vector<int> wrong; // positions of the questions answered wrongly

    for (size_t i = 0; i < questions.size(); ++i) {
        const Question &question = questions[i];
        cout << "\nQuestion " << (i + 1) << " of " << questions.size() << "\n";
        cout << question.text << "\n";
        for (size_t option = 0; option < question.options.size(); ++option) {
            cout << "  " << (option + 1) << ") " << question.options[option] << "\n";
        }

        int answer = 0;
        if (!readInt("Your answer (1-4): ", 1, 4, answer)) {
            break;
        }

        if (answer == question.correct) {
            cout << "  Correct.\n";
            ++score;
        } else {
            cout << "  Wrong. The correct answer is " << question.correct << ") "
                 << question.options[question.correct - 1] << "\n";
            wrong.push_back(static_cast<int>(i));
        }
    }

    int total = static_cast<int>(questions.size());
    double percent = total > 0 ? (100.0 * score / total) : 0.0;

    cout << "\nResult\n";
    cout << "------\n";
    cout << "Score: " << score << " of " << total << "\n";
    cout << "Percentage: " << fixed << setprecision(1) << percent << "%\n";
    if (score == total) {
        cout << "Perfect score.\n";
    } else if (!wrong.empty()) {
        cout << "\nQuestions to review:\n";
        for (int index : wrong) {
            cout << "  " << (index + 1) << ") " << questions[index].text << "\n";
        }
    }

    return 0;
}

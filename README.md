# Quiz App

A small console program in C++ that reads multiple-choice questions from a text file, asks them one by one, and shows the score at the end.

## What it does

- Reads the questions from `questions.txt`.
- Skips a broken line and says which line it skipped, so one bad question does not stop the quiz.
- Asks the questions in order, checks that the answer is 1-4, and shows the correct answer when the answer is wrong.
- At the end it prints the score, the percentage, and the list of questions to review.

## How to build and run

You need a C++ compiler. With g++:

```bash
g++ -std=c++17 main.cpp -o quiz
./quiz
```

## Question file format

One question per line, six fields separated by `|`:

```
question|option 1|option 2|option 3|option 4|correct option number
```

Example:

```
Which type stores a whole number?|double|int|string|char|2
```

Lines that start with `#` and blank lines are ignored, so you can add comments. The file that comes with the program has 10 sample questions; add your own in the same format.

## What I learned

- Reading a structured text file line by line with `getline` and splitting it with `find` / `substr`.
- Turning one line into a `struct` (question, four options, correct answer) and keeping all questions in a `vector`.
- Validating both the file and the user's answers, and reporting a skipped line instead of crashing.
- Keeping the score and a list of wrong answers so the result is useful, not just a number.

## Interview question

**A line in the questions file is broken. What should the program do?**

Skip that line, say which line number was skipped, and keep going. Stopping the whole quiz for one bad row punishes the user for a file problem, and silently dropping it hides the bug. The count of skipped lines is the signal that the file needs fixing.


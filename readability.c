#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

// Declare functions
int count_letters(string text);
int count_words(string text);
int count_sentences(string text);
float avrg_sentences(string text);
float avrg_letters(string text);
float readability_index(float l, float s);
int round_float(float number);

// Main function
int main(void)
{
    // Get text from user
    string test_text = get_string("Text: ");

    // Calculate grade level
    float grade = readability_index(avrg_letters(test_text), avrg_sentences(test_text));
    int grade_rounded = round_float(grade);

    // Print grade level
    if (grade < 1)
    {
        printf("Before Grade 1\n");
        return 0;
    }

    if (grade > 16)
    {
        printf("Grade 16+\n");
        return 0;
    }

    printf("Grade %i\n", grade_rounded);
}

// Count number of letters in string
int count_letters(string text)
{
    int letters_counter = 0;

    // Loop through the string input
    for (int i = 0, length = strlen(text); i < length; i++)
    {
        // Check if character is a alphabetic
        if (isalpha(text[i]) != 0)
        {
            // If it is an alphabetic character add 1 to letters_counter
            letters_counter++;
        }
    }

    return letters_counter;
}

// Count number of words based on number of spaces in a string
int count_words(string text)
{
    int spaces_counter = 0;
    int words_counter = 0;

    // Loop through the string input
    for (int i = 0, length = strlen(text); i < length; i++)
    {
        // Check if character is a blank character
        if (isblank(text[i]))
        {
            // If it is a blank character add 1 to words_counter
            spaces_counter++;
        }
    }

    // Check if string 0 spaces. Zero spaces could indicate 1 word
    if (!spaces_counter)
    {
        // Count letters in the "only" word.
        int first_word_letters = count_letters(text);

        // If has any letters it is a word
        if (first_word_letters)
        {
            words_counter = 1;

            return words_counter;
        }
    }
    else if (words_counter == 1)
    // No eligable words return current value, equals 0
    {
        return words_counter;
    }

    // If have spaces, number of words is number of spaces plus one
    words_counter = spaces_counter + 1;

    return words_counter;
}

int count_sentences(string text)
{
    int sentences_counter = 0;

    // Loop through the string input
    for (int i = 0, length = strlen(text); i < length; i++)
    {
        // Check if character is a blank character
        if ((text[i]) == '.' || (text[i]) == '?' || (text[i]) == '!')
        {
            // If it is a blank character add 1 to words_counter
            sentences_counter++;
        }
    }

    return sentences_counter;
}

// Calculate average number of letters per 100 words
float avrg_letters(string text)
{
    int letters = count_letters(text);
    int words = count_words(text);

    // Calculate number of letters in 100 words
    float letters_per_100_words = (float) letters / (float) words * 100;

    // Calculate the average number of letters per 100 words
    float avrg = letters_per_100_words;

    return avrg;
}

// Calculate average number of sentences per 100 words
float avrg_sentences(string text)
{
    int sentences = count_sentences(text);
    int words = count_words(text);

    // Calculate number of sentences in 100 words
    float sentences_per_100_words = (float) sentences / (float) words * 100;

    // Calculate the average number of letters per 100 words
    float avrg = sentences_per_100_words;

    return avrg;
}

// Readability test based on Coleman-Liau index.
float readability_index(float l, float s)
{
    // Calculate results of readability test
    float index = 0.0588 * l - 0.296 * s - 15.8;

    // Return results
    return index;
}

// Round float number and return integer
int round_float(float number)
{
    // Round the float number
    float round_number = round(number);

    // convert float to integer
    round_number = (int) round_number;

    return round_number;
}

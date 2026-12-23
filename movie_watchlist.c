/*
 * Movie Watchlist & Recommendation Filter
 * Compile: gcc movie_watchlist.c -o movie_watchlist
 * Run:     ./movie_watchlist
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>

#define MAX_MOVIES 100
#define TITLE_LEN 45
#define GENRE_LEN 20

typedef struct {
    char title[TITLE_LEN];
    char genre[GENRE_LEN];
    int runtimeMin;
    float rating;       /* 0.0 means not rated; valid ratings are 0.0-10.0 */
    int watched;        /* 1 = watched, 0 = planned/not watched */
} Movie;

Movie movies[MAX_MOVIES];
int movieCount = 0;

void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}

void readLine(const char *prompt, char *buffer, int size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    buffer[strcspn(buffer, "\n")] = '\0';
    if (strlen(buffer) == (size_t)(size - 1) && buffer[size - 2] != '\n') {
        clearInputBuffer();
    }
}

int readInt(const char *prompt) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1) {
            clearInputBuffer();
            return value;
        }
        printf("Invalid input. Please enter a whole number.\n");
        clearInputBuffer();
    }
}

float readFloat(const char *prompt) {
    float value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%f", &value) == 1) {
            clearInputBuffer();
            return value;
        }
        printf("Invalid input. Please enter a number.\n");
        clearInputBuffer();
    }
}

int findMovieByTitle(const char *title) {
    int i;
    for (i = 0; i < movieCount; i++) {
        if (strcmp(movies[i].title, title) == 0) {
            return i;
        }
    }
    return -1;
}

void displayMovie(const Movie *m, int number) {
    printf("%d. %-44s | Genre: %-19s | Runtime: %d min | Rating: ",
           number, m->title, m->genre, m->runtimeMin);
    if (m->rating == 0.0f)
        printf("Not rated");
    else
        printf("%.1f/10", m->rating);
    printf(" | Status: %s\n", m->watched ? "Watched" : "Not watched");
}

void listMovies(void) {
    int i;
    if (movieCount == 0) {
        printf("\nNo movies have been added yet.\n");
        return;
    }
    printf("\n--- Movie Watchlist ---\n");
    for (i = 0; i < movieCount; i++)
        displayMovie(&movies[i], i + 1);
}

void addMovie(void) {
    Movie m;
    if (movieCount >= MAX_MOVIES) {
        printf("Watchlist is full (maximum %d movies).\n", MAX_MOVIES);
        return;
    }

    readLine("Enter movie title: ", m.title, TITLE_LEN);
    if (strlen(m.title) == 0) {
        printf("Title cannot be empty. Movie not added.\n");
        return;
    }
    if (findMovieByTitle(m.title) != -1) {
        printf("A movie with that exact title already exists.\n");
        return;
    }

    readLine("Enter genre (e.g. Action, Comedy): ", m.genre, GENRE_LEN);
    if (strlen(m.genre) == 0) {
        printf("Genre cannot be empty. Movie not added.\n");
        return;
    }

    m.runtimeMin = readInt("Enter runtime in minutes: ");
    if (m.runtimeMin <= 0) {
        printf("Runtime must be positive. Movie not added.\n");
        return;
    }

    m.rating = readFloat("Enter rating (0 for not rated, 0-10): ");
    if (m.rating < 0.0f || m.rating > 10.0f) {
        printf("Rating must be between 0 and 10. Movie not added.\n");
        return;
    }

    m.watched = readInt("Watched? (1 = Yes, 0 = No): ");
    if (m.watched != 0 && m.watched != 1) {
        printf("Please enter 1 or 0. Movie not added.\n");
        return;
    }

    movies[movieCount++] = m;
    printf("Movie added successfully.\n");
}

void markWatched(void) {
    char title[TITLE_LEN];
    int index;
    readLine("Enter the exact movie title to mark as watched: ", title, TITLE_LEN);
    index = findMovieByTitle(title);
    if (index == -1) {
        printf("Movie not found.\n");
        return;
    }
    movies[index].watched = 1;
    printf("'%s' marked as watched.\n", movies[index].title);
}

void updateRating(void) {
    char title[TITLE_LEN];
    float rating;
    int index;
    readLine("Enter the exact movie title to update rating: ", title, TITLE_LEN);
    index = findMovieByTitle(title);
    if (index == -1) {
        printf("Movie not found.\n");
        return;
    }
    rating = readFloat("Enter new rating (0-10; 0 means not rated): ");
    if (rating < 0.0f || rating > 10.0f) {
        printf("Rating must be between 0 and 10. Rating not changed.\n");
        return;
    }
    movies[index].rating = rating;
    printf("Rating updated.\n");
}

void recommendByGenre(void) {
    char genre[GENRE_LEN];
    int i, found = 0;
    readLine("Enter preferred genre: ", genre, GENRE_LEN);
    printf("\n--- Unwatched recommendations in genre '%s' ---\n", genre);
    for (i = 0; i < movieCount; i++) {
        if (!movies[i].watched && strcasecmp(movies[i].genre, genre) == 0) {
            displayMovie(&movies[i], i + 1);
            found = 1;
        }
    }
    if (!found)
        printf("No unwatched movies found for this genre.\n");
}

void recommendByRuntime(void) {
    int limit, i, found = 0;
    limit = readInt("Enter maximum runtime in minutes: ");
    if (limit <= 0) {
        printf("Runtime limit must be positive.\n");
        return;
    }
    printf("\n--- Unwatched movies up to %d minutes ---\n", limit);
    for (i = 0; i < movieCount; i++) {
        if (!movies[i].watched && movies[i].runtimeMin <= limit) {
            displayMovie(&movies[i], i + 1);
            found = 1;
        }
    }
    if (!found)
        printf("No unwatched movies match this runtime limit.\n");
}

void averageRating(void) {
    int i, ratedCount = 0;
    float total = 0.0f;
    for (i = 0; i < movieCount; i++) {
        if (movies[i].rating > 0.0f) {
            total += movies[i].rating;
            ratedCount++;
        }
    }
    if (ratedCount == 0) {
        printf("There are no rated movies yet.\n");
    } else {
        printf("Average rating across %d rated movie(s): %.2f/10\n",
               ratedCount, total / ratedCount);
    }
}

int main(void) {
    int choice;
    do {
        printf("\n====== Movie Watchlist & Recommendation Filter ======\n");
        printf("1. Add movie\n");
        printf("2. List all movies\n");
        printf("3. Mark movie as watched\n");
        printf("4. Update movie rating\n");
        printf("5. Recommend unwatched movies by genre\n");
        printf("6. Recommend unwatched movies by maximum runtime\n");
        printf("7. Calculate average rating\n");
        printf("0. Exit\n");

        choice = readInt("Enter your choice: ");
        switch (choice) {
            case 1: addMovie(); break;
            case 2: listMovies(); break;
            case 3: markWatched(); break;
            case 4: updateRating(); break;
            case 5: recommendByGenre(); break;
            case 6: recommendByRuntime(); break;
            case 7: averageRating(); break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid menu choice. Please select 0-7.\n");
        }
    } while (choice != 0);

    return 0;
}

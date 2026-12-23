# Movie Watchlist & Recommendation Filter

## 1. What the Project Does

The Movie Watchlist & Recommendation Filter is a menu-driven C program that helps users keep track of movies they have watched and movies they plan to watch.

Each movie stores:
- **Title** — movie name (up to 44 characters)
- **Genre** — movie category (up to 19 characters)
- **Runtime** — movie duration in minutes
- **Rating** — score from 0.0 to 10.0; 0 means not rated
- **Watched status** — 1 means watched, 0 means not watched

The program allows users to add movies, display the watchlist, mark movies as watched, update ratings, get recommendations for unwatched movies by genre or runtime, and calculate the average rating of all rated movies.

## 2. How to Compile and Run the Program

### Requirements
- A C compiler such as GCC
- A terminal or command prompt

### Linux / macOS
1. Save `movie_watchlist.c` in a folder.
2. Open a terminal in that folder.
3. Compile the program:
   ```bash
   gcc movie_watchlist.c -o movie_watchlist
   ```
4. Run the program:
   ```bash
   ./movie_watchlist
   ```

### Windows (MinGW GCC)
1. Save `movie_watchlist.c` in a folder.
2. Open Command Prompt or terminal in that folder.
3. Compile:
   ```bash
   gcc movie_watchlist.c -o movie_watchlist.exe
   ```
4. Run:
   ```bash
   movie_watchlist.exe
   ```

## 3. Sample Input and Output

The following example shows adding two movies and filtering recommendations by genre.

### Sample Input
User enters the following choices and details:

```text
1
The Matrix
Sci-Fi
136
8.7
1
1
Interstellar
Sci-Fi
169
9.0
0
5
Sci-Fi
2
0
```

### Sample Output
```text
====== Movie Watchlist & Recommendation Filter ======
1. Add movie
2. List all movies
3. Mark movie as watched
4. Update movie rating
5. Recommend unwatched movies by genre
6. Recommend unwatched movies by maximum runtime
7. Calculate average rating
0. Exit
Enter your choice: 1
Enter movie title: The Matrix
Enter genre (e.g. Action, Comedy): Sci-Fi
Enter runtime in minutes: 136
Enter rating (0 for not rated, 0-10): 8.7
Watched? (1 = Yes, 0 = No): 1
Movie added successfully.

Enter your choice: 1
Enter movie title: Interstellar
Enter genre (e.g. Action, Comedy): Sci-Fi
Enter runtime in minutes: 169
Enter rating (0 for not rated, 0-10): 9.0
Watched? (1 = Yes, 0 = No): 0
Movie added successfully.

Enter your choice: 5
Enter preferred genre: Sci-Fi

--- Unwatched recommendations in genre 'Sci-Fi' ---
2. Interstellar                                  | Genre: Sci-Fi              | Runtime: 169 min | Rating: 9.0/10 | Status: Not watched

Enter your choice: 2

--- Movie Watchlist ---
1. The Matrix                                    | Genre: Sci-Fi              | Runtime: 136 min | Rating: 8.7/10 | Status: Watched
2. Interstellar                                 | Genre: Sci-Fi              | Runtime: 169 min | Rating: 9.0/10 | Status: Not watched

Enter your choice: 0
Goodbye!
```

## Notes and Limitations
- The program can store up to 100 movies during one run.
- Movie details are stored in memory; they are not saved to a file, so they are lost when the program exits.
- To mark a movie as watched or update its rating, enter the exact title used when adding it.
- Genre matching for recommendations is case-insensitive.
- A rating of 0 is treated as “not rated” and is not included in the average rating calculation.

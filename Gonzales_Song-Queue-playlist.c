#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

struct Song {
    char title[100];
    char artist[100];
    int duration;
    struct Song *next;
};

struct Library {
    char title[100];
    char artist[100];
    int duration;
};

struct Song *head = NULL;
struct Song *tail = NULL;

struct Library songs[MAX] = {
    {"Shape of You", "Ed Sheeran", 240},
    {"Blinding Lights", "The Weeknd", 200},
    {"Perfect", "Ed Sheeran", 263},
    {"Levitating", "Dua Lipa", 203},
    {"See You Again", "Wiz Khalifa", 229},
    {"Bad Guy", "Billie Eilish", 194},
    {"Stay", "Justin Bieber", 141},
    {"Closer", "The Chainsmokers", 244},
    {"Senorita", "Shawn Mendes", 191},
    {"As It Was", "Harry Styles", 167}
};

void addSong(int choice) {
    struct Song *newSong = (struct Song *)malloc(sizeof(struct Song));

    strcpy(newSong->title, songs[choice - 1].title);
    strcpy(newSong->artist, songs[choice - 1].artist);
    newSong->duration = songs[choice - 1].duration;
    newSong->next = NULL;

    if (head == NULL) {
        head = tail = newSong;
    } else {
        tail->next = newSong;
        tail = newSong;
    }

    printf("-> Added: %s by %s.\n", newSong->title, newSong->artist);
}

void playNext() {
    if (head == NULL) {
        printf("ERROR: The playlist is currently empty! Add some songs first.\n");
        return;
    }

    struct Song *temp = head;

    printf("... Now Playing ...\n");
    printf("-> Dequeued and Played: %s (%s).\n", temp->title, temp->artist);

    head = head->next;

    if (head == NULL)
        tail = NULL;

    free(temp);
}

void viewPlaylist() {
    if (head == NULL) {
        printf("Playlist is empty.\n");
        return;
    }

    struct Song *temp = head;
    int count = 1;

    printf("\n--- Current Playlist (Next Up is Song 1) ---\n");

    while (temp != NULL) {
        printf("[%d] %s (%s) - %d sec\n",
               count, temp->title, temp->artist, temp->duration);
        temp = temp->next;
        count++;
    }

    printf("---------------------------------------------\n");
}

void totalDuration() {
    struct Song *temp = head;
    int total = 0;

    while (temp != NULL) {
        total += temp->duration;
        temp = temp->next;
    }

    printf("Total Duration of Playlist: %d seconds ", total);
    printf("(approx. %d min, %d sec)\n", total / 60, total % 60);
}

void showLibrary() {
    int i;

    printf("\n--- Initial Song Library ---\n");

    for (i = 0; i < MAX; i++) {
        printf("[%d] %s (%s) - %d sec\n",
               i + 1,
               songs[i].title,
               songs[i].artist,
               songs[i].duration);
    }

    printf("-----------------------------\n");
}

int main() {
    int choice, songChoice;

    printf("*** MUSIC PLAYLIST (C - LINKED LIST QUEUE) ***\n");

    do {
        showLibrary();

        printf("\n** Playlist Menu **\n");
        printf("1. Add Song to Playlist (Enqueue)\n");
        printf("2. View Current Playlist\n");
        printf("3. Play Next Song (Dequeue)\n");
        printf("4. Show Total Duration\n");
        printf("5. Exit\n");
        printf("-----------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter song number to add (1-10): ");
                scanf("%d", &songChoice);

                if (songChoice >= 1 && songChoice <= 10)
                    addSong(songChoice);
                else
                    printf("Invalid song number.\n");
                break;

            case 2:
                viewPlaylist();
                break;

            case 3:
                playNext();
                break;

            case 4:
                totalDuration();
                break;

            case 5:
                printf("Exiting Playlist Program. Goodbye!\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 5);

    return 0;
}


//---------------------------------------------------------------------------------------------------------------------
// <Bei disesem Programm handelt es sich um ein Wortratespiel, bei dem der Benutzer versucht ein Wort mit fünf
// Buchstaben zu erraten, wobei farbige Ergebnisse unterstützt werden.>
//
// Tutor: <Killian Kier (skip if you are not assigned yet)>
//
// Author: <12233317>
//---------------------------------------------------------------------------------------------------------------------
//

#include <stdio.h>
#include <ctype.h>

#define EOF_EXIT 0
#define CORRECT 1
#define ERROR 2
#define WORD_LENGTH 5 // Maximale Stringlänge
#define NUM_ATTEMPTS 6 // Anzahl der Wiederholungen

#define ANSI_COLOR_RESET "\x1b[0m"
#define ANSI_COLOR_BLUE "\x1b[94m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"

int isColorActive = 0;

//---------------------------------------------------------------------------------------------------------------------
/// Diese Funktion überprüft, ob das Lösungsargument gültig ist.
/// @param solution Die vorgeschlagene Lösung.
/// @return ERROR Dieses Programm gibt ERROR zurück, wenn ungültig ist, sonst gibt CORRECT zurück.

int validateSolution(const char *solution) // *solution gibt den Wert aus, der sich an der Andresse befindet, auf die der Zeiger 'solution' zeigt.
{
  int length = 0; // Diese Variable wird auf 0 gesetzt, um die Länge des Strings zu zählen.

  while (solution[length] != '\0') 
  {
    length++;
  }

  if (length != WORD_LENGTH) // Wenn das Lösungsargument mehr als 5 Zeichen hat, dann bekommt der Benutzer diese Fehlermeldung.
  {
    printf("ERROR: Solution argument must be 5 characters long.\n");
    return ERROR;
  }

  for (int i = 0; i < length; i++)
  { 
    if (!isalpha(solution[i])) // Wenn das Lösungsargument neben den Buchstaben auch Zahlen hat, dann bekommt der Benutzer diese Fehlermeldung.
    {
      printf("ERROR: Solution argument contains invalid characters.\n");
      return ERROR;
    }
  }
  return CORRECT;
}

//---------------------------------------------------------------------------------------------------------------------
/// Diese Funktion überprüft und setzt die Farbeinstellung.
/// @param option Die Farbeinstellung ist ('0' oder '1').
/// @return 0, wenn gültig ist und -1, wenn ungültig ist.
int checkColorOption(char *option) // *option gibt den Wert aus, der sich an der Adresse befindet, auf die der Zeiger 'option' zeigt.
{
  if (option == NULL)
  {
    isColorActive = 0;
    return 0;
  }

  if (option[0] == '1' && option[1] == '\0') // Bedeutet, dass die Farbe eingeschaltet ist und dass der String korrekt endet.
  {
    isColorActive = 1; 
    return 0;
  }
  else if (option[0] == '0' && option[1] == '\0') //  Bedeutet, dass die Farbe ausgeschaltet ist und dass der String korrekt endet.
  {
    isColorActive = 0;
    return 0;
  }
  else
  {
    printf("ERROR: (Optional) color output parameter can either be enabled (1) or not (0).\n");
    return - 1; 
  }
}

//---------------------------------------------------------------------------------------------------------------------
/// Diese Funktion überprüft, ob das eingegebene Wort gültig ist. 
/// @param guess Das eingegebene Wort.
/// @return ERROR, wenn die Vermutung ungültig ist, sonst CORRECT.
int validateGuess(const char *guess) // *guess gibt den Wert aus, der sich an der Adresse befindet, auf die der Zeiger 'guess' zeigt.  
{
  int length = 0;

  while (guess[length] != '\0')
  {
    length++;
  }

  if (length != WORD_LENGTH) // Wenn das eingegebene Wort mehr als 5 Zeichen hat, dann bekommt der Benutzer diese Fehlermeldung.
  {
    printf("ERROR: Word is not 5 characters long.\n\n");
    return ERROR;
  }

  for (int i = 0; i < length; i++) // Wir benutzen hier for-Schleife, um zu prüfen, ob jedes Zeichen des Strings nur Buchstaben enthält.
  {
    if (!isalpha(guess[i])) 
    {
      printf("ERROR: Word contains invalid characters.\n\n");
      return ERROR;
    }
  }

  return CORRECT;
}

//---------------------------------------------------------------------------------------------------------------------
/// Diese Funktion entfernt alle Leerzeichen aus einem String, aber auch in der Mitte.
/// @param str Der String, der bereinigt wird.
/// @return Der String, der ohne Leerzeichen.
char *removeInnerSpaces(char *str) // *str gibt den Wert aus, der sich an der Adresse befindet, auf die der Zeiger 'str' zeigt.
{
  char *read = str; // *read greift auf das aktuelle Zeichen zu, auf das 'read' zeigt.
  char *write = str; // *write schreibt den Wert an die aktuelle Postion, auf die 'write' zeigt.

  while (*read !='\0') 
  {
    if (!isspace((unsigned char)*read)) // Es können nur positive Werte gespeichert werden. (0 - 255)
    {
      *write = *read; // Das Zeichen, auf das 'read' zeigt, wird an die Stelle kopiert, auf die 'write' zeigt (*write = *read).
      write++; // Der 'write' Zeiger bewegt sich um eine Stelle vorwärts (um das nächste Zeichen zu schreiben).
    }
    read++; // Der 'read' Zeiger bewegt sich zum nächsten Zeichen.
  }

  *write = '\0';
  return str;
}

//---------------------------------------------------------------------------------------------------------------------
/// Diese Funktion vergleicht zwei Strings ohne Groß-/Kleinschreibung.
/// @param str1 Der erste String.
/// @param str2 Der zweite String.
/// @return CORRECT, wenn die Strings gleich sind, sonst ERROR.
int compareStrings(const char *str1, const char *str2)
{
  for (int i = 0; i < WORD_LENGTH; i++)
  {
    if (toupper(str1[i]) != toupper(str2[i])) // Konvertiert beide Zeichen des Strings (str1[i] und str2[i]) in Großbuchstaben.
    {
      return ERROR;
    }
  }
  return CORRECT;
}

//---------------------------------------------------------------------------------------------------------------------
/// Diese Funktion überprüft, ob ein Zeichen im String ist.
/// @param str Der zu durchsuchende String.
/// @param c Das gesuchte Zeichen.
/// @return 1, wenn das Zeichen existiert ist, sonst 0.
int stringContains(const char *str, char c)
{
  for (int i = 0; i < WORD_LENGTH; i++) // For-Schleife läuft durch jedes Zeichen des Strings bis zur Länge 'WORD_LENGTH'
  {
    if (toupper(c) == toupper(str[i])) // Konvertiert das Zeichen c und das aktuelle Zeichen des Strings in Großbuchstaben.
    {
      return 1;
    }
  }
  return 0;
}

//---------------------------------------------------------------------------------------------------------------------
/// Diese Funktion zeigt die Ergebnisse der Eingaben und hebt Übereinstimmungen hervor.
/// @param solution Die Lösung.
/// @param guess Die Benutzereingabe.
/// @param colorEnabled Ob die Farbe aktiviert ist.
void printResults(const char *solution, const char *guess, int colorEnabled)
{
  printf("|");

  for (int i = 0; i < WORD_LENGTH; i++) // For-Schleife läuft durch jedes Zeichen des Strings bis zur Länge 'WORD_LENGTH'.
  {
    int isInSolution = stringContains(solution, guess[i]);

    if (toupper(guess[i]) == toupper(solution[i]))
    {
      if (colorEnabled)
      {
        printf("  " ANSI_COLOR_BLUE "%c" ANSI_COLOR_RESET, toupper(guess[i]));
      }
      else
      {
        printf(" *%c", toupper(guess[i]));
      } // Wenn guess[i] als solution[i] gleich ist, dann wird es in Blau angezeigt oder mit *.
    }
    else if (isInSolution)
    {
      if (colorEnabled)
      {
        printf("  " ANSI_COLOR_MAGENTA "%c" ANSI_COLOR_RESET, toupper(guess[i]));
      }
      else
      {
        printf(" ~%c", toupper(guess[i]));
      }
    }
    else
    {
      printf("  %c", toupper(guess[i]));
    } // Wenn das Zeichen existiert ist, aber nicht an der richtigen Position befindet, wird es in Magenta angezeigt oder mit ~.
  }
  printf("\n");
}

//---------------------------------------------------------------------------------------------------------------------
/// Diese Funktion konvertiert alle Zeichen eines Strings in Großbuchstaben.
/// @param str The string to convert.
void toUpperCase(char *str)
{
  while(*str != '\0') // Diese Schleife läuft durch jedes Zeichen des Strings, bis sie das Ende erreicht.
  {
    *str = toupper((unsigned char)*str); // Konvertiert das aktuelle Zeichen nach Möglichkeit in Großbuchstaben.
    str++; // Der 'str++' Zeiger bewegt sich zum nächsten Zeichen.
  }
}

//---------------------------------------------------------------------------------------------------------------------
/// Führt das Spiel aus und ermöglicht dem Benutzer, die Lösung zu erraten.
/// @param solution Die Lösung.
/// @param colorEnabled Ob die Farbe aktiviert ist.
/// @return CORRECT, wenn der Benutzer das Rätsel löst, sonst ERROR.
int playGame(char *solution, int colorEnabled)
{
  char guesses[NUM_ATTEMPTS][WORD_LENGTH + 1];
  char guess[1000]; // Speichert die Benutzerverusche
  int attempts = 0; // Die Anzahl der Versuche

  while (attempts < NUM_ATTEMPTS)
  {
    printf("Please enter your guess:\n > ");
    if (!fgets(guess, sizeof(guess), stdin)) // Wir geben das Wort über 'fgets' ein und Leerzeichen werden
    {                                       // über 'removeInnerSpaces' entfernt.
      return EOF_EXIT;
    }

    removeInnerSpaces(guess);

    if (validateGuess(guess) == ERROR)
    {
      continue;
    }

    snprintf(guesses[attempts], WORD_LENGTH + 1, "%s", guess); // Diese Funktion schreibt ein String in den angegebenen Puffer und stellt sicher, dass seine Große nicht überschreitet.

    for (int i = 0; i <= attempts; i++)
    {
      printResults(solution, guesses[i], colorEnabled); // Die Ergebnisse des Versuchs zeigen wir mit 'printResults' an.
    }

    printf("\n");

    if (compareStrings(guess, solution) == CORRECT) // Wenn die Benutzereingabe mit der Lösung übereinstimmt, dann wird Erfolg
    {                                               // gezeigt und das Programm gibt 'CORRECT' zurück.
      printf("Good job! You solved this puzzle!\n");
      return CORRECT;
    }

    attempts++;
  }

  toUpperCase(solution); // Wenn die Benutzereingabe nach mehreren Veruschen nicht korrekt ist, dann wird die Lösung in Großbuchstaben gezeigt.
  printf("Oh no! You did not guess the word correctly! :(\n");
  printf("The solution was: '%s'!\n", solution);
  return ERROR;
}

//---------------------------------------------------------------------------------------------------------------------
/// Hauptfunktion des Programms, die startet das Spiel und prüft die Eingaben.
/// @param argc Die Anzahl der Argumente.
/// @param argv Das ist Array der Argumente.
/// @return Ergebnis des Spiels.
int main(int argc, char *argv[])
{
  if (argc < 2 || argc > 3) // Wenn der Benutzer weniger als 2 Argumente oder mehr als 3 eingibt, dann bekommt er diese Fehlermeldung.
  {
    printf("Usage: ./a2 <solution> [optional: color_enabled]\n");
    return -1;
  }

  if (validateSolution(argv[1]) == ERROR) // Überprüft, ob die Lösung genau 5 Buchstaben hat und nur Buchstaben enthält.
  {
    return -1;
  }

  int colorEnabled = 0;

  if (checkColorOption(argc == 3 ? argv[2] : NULL) != 0) // Wenn der Benutzer ein optionales drittes Argument angibt,(argc == 3) wird argv[2] zum Festlegen der Farben verwendet.
  {
    return -1; 
  }

  if (argc == 3)
  {
    if (checkColorOption(argv[2]) == ERROR) // Überprüft, ob der Wert gültig ist ('0' für aus, '1' für ein).
    {
      return -1;
    }
    colorEnabled = argv[2][0] - '0';
  }
  printf("Welcome to Evolving Spelling Puzzle!\n\n");

  int result = playGame(argv[1], colorEnabled);

  return result;
}

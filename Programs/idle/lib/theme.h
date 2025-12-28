#ifndef THEME_H_
#define THEME_H_
#define FACTORY_LEVELS 6

#include <raylib.h>
#include "config.h"


typedef struct {
    Color Level1;
    Color Level2;
    Color Level3;
} Factories;


typedef struct {
    char *name;
    Color background;
    Color text;
    Color selectedTextBackground;
    Color title;
    Color storagebase;
    Factories factories;
} Theme;

Theme GetLightTheme(void);
Theme GetDarkTheme(void);
Theme GetTheme(char *theme);
void SwitchTheme(Theme *currentTheme);


#endif // THEME_H_
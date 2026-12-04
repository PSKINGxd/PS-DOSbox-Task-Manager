#include <i86.h>
#include <stdio.h>
#include <conio.h>

#define MENU_COUNT 3

void clearScreen(void)
{
    union REGS regs;

    regs.h.ah = 0x06;
    regs.h.al = 0;
    regs.h.bh = 0x07;
    regs.h.ch = 0;
    regs.h.cl = 0;
    regs.h.dh = 24;
    regs.h.dl = 79;

    int86(0x10, &regs, &regs);

    regs.h.ah = 0x02;
    regs.h.bh = 0;
    regs.h.dh = 0;
    regs.h.dl = 0;

    int86(0x10, &regs, &regs);
}

void showMemoryInfo(void)
{
    union REGS regs;
    unsigned int totalKB;
    unsigned int freeKB;

    /* Get total conventional memory */
    regs.x.ax = 0;
    int86(0x12, &regs, &regs);

    totalKB = regs.x.ax;

    /* Get largest available DOS memory block */
    regs.x.ax = 0x4800;
    regs.x.bx = 0xFFFF;

    int86(0x21, &regs, &regs);

    freeKB = regs.x.bx / 64;

    printf("MEMORY INFORMATION\n");
    printf("------------------\n");

    printf("Conventional Memory : %u KB\n", totalKB);
    printf("Largest Free Block  : %u KB\n", freeKB);

    printf("\n");
    printf("Memory Details:\n");
    printf("1 KB = 1024 Bytes\n");
}


void drawMenu(int selected)
{
    int i;

    char *menu[] = {
        "System Information",
        "Memory Information",
        "About"
    };

    clearScreen();

    printf("\n\n");
    printf("========================================\n");
    printf("          PS TASK MANAGER\n");
    printf("========================================\n\n");

    printf("  MAIN MENU\n");
    printf("  --------------------------------------\n");

    for(i = 0; i < MENU_COUNT; i++)
    {
        if(i == selected)
            printf("  > %s\n", menu[i]);
        else
            printf("    %s\n", menu[i]);
    }

    printf("\n");
    printf("========================================\n");
    printf("  UP/DOWN : Navigate\n");
    printf("  ENTER   : Select\n");
    printf("  ESC     : Exit\n");
}

void openMenu(int selected)
{
    clearScreen();

    switch(selected)
    {
        case 0:
            printf("SYSTEM INFORMATION\n");
            printf("------------------\n");
            printf("Operating System : MS-DOS\n");
            printf("Architecture     : 16-bit x86\n");
            printf("Compiler         : Open Watcom 2.0\n");
            break;

        case 1:
            showMemoryInfo();
            break;

        case 2:
            printf("ABOUT PS TASK MANAGER\n");
            printf("---------------------\n");
            printf("Version   : 1.0 Development Build\n");
            printf("Developer : PSKINGxd\n");
            printf("\n");
            printf("A system information utility for DOS.\n");
            printf("\n");
            printf("Copyright (C) 2026 PSKINGxd.\n");
            printf("All rights reserved.\n");
            printf("\n");
            printf("Original source code: MIT License\n");
            printf("Third-party tools are excluded.\n");
            break;
    }

    printf("\nPress any key to return...");
    getch();
}

int main(void)
{
    int selected = 0;
    int key;

    while(1)
    {
        drawMenu(selected);

        key = getch();

        if(key == 0 || key == 224)
        {
            key = getch();

            if(key == 72 && selected > 0)
                selected--;

            if(key == 80 && selected < MENU_COUNT - 1)
                selected++;
        }
        else if(key == 13)
        {
            openMenu(selected);
        }
        else if(key == 27)
        {
            break;
        }
    }

    printf("\nGoodbye!\n");

    return 0;
}

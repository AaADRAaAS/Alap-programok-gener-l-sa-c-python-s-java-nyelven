#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define VERSION "1.0.0"

// A help menü kiíratása, az általad küldött kép alapján formázva
void print_help() {
    printf("-h, --help      show this help\n");
    printf("-v, --version   version info\n");
    printf("--stdout        don't create source file, print result to stdout\n\n");
    printf("Available templates:\n\n");
    printf("* c       - C source code [main.c]\n");
    printf("* java    - Java source code [Main.java]\n");
    printf("* py      - Python 3 source code [main.py]\n");
    printf("* sh      - Bash source code [main.sh]\n");
}

// Verzióinformáció kiíratása
void print_version() {
    printf("Boilerplate Generator v%s\n", VERSION);
}

// Ez a függvény felel a fájlok generálásáért vagy a stdout-ra történő kiírásért
void generate_template(const char* lang, bool use_stdout) {
    const char* filename = NULL;
    const char* content = NULL;

    // Alap sablonok meghatározása
    if (strcmp(lang, "c") == 0) {
        filename = "main.c";
        content = "#include <stdio.h>\n\nint main(int argc, char *argv[]) {\n    printf(\"Hello, World!\\n\");\n    return 0;\n}\n";
    } else if (strcmp(lang, "py") == 0) {
        filename = "main.py";
        content = "#!/usr/bin/env python3\n\ndef main():\n    print(\"Hello, World!\")\n\nif __name__ == \"__main__\":\n    main()\n";
    } else if (strcmp(lang, "java") == 0) {
        filename = "Main.java";
        content = "public class Main {\n    public static void main(String[] args) {\n        System.out.println(\"Hello, World!\");\n    }\n}\n";
    } else if (strcmp(lang, "sh") == 0) {
        filename = "main.sh";
        content = "#!/bin/bash\n\necho \"Hello, World!\"\n";
    } else {
        // Ha ismeretlen a kért nyelv
        fprintf(stderr, "Unknown template: %s\n", lang);
        return;
    }

    // Eldöntjük, hogy fájlba írunk, vagy a konzolra
    if (use_stdout) {
        printf("%s", content);
    } else {
        FILE *file = fopen(filename, "w");
        if (file == NULL) {
            perror("Hiba a fajl letrehozasakor");
            return;
        }
        fputs(content, file);
        fclose(file);
        printf("Created %s\n", filename);
    }
}

int main(int argc, char *argv[]) {
    bool use_stdout = false;
    char* templates_to_generate[20];
    int template_count = 0;

    // Ha paraméterek nélkül indítják, mutassuk meg a helpet
    if (argc == 1) {
        print_help();
        return 0;
    }

    // Argumentumok feldolgozása
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_help();
            return 0;
        } else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--version") == 0) {
            print_version();
            return 0;
        } else if (strcmp(argv[i], "--stdout") == 0) {
            use_stdout = true;
        } else {
            // Ami nem kapcsoló, azt sablon névként kezeljük
            if (template_count < 20) {
                templates_to_generate[template_count] = argv[i];
                template_count++;
            }
        }
    }

    // Ha nem adtak meg sablont, csak egy --stdout-ot, akkor nincs mit csinálni
    if (template_count == 0 && use_stdout) {
        fprintf(stderr, "Kerlek adj meg egy sablon nevet is (pl. c, py, java)!\n");
        return 1;
    }

    // Generáljuk le a kért sablonokat
    for (int i = 0; i < template_count; i++) {
        generate_template(templates_to_generate[i], use_stdout);
    }

    return 0;
}
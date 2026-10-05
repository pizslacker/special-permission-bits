/*
 * special-permission-bits.c
 * Copyright (C) k!M/pizslacker 2026
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

void print_file_perms(const char *filename, const char *message) {
    char command[256];
    printf("\n--- %s ---\n", message);
    // Using system() with ls to visually show the permission changes
    snprintf(command, sizeof(command), "ls -l %s", filename);
    system(command);
}

int main() {
    const char *filename = "demo_special_bits.txt";
    struct stat st;

    // 1. Create a dummy file
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Failed to create file");
        return EXIT_FAILURE;
    }
    fputs("Demonstrating Linux special bits.\n", fp);
    fclose(fp);

    // 2. Set standard initial permissions: rwxr-xr-x (0755)
    if (chmod(filename, S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH) < 0) {
        perror("Failed to set initial permissions");
        return EXIT_FAILURE;
    }
    print_file_perms(filename, "Initial permissions (0755)");

    // 3. Apply SetUID (S_ISUID) bit
    // SetUID changes the user execute bit ('x') to 's'
    if (stat(filename, &st) == 0) {
        chmod(filename, st.st_mode | S_ISUID);
        print_file_perms(filename, "After adding SetUID bit (S_ISUID)");
    }

    // 4. Apply SetGID (S_ISGID) bit
    // SetGID changes the group execute bit ('x') to 's'
    if (stat(filename, &st) == 0) {
        chmod(filename, st.st_mode | S_ISGID);
        print_file_perms(filename, "After adding SetGID bit (S_ISGID)");
    }

    // 5. Apply Sticky Bit (S_ISVTX)
    // Sticky bit changes the others execute bit ('x') to 't'
    if (stat(filename, &st) == 0) {
        chmod(filename, st.st_mode | S_ISVTX);
        print_file_perms(filename, "After adding Sticky bit (S_ISVTX)");
    }

    printf("\nDone. You can manually inspect the file using: ls -l %s\n", filename);
    
    // Optional: Uncomment the next line to clean up the file automatically
    // unlink(filename);

    return EXIT_SUCCESS;
}

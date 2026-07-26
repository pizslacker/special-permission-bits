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

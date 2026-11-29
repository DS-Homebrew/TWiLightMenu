// Opens files without libfat's folder search (~20 ms for a file late in a big folder).
// The folder listing records where each file starts; fatDirectFopen() opens a recorded
// file from there as a read-only FILE*, anything else falls back to fopen().
//
// Reads bypass libfat's write cache: only for files not being written (ROMs, box art).
// Relies on libfat 1.1.5 internals (see the copies in universal/arm9/include).
#pragma once

#include <stdio.h>
#include <dirent.h>

#ifdef __cplusplus
extern "C" {
#endif

// Starts recording the folder opened as dir. dirPath is the path given to opendir(),
// or NULL for ".".
void fatDirectBeginDir(const char *dirPath, DIR *dir);

// Call right *before* each readdir(dir).
void fatDirectNoteEntry(DIR *dir);

void fatDirectEndDir(void);

// Forgets everything recorded (call if a drive is remounted).
void fatDirectReset(void);

// Same as fopen(path, "rb").
FILE *fatDirectFopen(const char *path);

#ifdef __cplusplus
}
#endif

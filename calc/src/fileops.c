/* SnipeCalc - File Operations
 * Handles New, Open, Save operations
 */

#include "snipecalc.h"
#include <commdlg.h>
#include <string.h>

/* File dialog filters */
static const char file_filter[] = 
    "All Supported (*.csv;*.tsv;*.ods;*.fods;*.ots)\0*.csv;*.tsv;*.ods;*.fods;*.ots\0"
    "CSV Files (*.csv)\0*.csv\0"
    "TSV Files (*.tsv)\0*.tsv\0"
    "LibreOffice Calc (*.ods)\0*.ods\0"
    "Flat ODS (*.fods)\0*.fods\0"
    "ODS Template (*.ots)\0*.ots\0"
    "All Files (*.*)\0*.*\0"
    "\0";

/* New file */
void file_new(void)
{
    if (g_app->modified) {
        int result = MessageBox(g_app->hwnd_main,
            "Save changes to current file?",
            "SnipeCalc",
            MB_YESNOCANCEL | MB_ICONQUESTION);
        
        if (result == IDCANCEL) {
            return;
        }
        if (result == IDYES) {
            file_save();
        }
    }
    
    /* Clear grid */
    if (g_app->grid) {
        grid_destroy(g_app->grid);
    }
    g_app->grid = grid_create(26, 100);
    
    if (g_app->filename) {
        free(g_app->filename);
        g_app->filename = NULL;
    }
    
    g_app->modified = FALSE;
    g_app->current_col = 0;
    g_app->current_row = 0;
    
    SetWindowText(g_app->hwnd_main, "SnipeCalc - Windows 95 Edition");
    ui_redraw_grid(g_app->hwnd_grid, g_app->grid);
}

/* Open file */
void file_open(void)
{
    OPENFILENAME ofn;
    char filename[MAX_PATH] = "";
    
    if (g_app->modified) {
        int result = MessageBox(g_app->hwnd_main,
            "Save changes to current file?",
            "SnipeCalc",
            MB_YESNOCANCEL | MB_ICONQUESTION);
        
        if (result == IDCANCEL) {
            return;
        }
        if (result == IDYES) {
            file_save();
        }
    }
    
    memset(&ofn, 0, sizeof(OPENFILENAME));
    ofn.lStructSize = sizeof(OPENFILENAME);
    ofn.hwndOwner = g_app->hwnd_main;
    ofn.lpstrFilter = file_filter;
    ofn.lpstrFile = filename;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
    ofn.lpstrDefExt = "csv";
    
    if (GetOpenFileName(&ofn)) {
        /* Clear existing grid */
        if (g_app->grid) {
            grid_destroy(g_app->grid);
        }
        g_app->grid = grid_create(26, 100);
        
        /* Determine file type and load */
        BOOL loaded = FALSE;
        int len = strlen(filename);
        const char *ext = filename + len;
        
        /* Find extension */
        while (ext > filename && *ext != '.') {
            ext--;
        }
        
        if (*ext == '.') {
            ext++; /* Skip the dot */
            
            if (stricmp(ext, "ods") == 0 || stricmp(ext, "ots") == 0) {
                /* ODS or OTS file (same format) */
                loaded = ods_import(g_app->grid, filename);
            } else if (stricmp(ext, "fods") == 0) {
                /* Flat ODS file */
                loaded = fods_import(g_app->grid, filename);
            } else if (stricmp(ext, "tsv") == 0) {
                /* TSV file */
                loaded = tsv_load(g_app->grid, filename);
            } else {
                /* CSV file (default) */
                loaded = csv_load(g_app->grid, filename);
            }
        } else {
            /* No extension - try CSV */
            loaded = csv_load(g_app->grid, filename);
        }
        
        if (loaded) {
            if (g_app->filename) {
                free(g_app->filename);
            }
            g_app->filename = (char*)malloc(strlen(filename) + 1);
            strcpy(g_app->filename, filename);
            g_app->modified = FALSE;
            
            SetWindowText(g_app->hwnd_main, filename);
            ui_redraw_grid(g_app->hwnd_grid, g_app->grid);
        } else {
            MessageBox(g_app->hwnd_main,
                "Failed to open file. The file may be corrupted or in an unsupported format.",
                "SnipeCalc Error",
                MB_OK | MB_ICONERROR);
        }
    }
}

/* Save file */
void file_save(void)
{
    if (!g_app->filename) {
        file_save_as();
        return;
    }
    
    BOOL saved = FALSE;
    int len = strlen(g_app->filename);
    const char *ext = g_app->filename + len;
    
    /* Find extension */
    while (ext > g_app->filename && *ext != '.') {
        ext--;
    }
    
    if (*ext == '.') {
        ext++; /* Skip the dot */
        
        if (stricmp(ext, "tsv") == 0) {
            /* TSV file */
            saved = tsv_save(g_app->grid, g_app->filename, TRUE);
        } else if (stricmp(ext, "ods") == 0 || stricmp(ext, "ots") == 0) {
            /* ODS or OTS file */
            saved = ods_export(g_app->grid, g_app->filename);
        } else if (stricmp(ext, "fods") == 0) {
            /* FODS file */
            saved = fods_export(g_app->grid, g_app->filename);
        } else {
            /* CSV file (default) */
            saved = csv_save(g_app->grid, g_app->filename, TRUE);
        }
    } else {
        /* No extension - save as CSV */
        saved = csv_save(g_app->grid, g_app->filename, TRUE);
    }
    
    if (saved) {
        g_app->modified = FALSE;
    } else {
        MessageBox(g_app->hwnd_main,
            "Failed to save file.",
            "SnipeCalc Error",
            MB_OK | MB_ICONERROR);
    }
}

/* Save As */
void file_save_as(void)
{
    OPENFILENAME ofn;
    char filename[MAX_PATH] = "";
    
    if (g_app->filename) {
        strcpy(filename, g_app->filename);
    }
    
    memset(&ofn, 0, sizeof(OPENFILENAME));
    ofn.lStructSize = sizeof(OPENFILENAME);
    ofn.hwndOwner = g_app->hwnd_main;
    ofn.lpstrFilter = file_filter;
    ofn.lpstrFile = filename;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;
    ofn.lpstrDefExt = "csv";
    
    if (GetSaveFileName(&ofn)) {
        BOOL saved = FALSE;
        int len = strlen(filename);
        const char *ext = filename + len;
        
        /* Find extension */
        while (ext > filename && *ext != '.') {
            ext--;
        }
        
        if (*ext == '.') {
            ext++; /* Skip the dot */
            
            if (stricmp(ext, "tsv") == 0) {
                /* TSV file */
                saved = tsv_save(g_app->grid, filename, TRUE);
            } else if (stricmp(ext, "ods") == 0 || stricmp(ext, "ots") == 0) {
                /* ODS or OTS file */
                saved = ods_export(g_app->grid, filename);
            } else if (stricmp(ext, "fods") == 0) {
                /* FODS file */
                saved = fods_export(g_app->grid, filename);
            } else {
                /* CSV file (default) */
                saved = csv_save(g_app->grid, filename, TRUE);
            }
        } else {
            /* No extension - save as CSV */
            saved = csv_save(g_app->grid, filename, TRUE);
        }
        
        if (saved) {
            if (g_app->filename) {
                free(g_app->filename);
            }
            g_app->filename = (char*)malloc(strlen(filename) + 1);
            strcpy(g_app->filename, filename);
            g_app->modified = FALSE;
            SetWindowText(g_app->hwnd_main, filename);
        } else {
            MessageBox(g_app->hwnd_main,
                "Failed to save file.",
                "SnipeCalc Error",
                MB_OK | MB_ICONERROR);
        }
    }
}

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <direct.h>

#define SOURCE_FOLDER "C:\\Users\\TESLA ELECTRONICs\\Desktop\\Downlaods"

void createFolder(const char *folder)
{
	char path[MAX_PATH];
	
	sprintf(path, "%s\\%s", SOURCE_FOLDER, folder);
	
    _mkdir(path);
}

void moveFile(const char *filename, const char *folder)
{
    char oldPath[MAX_PATH];
    char newPath[MAX_PATH];

    sprintf(oldPath,"%s\\%s",SOURCE_FOLDER,filename);
    sprintf(newPath,"%s\\%s\\%s",SOURCE_FOLDER,folder,filename);

    MoveFile(oldPath,newPath);
}

const char* getFolder(const char *filename)
{
    const char *ext=strrchr(filename,'.');

    if(ext==NULL)
        return "Others";

    if(strcmp(ext,".jpg")==0 ||
       strcmp(ext,".jpeg")==0 ||
       strcmp(ext,".png")==0)
        return "Images";

    if(strcmp(ext,".mp3")==0)
        return "Music";

    if(strcmp(ext,".mp4")==0)
        return "Videos";

    if(strcmp(ext,".pdf")==0 ||
       strcmp(ext,".doc")==0 ||
       strcmp(ext,".docx")==0 ||
       strcmp(ext,".txt")==0)
        return "Documents";

    return "Others";
}

void organizeFiles()
{
    WIN32_FIND_DATA file;
    HANDLE hFind;

    char searchPath[MAX_PATH];

    sprintf(searchPath,"%s\\*.*",SOURCE_FOLDER);

    hFind=FindFirstFile(searchPath,&file);

    if(hFind==INVALID_HANDLE_VALUE)
    {
        printf("Folder not found.\n");
        return;
    }

    do
    {
        if(!(file.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
        {
            const char *folder=getFolder(file.cFileName);

            createFolder(folder);

            moveFile(file.cFileName,folder);

            printf("%s --> %s\n",file.cFileName,folder);
        }

    }while(FindNextFile(hFind,&file));

    FindClose(hFind);
}

int main()
{
    while(1)
    {
        
        printf(" SMART FILE ORGANIZER\n");
        printf("==============================\n\n");

        organizeFiles();

        printf("\nWaiting 2 hours...\n");

        Sleep(7200000);

    }

    return 0;
}
#ifndef __FILE_RETARGET_H
#define __FILE_RETARGET_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdlib.h>

#ifdef __ICCARM__
  
#include <yfuns.h>
#include <LowLevelIOInterface.h>
  
#endif
  
#include "ff.h"  
//#include "uart_communicate.h"
#include <stdio.h>
  
  
/** Standard Input File Descriptor */
#define         STDIN_HANDLE            (0U)
/** Standard Output File Descriptor */
#define         STDOUT_HANDLE           (1U)
/** Standard Error File Descriptor */
#define         STDERR_HANDLE           (2U)
/** Custom App Task File Descriptor */
#define         APPOUT_HANDLE           (3U)

   
  
#if defined __ICCARM__

#define         FILE_RDONLY             _LLIO_RDONLY
#define         FILE_WRONLY             _LLIO_WRONLY
#define         FILE_RDWR               _LLIO_RDWR
#define         FILE_APPEND             _LLIO_APPEND
#define         FILE_CREAT              _LLIO_CREAT
#define         FILE_TRUNC              _LLIO_TRUNC
#define         FILE_EXCL               _LLIO_EXCL
#define         FILE_RDWRMASK           _LLIO_RDWRMASK
  
#endif


  
#define FILEHANDLE_EMPTY_SLOT                   (-1)
#define FILEHANDLE_ALLOCATED_NOT_IN_USED        (-2)
  
// #define FILEHANDLE_FATFS_OFFSET                 (3)
#define FILEHANDLE_MAX                          (30)
#define FILEHANDLE_MAX_NAME_LEN                 (255)


#define VOLUME_LABEL_EXT_FLASH0 "EXT_FLASH0"


#define APP_OUTPUT_VIRTUAL_PATH "/APP_OUTPUT_VIRTUAL_PATH"
#define APP_OUTPUT_VIRTUAL_PATH_LEN (strlen(APP_OUTPUT_VIRTUAL_PATH) + 10)

/**
 * Structure containing all the file details.
 */
typedef struct FILEHANDLE
{
  
  int Fd;                   /** Stores the allocated File descriptor value */
  int CurrentPos;           /** Current position of the file pointer in the file. */
  int Flags;                /** File access mode.*/
  FIL *FatFsPtr;            /** File pointer */
  char *FilePath;           /** File name or path */
  
}filehandle_t;


int write_dat_to_stdin(const char *dat, int len);
int read_dat_from_stdout(char *dat, int len);
int read_dat_from_stderr(char *dat, int len);
int write_dat_to_appout(int app_id, const char *dat, int len);
int read_dat_from_appout(int app_id, char *dat, int len);

/**
 * FILEHANDLE structure operation function
 */

//init filehandle
void fh_init(void);

//find available filehandle slot 
int fh_find_available_slot(int filedec);

//set the file open mode
int fh_set_openmode(int* flagptr , int* fatfsptr);

//get the filehandle or open a file
int fh_validate(const char *filename , int *flagptr , int *fatfsptr,int *slotnum);

//find the file with name
int fh_find_handle(const char *pathname);



//for fopen fclose fread fseek call back(retaget file operation to fatfs filesystem)
#ifdef __ICCARM__

#define file_open()     int __open(const char * filename, int openmode)

#define file_close()    int __close(int handle)

#define file_read()     size_t __read(int handle, unsigned char * buffer, size_t size)

#define file_getc()     int fgetc(FILE *stream)

#define file_write()    size_t __write(int handle, const unsigned char * buffer, size_t size)

#define file_lseek()    long __lseek(int handle, long offset, int whence)

#define file_rename()   int rename(const char *oldpath, const char *newpath)

#define file_remove()   int remove(const char * filepath)

//#elif defined __CC_ARM
//
//#define file_open()     FILEHANDLE _sys_open(const char  *filename, int openmode)
//
//#define file_close()    int _sys_close(FILEHANDLE handle)
//
//#define file_read()     int _sys_read(FILEHANDLE handle, U8 *buffer, U32 size, int mode)
//
//#define file_write()    int _sys_write(FILEHANDLE handle, const U8 *buffer, U32 size, int mode)
//
//#define file_lseek()    int _sys_seek(FILEHANDLE handle, long offset)
//
//#define file_rename()   int rename(const char *oldpath, const char *newpath)
//
//#define file_remove()   int remove(const char *filepath)

#endif

/*for init the fatfs and filehandle management*/
int fatfs_sysinit(int app_num);
int fatfs_format(int drive_id);

#ifdef __cplusplus
}
#endif

#endif

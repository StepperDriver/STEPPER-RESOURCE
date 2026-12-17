#include "file_retarget.h"
#include <string.h>
#include "lm_thread.h"
#include "software_reset.h"

#define DATA_STREAM_BASE_LEN   1024

#define DATA_LOSS_FLAG_STR "...\n"

FATFS            FsObject;
uint8_t          FsBuffer[FF_MAX_SS];
filehandle_t     FileHandle[FILEHANDLE_MAX] = {{0}};

static struct mtx s_file_mutex;
static StreamBufferHandle_t stdin_stream;
static StreamBufferHandle_t stdout_stream;
static StreamBufferHandle_t stderr_stream;
static int s_app_num;
static StreamBufferHandle_t *appout_stream_list;

bool s_term_app_check = false;

int fatfs_sysinit(int app_num)
{
    int ret = 0;

    s_app_num = app_num;

    // Create mutex
    mtx_init(&s_file_mutex, NULL, MUTEX_TYPE_BINARY, 0);
    mtx_lock(&s_file_mutex);
    
    //Init filehandle
    fh_init();
    
    ret = f_mount(&FsObject, "0:", 1);
    if(ret == FR_NO_FILESYSTEM)
    {
        // ret = f_mount(NULL, "0:", 1);
        ret = f_mkfs("0:", NULL, FsBuffer, sizeof(FsBuffer)); 
        ret = f_mount(&FsObject, "0:", 1);
        f_setlabel(VOLUME_LABEL_EXT_FLASH0);
    }
    
    stdin_stream = xStreamBufferCreate(DATA_STREAM_BASE_LEN, 1);
    stdout_stream = xStreamBufferCreate(DATA_STREAM_BASE_LEN * 2, 1);
    stderr_stream = xStreamBufferCreate(DATA_STREAM_BASE_LEN * 2, 1);
    
    appout_stream_list = malloc(sizeof(StreamBufferHandle_t) * s_app_num);
    for (int i = 0; i < s_app_num; i++)
    {
        appout_stream_list[i] = xStreamBufferCreate(DATA_STREAM_BASE_LEN * 2, 1);
    }
    
    mtx_unlock(&s_file_mutex);
    return ret;
}

int fatfs_format(int drive_id)
{
    int ret = 0;
    char drive_path[8];

    mtx_lock(&s_file_mutex);

    snprintf(drive_path, sizeof(drive_path), "%d:", drive_id);

    ret = f_mount(NULL, drive_path, 1);
    ret = f_mkfs(drive_path, NULL, FsBuffer, sizeof(FsBuffer)); 
    ret = f_mount(&FsObject, drive_path, 1);

    // 此处立即复位芯片，以免后续代码执行出错
    soft_reset_sys();

    mtx_unlock(&s_file_mutex);
    return ret;
}

int write_dat_to_stdin(const char *dat, int len)
{
    return xStreamBufferSend(stdin_stream, dat, len, 0);
}

int read_dat_from_stdout(char *dat, int len)
{
    return xStreamBufferReceive(stdout_stream, dat, len, 0);
}

int read_dat_from_stderr(char *dat, int len)
{
    return xStreamBufferReceive(stderr_stream, dat, len, 0);
}

int write_dat_to_appout(int app_id, const char *dat, int len)
{
    // return xStreamBufferSend(appout_stream_list[app_id], dat, len, 0);
    
    StreamBufferHandle_t appout_stream = appout_stream_list[app_id];
    if (xStreamBufferSpacesAvailable(appout_stream) < len)
    {
        // 缓存区空间不足，则清空缓存区，并写入DATA_LOSS_FLAG_STR字符串，表示缓存区数据已丢失
        xStreamBufferReset(appout_stream);
        xStreamBufferSend(appout_stream, DATA_LOSS_FLAG_STR, strlen(DATA_LOSS_FLAG_STR), 0);
    }
    return xStreamBufferSend(appout_stream, dat, len, 0);
}

int read_dat_from_appout(int app_id, char *dat, int len)
{
    return xStreamBufferReceive(appout_stream_list[app_id], dat, len, 0);
}

/*
 * Function to init file handle 
 */
void fh_init(void)
{
  
    int8_t slot;
    /* Initialize Handle in the FileHandle Structure to -1*/
    for (slot=0; slot < FILEHANDLE_MAX; slot++)
    {
        FileHandle[slot].Fd = -1;
    }  
    
    /* Preserve the 0th, 1th and 2nd File Handles for Standard I/O and Error.*/
    FileHandle[0].Fd = STDIN_HANDLE;
    FileHandle[0].Flags = _LLIO_RDWR;
    FileHandle[1].Fd = STDOUT_HANDLE;
    FileHandle[1].Flags = _LLIO_RDWR;
    FileHandle[2].Fd = STDERR_HANDLE; 
    FileHandle[2].Flags = _LLIO_RDWR;

    for (int i = 0; i < s_app_num; i++)
    {
        FileHandle[3 + i].FilePath = malloc(APP_OUTPUT_VIRTUAL_PATH_LEN);
        snprintf(FileHandle[3 + i].FilePath, APP_OUTPUT_VIRTUAL_PATH_LEN, APP_OUTPUT_VIRTUAL_PATH "%d", i);
        FileHandle[3 + i].Fd = APPOUT_HANDLE + i;
        FileHandle[3 + i].Flags = _LLIO_RDWR;
        FileHandle[3 + i].CurrentPos = 0; // 这里用于记录是否返回句柄号，不为0则已返回，当所有appout的句柄都返回后将终止返回检查
    }
    
}



/*
 * Function to find whether the file is already opened and also assign a slot
 * for any new file to open.
 */
int fh_find_available_slot(int filedec)
{
    static int slot = 0;
    static int last_alloc_filehandle = -1;
    
    int16_t localslot;
    
    /*Check if the filhandle is the last alloced */
    if(filedec != -1 && filedec == last_alloc_filehandle)
    {
        localslot = slot;
    }
    else
    {
        for(slot = 0; slot < FILEHANDLE_MAX;slot++)
        {
            if(FileHandle[slot].Fd == filedec)
            {
                if(filedec == FILEHANDLE_EMPTY_SLOT)
                {
                    /* Set the allocated slot value from free to allocated state so that the other tasks cannot use it.*/
                    FileHandle[slot].Fd = FILEHANDLE_ALLOCATED_NOT_IN_USED;
                }
                break;
            }
        }
    }
    /* Local copy of the allocated slot. */
    localslot = slot;
    
    /* Save the last Allocated File Handle.*/
    last_alloc_filehandle = filedec; 
    
    return localslot;
  
}

int fh_find_handle(const char *pathname)
{
    int slot = 0;
    const char *path_temp;
    
    for(slot = 0; slot < FILEHANDLE_MAX;slot++)
    {
        /*compare the file name in the whole arry*/
        path_temp = FileHandle[slot].FilePath;
        if(path_temp != NULL && strcmp(path_temp , pathname) == 0)
        {
            return slot;
        }

    }
    
    /*the file is not opening*/
    return -1;
      
}

/*
 * Function to set the file open mode in fatfs file system
 */
int fh_set_openmode(int* flagptr , int* fatfsptr)
{
//    bool roflag = false;
//    int16_t ret = 0;
    
    *fatfsptr = 0;
    
#if 0  
//    if((*flagptr) == FILE_APPEND)
//    {
//        *flagptr &= ~FILE_TRUNC;
//    }
//    
//    
//    if((((*flagptr) & (FILE_TRUNC | FILE_CREAT)) == \
//      (FILE_TRUNC | FILE_CREAT)) && ((*flagptr) |(FILE_RDWR | FILE_WRONLY)))
//    {
//        *fatfsptr = FA_CREATE_ALWAYS;
//    }
//    else if (((*flagptr) & (FILE_EXCL | FILE_CREAT)) == (FILE_EXCL | FILE_CREAT))
//    {
//        *fatfsptr = FA_OPEN_EXISTING;
//    }
//    else if(((*flagptr) & FILE_CREAT) == FILE_CREAT)
//    {
//        *fatfsptr = FA_OPEN_ALWAYS;
//    }
//    else if(((*flagptr) == FILE_RDONLY) || ((*flagptr) == FILE_WRONLY) ||((*flagptr) == FILE_RDWR))
//    {
//        *fatfsptr = FA_OPEN_EXISTING;
//    }
//    else
//    {
//        roflag = true;
//        ret = -1;
//    }
//    
//    if(roflag == false)
//    {
//        if(((*flagptr) & FILE_RDWRMASK) == FILE_RDONLY)
//        {
//            *fatfsptr |= FILE_RDONLY;
//        }
//        else if(((*flagptr) & FILE_RDWRMASK) == FILE_WRONLY)
//        {
//            *fatfsptr |= FILE_WRONLY;
//        }
//        else if(((*flagptr) & FILE_RDWRMASK) == FILE_RDWR)
//        {
//            *fatfsptr |= (FILE_RDONLY | FILE_WRONLY);
//        }
//    }
//    else
//    {
//        ret = -1;
//    }
//  
#endif    

    if ((*flagptr) & FILE_CREAT)
    {
        /* Create a file if it doesn't exists. */

       /* Check what we should do with it if it exists. */
        if ((*flagptr) & FILE_APPEND)
        {
         /* Append to the existing file. */
            (*fatfsptr) |= FA_OPEN_APPEND; 
        }

        if ((*flagptr) & FILE_TRUNC)
        {
            /* Truncate the existsing file. */
            (*fatfsptr) |= FA_CREATE_ALWAYS;
        }
    }

#if 0
//  if ((*flagptr) & _LLIO_TEXT)
//  {
//    /* The file should be opened in text form. */
//  }
//  else
//  {
//    /* The file should be opened in binary form. */
//  }
#endif

    switch ((*flagptr) & FILE_RDWRMASK)
    {
        case _LLIO_RDONLY:
            /* The file should be opened for read only. */
            (*fatfsptr) |= FA_READ;
            break;

        case _LLIO_WRONLY:
            /* The file should be opened for write only. */
            (*fatfsptr) |= (FA_WRITE);
            break;

        case _LLIO_RDWR:
            /* The file should be opened for both reads and writes. */
            (*fatfsptr) |= (FA_READ | FA_WRITE);
            break;

        default:
            return -1;
    }
    return 0;
}


int fh_validate(const char *filename , int *flagptr , int *fatfsptr,int *slotnum)
{
    int slot;
    int ret = 0;
    int pathlen;

    if (s_term_app_check == false)
    {
        for (int i = 0; i < s_app_num; i++)
        {
            if (strcmp(FileHandle[3 + i].FilePath, filename) == 0)
            {
                *slotnum = FileHandle[3 + i].Fd;    
                FileHandle[3 + i].CurrentPos = 1;
                
                // 判断是否终止检查逻辑
                for (i = 0; i < s_app_num; i++)
                {
                    if (FileHandle[3 + i].CurrentPos == 0)
                    {
                        break;
                    }
                }
                if (i == s_app_num)
                {
                    s_term_app_check = true;
                }

                return 1;
            }
        }

    }
    
    /*find the available slot to open file*/
    slot = fh_find_available_slot(FILEHANDLE_EMPTY_SLOT);
    
    if(slot == FILEHANDLE_MAX)
    {
        //open file max
        return -1;
    }
    else
    {
        //set the empty slot
        *slotnum = slot;
        pathlen = strlen(filename);
        if(!(pathlen > FILEHANDLE_MAX_NAME_LEN))
        {
            ret = fh_set_openmode(flagptr,fatfsptr);
            if(ret != 0)
            {
                return ret;
            }
            else
            {
                //malloc the memory for store file path
                FileHandle[slot].FilePath = (char*)malloc(pathlen+1);
                if(FileHandle[slot].FilePath == NULL)
                {
                    return -1;
                }
                else
                {
                    strcpy(FileHandle[slot].FilePath , filename);
                }
                
                if(FileHandle[slot].FatFsPtr == NULL)
                {
                    FileHandle[slot].FatFsPtr = (FIL*)calloc(1,sizeof(FIL));
                }
                
                if(FileHandle[slot].FatFsPtr == NULL)
                {
                    return -1;
                }
            }  
        }
    }
    
    return ret;
    
}


file_open()
{
    FRESULT fr;
    int ret = 0;
    int filedec = -1;
    int slotnum;
    int  fatfsflag = 0;
    int32_t size;
    
    mtx_lock(&s_file_mutex);
    
    ret = fh_validate(filename ,&openmode,&fatfsflag,&slotnum);
    
    if(ret == 0)
    {
        fr = f_open(FileHandle[slotnum].FatFsPtr,filename,(uint8_t)fatfsflag);
        if(fr != FR_OK)
        {
            filedec = -1;
        }
        else
        {
//            filedec = slotnum + FILEHANDLE_FATFS_OFFSET;
            filedec = slotnum;
            FileHandle[slotnum].Flags = openmode;
            FileHandle[slotnum].CurrentPos = 0; 
            
            if(openmode & FILE_APPEND)
            {
                size = f_size(FileHandle[slotnum].FatFsPtr);
                fr = f_lseek(FileHandle[slotnum].FatFsPtr,size); 
                if(fr != FR_OK)
                {
                    filedec = -1;
                }
                else
                {
                    FileHandle[slotnum].CurrentPos = f_tell(FileHandle[slotnum].FatFsPtr);
                }
            }    
        }
    }
    else if (ret == 1)
    {
        filedec = slotnum;
    }
    
    FileHandle[slotnum].Fd = filedec;
        
    ret = filedec;
    if((filedec < 0) && (FileHandle[slotnum].FatFsPtr != NULL))
    {
        free((void *)FileHandle[slotnum].FatFsPtr);
        free((void *)FileHandle[slotnum].FilePath);
           
        FileHandle[slotnum].FatFsPtr = NULL;
        FileHandle[slotnum].FilePath = NULL;    
    }
        
    
    mtx_unlock(&s_file_mutex);
    return ret; 
}


file_close()
{
    
    int slot;
    FRESULT fr;
    int ret = 0; 
    
    mtx_lock(&s_file_mutex);
    
    do{
        /*find the filehandle*/
        slot = fh_find_available_slot(handle);
    
        if(slot == FILEHANDLE_MAX)
        {
            ret = -1;
            break; 
        }
        
        if(FileHandle[slot].FatFsPtr != NULL)
        {
            /*close the file*/
            fr = f_close(FileHandle[slot].FatFsPtr);
            
            /*free the pointer*/
            free((void *)FileHandle[slot].FatFsPtr);
            free((void *)FileHandle[slot].FilePath);
          
            ret = (fr == FR_OK) ? (0) :(-1);
        }
        
        //update filehandle
        FileHandle[slot].FatFsPtr   = NULL;
        FileHandle[slot].FilePath   = NULL;          
        FileHandle[slot].CurrentPos = 0;
        FileHandle[slot].Flags      = 0;
        FileHandle[slot].Fd         = -1;
        
    }while(0);
    
    mtx_unlock(&s_file_mutex);
    return ret;
}


file_read()
{
    
    int slotnum;
    int byteread   = 0;
    int byteunread = -1;
    FRESULT fr;
    
    mtx_lock(&s_file_mutex);
    
    /* Find the Slot number occupied by the file to read from.*/
    slotnum = fh_find_available_slot(handle);
    
    if((slotnum == FILEHANDLE_MAX) || ((FileHandle[slotnum].Flags & 0x00000003) == FILE_WRONLY))
    {
        byteread = -1;
    }
    else
    {
      /* Switch as per the file descriptor.*/
        switch (handle)
        {
            case STDIN_HANDLE:
                /*get char from IO device*/
//                 for(byteread = 0 ; byteread < size ; byteread++)
//                 {
// //                    buffer[byteread] = IoGetChar();
//                 }
                byteread = xStreamBufferReceive(stdin_stream, buffer, size, 0);
                mtx_unlock(&s_file_mutex);
                if (byteread == 0)
                {
                    return -1;
                }
                return byteread;
                
            case STDOUT_HANDLE:
                byteread = xStreamBufferReceive(stdout_stream, buffer, size, 0);
                mtx_unlock(&s_file_mutex);
                if (byteread == 0)
                {
                    return -1;
                }
                return byteread;

            case STDERR_HANDLE:
                byteread = xStreamBufferReceive(stderr_stream, buffer, size, 0);
                mtx_unlock(&s_file_mutex);
                if (byteread == 0)
                {
                    return -1;
                }
                return byteread;

            default:
                if (handle < APPOUT_HANDLE + s_app_num)
                {             
                    byteread = xStreamBufferReceive(appout_stream_list[handle - APPOUT_HANDLE], buffer, size, 0);
                    mtx_unlock(&s_file_mutex);
                    if (byteread == 0)
                    {
                        return -1;
                    }
                    return byteread;
                }
                
                /*get data from file*/
                if(FileHandle[slotnum].FatFsPtr != NULL)
                {
                    fr = f_read(FileHandle[slotnum].FatFsPtr,buffer,size,(UINT *)&byteread);
                    if(fr == FR_OK)
                    {
                        byteunread = (int)size - byteread;
                    }
                    else
                    {
                        byteread = -1;
                    }
                } 
                
                break;
        }
        if(byteunread < 0)
        {
            byteread = -1;
        }
        else
        {
            FileHandle[slotnum].CurrentPos += ((int)size - byteunread);
        }
      
    }

    mtx_unlock(&s_file_mutex);
    return byteread;
}

file_getc()
{
  
    char ch;
    
    fread(&ch , sizeof(char) , 1 , stream);
    
    return ch;
}

file_write()
{
    int slotnum;
    int bytewrite   = 0;
    int byteunwrite = -1;
    FRESULT fr;
    
    mtx_lock(&s_file_mutex);

    /* Find the Slot number occupied by the file to read from.*/
    slotnum = fh_find_available_slot(handle);
    
    if((slotnum == FILEHANDLE_MAX) || ((FileHandle[slotnum].Flags & 0x00000003) == FILE_RDONLY))
    {
        bytewrite = -1;
    }
    else
    {
        if (buffer == 0 && size == 0)
        {
            /*
             * This means that we should flush internal buffers.  Since we
             * don't we just return.  (Remember, "handle" == -1 means that all
             * handles should be flushed.)
             */
            mtx_unlock(&s_file_mutex);
            return 0;
        }
        /* Switch as per the file descriptor.*/
        switch (handle)
        {
            case STDIN_HANDLE:
                bytewrite = xStreamBufferSend(stdin_stream, buffer, size, 0);
                mtx_unlock(&s_file_mutex);
                return (size_t)bytewrite; 

            case STDOUT_HANDLE:
                /*send data through io port*/
//                 for (bytewrite = 0; bytewrite < size; bytewrite++)
//                 {
//                     /* Writing in buffer converting linefeed code */
//                     if ('\n' == *(buffer + bytewrite))
//                     {
//                         if (0 == bytewrite)
//                         {
// //                            IoPutChar('\r');
//                         }
//                         else
//                         {
//                             if (*(buffer + bytewrite - 1) != '\r')
//                             {
// //                                IoPutChar('\r');
//                             }
//                         }
// //                        IoPutChar('\n');
//                     }
//                     else
//                     {
// //                        IoPutChar(*(buffer + bytewrite));
//                     }
//                 }
                if (xStreamBufferSpacesAvailable(stdout_stream) < size)
                {
                    // 缓存区空间不足，则清空缓存区，并写入DATA_LOSS_FLAG_STR字符串，表示缓存区数据已丢失
                    xStreamBufferReset(stdout_stream);
                    xStreamBufferSend(stdout_stream, DATA_LOSS_FLAG_STR, strlen(DATA_LOSS_FLAG_STR), 0);
                }
                bytewrite = xStreamBufferSend(stdout_stream, buffer, size, 0);
                mtx_unlock(&s_file_mutex);
                // if (bytewrite != size)
                // {
                //     return bytewrite;
                // }
                return (size_t)bytewrite; 
            
            case STDERR_HANDLE:
                if (xStreamBufferSpacesAvailable(stderr_stream) < size)
                {
                    // 缓存区空间不足，则清空缓存区，并写入DATA_LOSS_FLAG_STR字符串，表示缓存区数据已丢失
                    xStreamBufferReset(stderr_stream);
                    xStreamBufferSend(stderr_stream, DATA_LOSS_FLAG_STR, strlen(DATA_LOSS_FLAG_STR), 0);
                }
                bytewrite = xStreamBufferSend(stderr_stream, buffer, size, 0);
                mtx_unlock(&s_file_mutex);
                return (size_t)bytewrite; 

            
            default:
                if (handle < APPOUT_HANDLE + s_app_num)
                {
                    StreamBufferHandle_t appout_stream = appout_stream_list[handle - APPOUT_HANDLE];
                    if (xStreamBufferSpacesAvailable(appout_stream) < size)
                    {
                        // 缓存区空间不足，则清空缓存区，并写入DATA_LOSS_FLAG_STR字符串，表示缓存区数据已丢失
                        xStreamBufferReset(appout_stream);
                        xStreamBufferSend(appout_stream, DATA_LOSS_FLAG_STR, strlen(DATA_LOSS_FLAG_STR), 0);
                    }
                    bytewrite = xStreamBufferSend(appout_stream, buffer, size, 0);
                    mtx_unlock(&s_file_mutex);
                    return (size_t)bytewrite; 
                }

                /*write data to file*/
                if(FileHandle[slotnum].FatFsPtr != NULL)
                {
                    fr = f_write(FileHandle[slotnum].FatFsPtr , buffer , size , (UINT*)&bytewrite);
                    if(fr == FR_OK)
                    {
                        byteunwrite = (int)size - bytewrite;
                    }
                    else
                    {
                        bytewrite = -1;
                    }
                    // 刷新文件系统缓存，但每次调用会影响效率
                    f_sync(FileHandle[slotnum].FatFsPtr);
                }
                
                break;
        }
        
        
        if((byteunwrite == -1) || (byteunwrite == (int)size))
        {
            bytewrite = -1;
        }
        else
        {
            FileHandle[slotnum].CurrentPos += ((int)size - byteunwrite);
        }
    }
    
    mtx_unlock(&s_file_mutex);
    return bytewrite;
}


file_lseek()
{
    FRESULT fr;
    int32_t size;
    int slotnum;

    mtx_lock(&s_file_mutex);
    
    /* Find the Slot number occupied by the file to read from.*/
    slotnum = fh_find_available_slot(handle);
    
//    if((slotnum == FILEHANDLE_MAX) || ((FileHandle[slotnum].Flags & FILE_WRONLY) != 0))
    if(slotnum == FILEHANDLE_MAX)
    {
        mtx_unlock(&s_file_mutex);
        return -1;
    }
    else
    {
        /* 0 1 2 and default position is the file start*/
        switch(whence)
        {
            case SEEK_SET:
          
                size = f_size(FileHandle[slotnum].FatFsPtr) - offset;
                size = (size < 0) ? size : offset; 
          
                fr = f_lseek(FileHandle[slotnum].FatFsPtr , size);
          
                break;
            case SEEK_CUR:
                
                size = FileHandle[slotnum].CurrentPos + offset;
                
                if(size > f_size(FileHandle[slotnum].FatFsPtr))
                {
                    size = f_size(FileHandle[slotnum].FatFsPtr);
                }
                
                if(size < 0)
                {
                   size = 0;
                }
          
                fr = f_lseek(FileHandle[slotnum].FatFsPtr , size);
          
                break;
            case SEEK_END:
          
                size = f_size(FileHandle[slotnum].FatFsPtr) - offset;
                size = (size < 0) ? 0 : size; 
          
                fr = f_lseek(FileHandle[slotnum].FatFsPtr , size);
          
                break;
          
            default:
                fr = f_lseek(FileHandle[slotnum].FatFsPtr , 0);
                break;
          
        }
    }
    
    if(fr == FR_OK)
    {
        FileHandle[slotnum].CurrentPos = size;
        
        mtx_unlock(&s_file_mutex);
        return f_tell(FileHandle[slotnum].FatFsPtr);
    }
    else
    {
        mtx_unlock(&s_file_mutex);
        return -1;
    }

//    mtx_unlock(&s_file_mutex);
//    return 0;
  
}


file_rename()
{
    FRESULT fr;
    int slotnum;
    
    mtx_lock(&s_file_mutex);

    /* Find the Slot number occupied by the file.*/
    slotnum = fh_find_handle(oldpath);
    
    /*The file is not opening*/
    if(slotnum == -1)
    {
        /*rename the file*/
        fr = f_rename(oldpath , newpath);
        
        if(fr ==FR_OK)
        {
            mtx_unlock(&s_file_mutex);
            return fr;
        }
    }
    
    mtx_unlock(&s_file_mutex);
    return -1;
}


file_remove()
{
    FRESULT fr;
    int slotnum;
    
    mtx_lock(&s_file_mutex);

    /* Find the Slot number occupied by the file.*/
    slotnum = fh_find_handle(filepath);
    
    /*The file is not opening*/
    if(slotnum == -1)
    {
        /*remove the file*/
        fr = f_unlink(filepath);
        
        if(fr == FR_OK || fr == FR_NO_FILE)
        {
            mtx_unlock(&s_file_mutex);
            return fr;
        }
    }
    
    mtx_unlock(&s_file_mutex);
    return -1; 
  
}







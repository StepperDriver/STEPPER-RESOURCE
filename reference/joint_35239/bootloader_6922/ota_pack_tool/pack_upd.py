import sys, getopt
import os
import struct
import ctypes
import binascii
import hashlib 
import zlib
import calendar
import time

from gmssl import sm3, func

# #define GROUPSPLIT_BLOCKSIZE           (512)

# #define GROUPSPLIT_MAGIC_0    0x48504D2DUL /* HPM- */
# #define GROUPSPLIT_MAGIC_1    0x9E5D5157UL /* Randomly selected */
# #define GROUPSPLIT_END       0x48454E44UL /* HEND */

# typedef struct
# {
#     uint32_t magic0;
#     uint32_t magic1;
#     uint32_t index;
#     uint32_t datasize;
#     uint8_t data[492];
#     uint32_t magicend;
# } hpm_groupsplit_pack_t;

#define HPM_APP_HASH_DATA_MAXSIZE   (64)

#define HPM_APP_FILE_FLAG_MAGIC   (0xbeaf5aa5)
#define HPM_APP_FILE_TOUCH_ID     (0xa5a55a5a)

# typedef enum
# {
#     HPM_APP1   = 0,
#     HPM_APP2,
#     HPM_APPMAX
# } HPM_APP_INDEX;


# /*hpm app header structure*/
# typedef struct
# {
#     uint32_t magic;
#     uint32_t touchid;
#     uint32_t device;
#     uint32_t len;
#     uint32_t version;
#     uint8_t type;
#     uint8_t hash_enable;
#     uint8_t pwr_hash;
#     uint8_t hash_type;
#     uint32_t reserved;
#     uint8_t hash_data[HPM_APP_HASH_DATA_MAXSIZE];
# } hpm_app_header_t;

HPM_USB_DEVICE_FILE_NAME = "usb_device_update.upd"

GROUPSPLIT_BLOCKSIZE    =       (512)

GROUPSPLIT_MAGIC_0      =  0x48504D2D #/* HPM- */
GROUPSPLIT_MAGIC_1      =  0x9E5D5157 #/* Randomly selected */
GROUPSPLIT_END          =  0x48454E44  #/* HEND */


def convert_to_usbupd(file_content):
    global familyid
    datapadding = b""
    while len(datapadding) < 512 - 492 - 16 - 4:
        datapadding += b"\x00\x00\x00\x00"
    numblocks = (len(file_content) + 491) // 492
    outp = []
    for blockno in range(numblocks):
        ptr = 492 * blockno
        chunk = file_content[ptr:ptr + 492]
        hd = struct.pack(b"<IIII",
            GROUPSPLIT_MAGIC_0, GROUPSPLIT_MAGIC_1, blockno, len(chunk))
        while len(chunk) < 492:
            chunk += b"\x00"
        block = hd + chunk + struct.pack(b"<I", GROUPSPLIT_END)
        assert len(block) == 512
        outp.append(block)
    return b"".join(outp)

def makeup_udp(isusb, firmwarefile, otafile):

    if(isusb):
        usbdevicefile_obj = open(otafile, 'wb+')
        signfile_obj = open(firmwarefile, 'rb')

        signfile_obj.seek(0,0)
        signfile_binary = signfile_obj.read()
        usbdevice_binary = convert_to_usbupd(signfile_binary)
        usbdevicefile_obj.seek(0,0)
        usbdevicefile_obj.write(usbdevice_binary)
        signfile_obj.close()
        usbdevicefile_obj.close()


def help():
    print("---------help------------")
    print("一共4个参数")
    print("第一个参数：此脚本文件 pack_upd.py")
    print("第二个参数：原始固件路径")
    print("第三个参数：目标OTA路径")
    print("")
    print("举例：")
    print("     python pack_upd.py demo.bin update_sign.upd")
    print("-------------------------")

def main(argv):
    argc = len(argv)
    if (argc < 3):
        help()
        return

    print ("0:", argv[0], ",1:", argv[1],"2:",argv[2])
    makeup_udp(1,argv[1],argv[2])
    print ("pack %s -> %s Success!!!" %(argv[1],argv[2]))
    #print ("USB device: %s make Success!!!" %(HPM_USB_DEVICE_FILE_NAME))

if __name__ == '__main__':
    main(sys.argv)
#include <stdio.h>
#include "device.h"
#include "admin.h"
int main(void){
Device d[20],e[20]; Admin a[20],b[20];
int dc=initialize_devices(d,20);
int ac=initialize_admins(a,20);
printf("devices=%d admins=%d\n",dc,ac);
printf("saveD=%d saveA=%d\n",save_devices(d,dc,"td.bin"),save_admins(a,ac,"ta.bin"));
int dl=load_devices(e,20,"td.bin");
int al=load_admins(b,20,"ta.bin");
printf("loadedD=%d loadedA=%d\n",dl,al);
printf("findD=%d findA=%d\n",find_device_by_id(e,dl,d[0].device_id)>=0,find_admin_by_id(b,al,a[0].admin_id)>=0);
printf("wrongD=%d wrongA=%d\n",find_device_by_id(e,dl,999999)<0,find_admin_by_id(b,al,999999)<0);
printf("missing=%d\n",load_devices(e,20,"nope.bin"));
return 0;
}

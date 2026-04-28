#include <stdio.h>
int main(){
    float lat, lon;
    char info[80];
    int st = 0;
    puts("data=[");
    while (scanf("%f,%f,%79[^\n]", &lat, &lon, info) == 3){  // Fixed: &lat, &lon
        if (st)
            printf(",\n");
        else
            st = 1;
        printf("{latitude: %f, longitude: %f, info: '%s'}", lat, lon, info);
    }
    puts("]");  // Fixed: removed extra \n
    return 0;
}

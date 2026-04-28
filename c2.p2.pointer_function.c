#include <stdio.h>

//int l, m; // Added semicolon

// Fixed: Added 'int' types and used (*ptr) to change the value
void go_se(int *l_ptr, int *m_ptr) {
    (*l_ptr)--; 
    (*m_ptr)++;
}

int main() {
	int l,m;
    l = 32;
    m = -64;
    
    // Pass the addresses of the global variables
    go_se(&l, &m);
    
    printf("Now at [%i, %i]\n", l, m);
    
    return 0;
}

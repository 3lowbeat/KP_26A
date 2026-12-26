#ifndef CALCULATIONS_H
#define CALCULATIONS_H
#include <stdio.h>

typedef struct {
    double q0;     
    double x_min;   
    double x_max;   
} Settings;
typedef enum {
    NORMAL,         
    ALARM           
} MeasurementState;
typedef struct {
    double prev_q;      
    int has_prev;      
    int chain;          
    int found;          
    int found_index;    
} ControlState;
double calculate_q(double x);
void control_init(ControlState* ctrl);
MeasurementState control_update(ControlState* ctrl, double q, Settings settings, int index);
int run_menu(char* fname);
int process_file(const char* fname, Settings settings);
int process_stream(FILE* fp, Settings settings, int interactive);
void print_result(int index, double x, double q, MeasurementState state);
#endif
